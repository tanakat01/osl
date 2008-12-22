#ifndef _SEARCH_FRAMEWORK_TCC
#define _SEARCH_FRAMEWORK_TCC

#include "osl/search/searchFramework.h"
#include "osl/search/searchTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/search/searchMoveVector.h"
#include "osl/search/dominanceCheck.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/quiescenceWindow.h"
#include "osl/search/quiescenceWindow.tcc"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/category/categoryListUtil.h"
#include "osl/record/csa.h"
#include "osl/container/moveStack.h"
#include "osl/container/moveLogProbSet.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/effect_util/additionalEffect.h"

#ifdef OSL_SMP
#  include "osl/search/parallelSearch.h"
#endif
#include <iostream>

#define search_assert(x, m) assert((x) || abort(m))

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
SearchFramework(const HashEffectState& s, checkmate_t& c, 
		Table *t, Recorder& r)
  : base_t(r, t), SearchState(s, c), eval(s), node_count(0)
{
#ifdef OSL_SMP
  checkmate_holder.reset(new CheckmateSearcherHolder<checkmate_t>
			 (checkmateSearcher()));
#endif
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
SearchFramework(const SearchFramework& src)
  : base_t(src), SearchState(src), eval(src.eval), pass_count(src.pass_count),
    node_count(0)
{
#ifdef OSL_SMP
  checkmate_holder = src.checkmate_holder;
#endif
}
  
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
~SearchFramework()
{
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
abort(Move best_move) const
{
  return SearchState::abort(best_move);
}

#ifdef OSL_SMP
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
void osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
shareCheckmateHolder(boost::shared_ptr<holder_t>& share)
{
  share = checkmate_holder;
}
#endif

/* ------------------------------------------------------------------------- */
/*	Methods								     */
/* ------------------------------------------------------------------------- */


namespace osl
{
  namespace search
  {
    namespace framework
    {
      /**
       * category 毎に手を生成し
       * examineMoves を呼ぶためのhelper
       * @param Policy examineMoves の中で実行するコード
       */
      template <Player P, class Policy>
      struct CategoryHelper
      {
	const Policy& policy;
	SearchMove *best_move;
	int *max_val;
	SearchMoveSet *tried;
	CategoryHelper(const Policy& h, SearchMove *b, int *m,
		       SearchMoveSet *t=0)
	  : policy(h), best_move(b), max_val(m), tried(t)
	{
	}
	template <bool isKingEscape>
	bool operator()(const char *category_name, MoveLogProbVector& moves)
	{
	  assert(tried);
	  return (*policy.searcher).template examineMoves<P,Policy,isKingEscape>
	    (category_name, moves, policy, *best_move, *max_val, *tried);
	}
      };
    } // namespace framework
  } // namespace search
} // namespace osl

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Helper>
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
searchWithMove(const SearchMove& search_move, Helper& helper)
{
  const Move move = search_move.getMove();
  const HashKey new_hash = currentHash().newHashWithMove(move);
  assert(P == move.player());

  if (move.isPass())
    pass_count.inc(P);

  // 千日手確認
  if (! pass_count.loopByBothPass())
  {
    const Sennichite next_sennichite
      = repetition_counter.isAlmostSennichite(new_hash);
    if (next_sennichite.isDraw())
      return base_t::drawValue();
    if (next_sennichite.hasWinner())
      return base_t::winByFoul(next_sennichite.winner());
    assert(next_sennichite.isNormal());
  }

  if (! move.isPass())
  {
    // 優越関係確認
    const DominanceCheck::Result has_dominance
      = DominanceCheck::detect(repetition_counter.history(), new_hash);
    if (has_dominance == DominanceCheck::LOSE)
      return base_t::winByLoop(alt(P));
    if (has_dominance == DominanceCheck::WIN)
      return base_t::winByLoop(P);
    // 連続王手駒捨て
    if (move.capturePtype() == PTYPE_EMPTY)
    {
      const int sacrifice_count = countSacrificeCheck2(curDepth());
      if (sacrifice_count == 2)
      {
	// 3回目は指さない
	const Position to = move.to();
	int offence = state().countEffect(P, to) + (move.isDrop() ? 1 : 0);
	const int deffense = state().hasEffectBy(alt(P), to); // max1
	if (offence <= deffense)
	  offence += AdditionalEffect::count2(state(), to, P);
	if (offence <= deffense)
	{
	  return base_t::winByLoop(alt(P));
	}
      }
    }
  }

  // 探索
  int result;
  helper.setResultAddress(&result);
  base_t::recorder.addNodeCount();

  const size_t previous_node_count = nodeCount();
  ++node_count;
  
  const eval_t old_eval = eval;
  doUndoMoveOrPass<P,Helper>(new_hash, move, &search_move.record, helper, eval);
  eval = old_eval;

  if (search_move.record)
    search_move.record->addNodeCount(nodeCount() - previous_node_count);

  if (move.isPass())
    pass_count.dec(P);

  // 打歩詰確認
  if (/*base_t::isWinValue(P, result) && */(! move.isPass())
      && move_classifier::MoveAdaptor<move_classifier::PawnDropCheckmate<P> >
      ::isMember(state(), move))
    return base_t::winByFoul(alt(P));

  return result;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy, bool isKingEscape>
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const MoveLogProbVector& moves, 
	     const Policy& policy,
	     SearchMove& best_move, int& max_val, SearchMoveSet& triedMoves)
{
  assert(Turn == state().getTurn());
  base_t::recorder.newCategory(category_name, curLimit());
  bool try_next = true;
  for (MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    SearchMove *next_move = 0;
    if ((! isKingEscape) && (! p->getMove().isPass())
	&& ShouldPromoteCut::canIgnoreAndNotDrop<Turn>(p->getMove()))
      continue;
    if (! isKingEscape)
    {
      next_move = triedMoves.assignIfBetter(*p, ReSearchLimitMargin);
    }
    else
    {
      // 王手から逃げる時は全部の手を試さないと勝敗を誤る
      next_move = triedMoves.assignIfBetter(*p, 0);
    }
    if (! next_move)
      continue;
    assert(next_move->getMove().isPass()
	   || this->state().isValidMove(next_move->getMove()));
    if (try_next)
    {
      try_next = (! policy.searchWithMove(*next_move, max_val, best_move));
      assert(try_next || (! base_t::isWinValue(alt(Turn),max_val))
	     || abort(best_move.getMove()));
      // cut する場合でも残りの指手を triedMoves に記録しないと次の
      // 訪問ではまるので return しない
    }
  }
  return try_next;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy>
inline 
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, const SearchMoveVector& moves, 
	     const Policy& policy, SearchMove& best_move, int& max_val)
{
  assert(Turn == state().getTurn());
  base_t::recorder.newCategory(category_name, curLimit());
#ifdef OSL_SMP
  if (moves.size() > 1 && parallelSearch.numCpus() > 1)
  {
    boost::shared_ptr<SearchMoveVector> shared(new SearchMoveVector(moves));
    return examineMovesPar<Turn,Policy>(shared,0,policy,best_move,max_val);
  }
#endif
  for (SearchMoveVector::const_iterator p=moves.begin(); p!=moves.end(); p++)
  {
    if (! examineOneMove<Turn,Policy>(**p, policy, best_move, max_val))
    {
      assert(! base_t::isWinValue(alt(Turn),max_val));
      return false;
    }
  }
  return true;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy>
inline 
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineOneMove(const SearchMove& move, 
	       const Policy& policy, SearchMove& best_move, int& max_val)
{
  assert(move.getMove().isPass() || this->state().isValidMove(move.getMove()));
  return !policy.searchWithMove(move, max_val, best_move);
}

#ifdef OSL_SMP
namespace osl
{
  namespace search
  {
    template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities,typename Policy,typename Framework,osl::Player Turn>
    class ParHelper : public JobContent
    {
      Framework f; // copy of framework
      typedef typename Framework::checkmate_t checkmate_t;
      typedef CheckmateSearcherHolder<checkmate_t> holder_t;
      holder_t *checkmate_holder;
      boost::shared_ptr<SearchMoveVector> moves;
      int index;
      Policy policy;
      SearchMove best_move;
      int max_val;
      bool result;
    public:
      ParHelper(int priority,Framework const& f1, holder_t *holder,
		boost::shared_ptr<osl::search::SearchMoveVector> moves,
		int index,
		Policy policy1,int max_val)
	: JobContent(priority),f(f1),checkmate_holder(holder),
	  moves(moves),index(index),policy(policy1),max_val(max_val),result(true) {
	policy.setSearcher(&f);
      }
      void setIndex(int newIndex) { index=newIndex;}
      void operator()(void) {
	checkmate_t *my_checkmate = checkmate_holder->clone(getWorker());
	f.setCheckmateSearcher(my_checkmate, getWorker());
	result=f.template examineMovesPar<Turn,Policy>(moves,index,policy,best_move,max_val);
	assert(result || best_move.validMove());
	setFinished(true);
      }
      bool getResult() const{ 
	assert(isFinished());
	return result; 
      }
      const SearchMove getBestMove() const{
	assert(isFinished());
	return best_move;
      }
      int getMaxVal() const{
	return max_val;
      }
      size_t nodeCount() const { return f.nodeCount(); }
    };
  }
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player Turn, class Policy>
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMovesPar(boost::shared_ptr<SearchMoveVector> moves, size_t index,
	     const Policy& policy, SearchMove& best_move, int& max_val)
{
  if (moves->size()-index==0)
    return true;
  if (moves->size()-index==1) {
    const bool try_next
      =examineOneMove<Turn,Policy>(*((*moves)[index]),policy,best_move,max_val);
    assert (try_next || best_move.validMove());
    return try_next;
  }
  typedef typename Policy::searcher_t framework_t;
  typedef ParHelper<Eval,MoveGenerator,Table,Recorder,Probabilities,Policy,framework_t,Turn> helper_t;
  const int priority=curDepth()*100+index;

  boost::shared_ptr<helper_t> 
    helper(new helper_t(priority,dynamic_cast<framework_t const&>(*this),checkmate_holder.get(), moves,index+1,policy,max_val));
  Job job(helper);
  Worker *worker=parallelSearch.getWorker();
  worker->checkStop();
  {
    Job current = worker->getCurrentJob();
    current.addChildJob(helper);
  }
  while (moves->size()-index>1) {
    testTimeOut();
    worker->push_back(job);
    bool ret=false;
    try {
      ret=examineOneMove<Turn,Policy>(*((*moves)[index]),policy,best_move,max_val);
    }
    catch (StopNow& e){
      if (!worker->pop_back_job()) { // stolen
	job.stopNow();
      }
      throw e;
    }
    if (!ret) {
      assert(best_move.validMove());
      if (!worker->pop_back_job()) { // stolen
	if (helper->isFinished()) {
	  const int new_max_val=helper->getMaxVal();
#ifndef NDEBUG
	  const bool has_result=helper->getResult();
#endif
	  if (eval::betterThan(Turn, new_max_val, max_val)) {
	    assert(!has_result);
	    assert(helper->getBestMove().validMove());
	    best_move= helper->getBestMove();
	    max_val= new_max_val;
	  }
	}
	node_count += helper->nodeCount();
	job.stopNow();
      }
      return false;
    }
    index++;
    if (worker->pop_back_job()) { // not stolen
      parallelSearch.checkStop();
      helper->setIndex(index+1);
      helper->setFinished(false);
      // indexが変わるのでpriorityではいけない．
      helper->setPriority(curDepth()*100+index);
    }
    else{ // wait for the result
#ifdef ONE_THREAD_PER_PROC
      {
	DecActiveHelper dec_lock(parallelSearch);
	while (!helper->isFinished()) {
	  testTimeOut();
	  Job another_job;
	  try
	  {
	    another_job=parallelSearch.getJobNonBlock(worker);
	  }
	  catch (StopNow&)
	  {
	    helper->stopNow();
	    throw;
	  }
	  if (! another_job.isNull()) {
	    try{
	      SetCurrentJobLock lk(*worker,another_job);
	      IncActiveHelper inc_lock(parallelSearch);
	      another_job();
	    }
	    catch (StopNow& e) {
	      std::cerr << "catch StopNow "
			<< &another_job << "\n";
	    }
	  }
	  else {
	    boost::thread::yield();
	  }
	}
      }
#else
      helper->waitResult();
#endif
      node_count += helper->nodeCount();
      assert(helper->isFinished());
      const int new_max_val=helper->getMaxVal();
      const bool has_result=helper->getResult();
      if (EvalTraits<Turn>::betterThan(new_max_val, max_val) || !has_result) {
	best_move= helper->getBestMove();
	assert(best_move.validMove());
	max_val= new_max_val;
      }
      return has_result;
    }
  }
  bool ret=examineOneMove<Turn,Policy>(*((*moves)[index]),policy,best_move,max_val);
  assert(ret || best_move.validMove());
  return ret;
}
#endif

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy>
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
searchAllMoves(SimpleHashRecord *& record_memorize,
	       const Policy& policy, SearchMove& best_move)
{
#ifndef NDEBUG
  checkPointSearchAllMoves();
#endif
  assert(P == state().getTurn());
  search_assert(policy.window().isConsistent(P), lastMove());
#ifndef NDEBUG
  const int MaxLimit = 4096;
#endif
  assert(curLimit() < MaxLimit);
  assert(curLimit() >= 0);

  if (pass_count.loopByBothPass())
    return quiescenceValue<P,Policy>(policy);

  int max_val=base_t::minusInfty(P);
  const Player Opponent = PlayerTraits<P>::opponent;
  // 自分の番で相手の王に利きがある => 直前の相手の手が非合法手 => 勝ち
  if (EffectUtil::isKingInCheck(Opponent, state())) {
    max_val = base_t::minusInfty(alt(P));
    return max_val;
  }
  // 局面表が利用不可能の場合にこの関数内で利用するrecord
  boost::scoped_ptr<SimpleHashRecord> record_if_unavailable;
  // この関数内で利用するrecord
  SimpleHashRecord *record = record_memorize;
  if (! record)
    record = record_memorize
      = base_t::table->allocate(currentHash(), curLimit());
  if (! record)
  {
    record_if_unavailable.reset(new SimpleHashRecord());
    record = record_if_unavailable.get(); // memorize してはいけない
  }
  assert(hasLastRecord(1));
  const SimpleHashRecord *parent = lastRecord(1);
  record->is_king_in_check = EffectUtil::isKingInCheck(P, state());
  // テーブルにある値を調べる
  if (record_memorize)
  {
    const TableHit hit = policy.isOutOfWindow(P, *record, curLimit(),
					      max_val, base_t::recorder);
    if (hit == LOWER_HIT)
      return max_val;
    Move checkmate_move=Move::INVALID();
    if ((!record->is_king_in_check)
	&& record->qrecord.checkmateNodesLeft(1)
	&& (checkmate::ImmediateCheckmate::hasCheckmateMove<P>
	    (state(), checkmate_move)))
    {
      max_val= base_t::winByCheckmate(P);
      base_t::recordWinByCheckmate(P, record, checkmate_move);
      return max_val;
    }    
#ifndef DONT_USE_CHECKMATE
    assert(record);
    // try simulation or simple checkmate search
    int additional_limit = 0;		// simulation only
    if (parent && parent->threatmate().maybeThreatmate(alt(P)))
    {
      additional_limit = std::max(100, parent->qrecord.threatmateNodes()/8);
      additional_limit = record->qrecord.checkmateNodesLeft(additional_limit);
    }
    base_t::recorder.gotoCheckmateSearch(state(), additional_limit);
    const bool win = isWinningState<P>(additional_limit, checkmate_move, 
				       record->qrecord.attack_oracle);
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {      
      assert(checkmate_move.isValid());
      max_val= base_t::winByCheckmate(P);
      base_t::recordWinByCheckmate(P, record, checkmate_move);
      setKillerMove(checkmate_move);
      return max_val;
    }
#endif
    if (hit == UPPER_HIT) 
      return max_val;
    assert(hit == NO_HIT);
    assert(max_val == base_t::minusInfty(P));
  }
#ifdef OSL_SMP
  parallelSearch.checkStop();
#endif

  search_assert(policy.window().isConsistent(P), lastMove());

#ifndef DONT_USE_CHECKMATE
  // 詰めろを考える
  if ((! record->is_king_in_check)
      && (! (record && record->threatmate().isThreatmate(P)))
      && tryThreatmate())
  {
    int threatmate_limit = 4500-curDepth()*1000;
    threatmate_limit = std::max(threatmate_limit, 100);
    if (record_memorize)
    {
      threatmate_limit = record->qrecord.threatmateNodesLeft(threatmate_limit);
    }
    else
    {
      threatmate_limit /= 2;		// for safety against multiple calls
    }
    Move threatmate_move;
    base_t::recorder.gotoCheckmateSearch(state(), threatmate_limit);
    const bool threatmate
      = isThreatmateState<P>(threatmate_limit, threatmate_move, 
			     record->qrecord.threatmate_oracle);
    base_t::recorder.backFromCheckmateSearch();
    if (threatmate)
    {
      record->threatmate().setThreatmate(P, threatmate_move);
#ifndef NDEBUG
      if (base_t::table->isVerbose() && curDepth() < 3)
      {
	std::cerr << "threatmate by " << record::csa::show(threatmate_move)
		  << " ";
	history().dump(curDepth());
      }
#endif
    }
  }
#endif

  /** 詰将棋に渡す深さ root の下だけ大きめに．あまり深い時はoracle だけ */
  int checkmate_limit = 1;
  best_move = SearchMove();	// invalidate
  // 探索前に ThreatmateState を設定
  record->threatmate().update(P, (parent ? &(parent->threatmate()) : 0), 
			      EffectUtil::isKingInCheck(P, state()));

  // テーブルにある手を試す
  if (record_memorize) {
    const SearchMove *best_move_in_table = 0;
    const SearchMove best_move_in_table_content = record->bestMove();
    if (best_move_in_table_content.validMove()) {
#ifdef OSL_SMP
      best_move_in_table
	= record->moves().find(best_move_in_table_content.getMove());
      if (! best_move_in_table)	// another thread recorded checkmate
      {
	const TableHit hit = policy.isOutOfWindow(P, *record, curLimit(),
						  max_val, base_t::recorder);
	assert(hit == LOWER_HIT);
	if (hit == LOWER_HIT)
	  return max_val;
      }
#else
      best_move_in_table = &best_move_in_table_content;
      assert(best_move_in_table);
#endif
    }
    if (best_move_in_table && 
	base_t::validTableMove(state(), best_move_in_table->moveLogProb(), 
			       curLimit())) {
      base_t::recorder.newCategory("table", curLimit());
#ifdef OSL_SMP
      const bool try_next = examineOneMove<P,Policy>
	(*best_move_in_table, policy, best_move, max_val);
#else
      MoveLogProb ml=best_move_in_table->moveLogProb();
      assert(ml.getLogProb() >= Probabilities_t::TableMove);
      if (Policy::isBestMoveExtension)
	ml.setLogProbAtMost(Probabilities_t::ReSearch);
      SearchMove trying_move(ml, best_move_in_table->record);
      const bool try_next = examineOneMove<P,Policy>
	(trying_move, policy, best_move, max_val);
#endif
      if (! try_next)
      {
	assert(best_move.validMove());
	assert(! base_t::isWinValue(alt(P),max_val));
	goto register_table;
      }
    }
  }
  // QuiescenceSearch のbest moveを収集
  if (curDepth() <= 1)
  {
    quiescenceValue<P>(base_t::winThreshold(alt(P)), base_t::winThreshold(P));
  }
  else
  {
#if defined(GUIDE_BY_QSEARCH_FULL)
    // full window
    quiescenceValue<P>(base_t::winThreshold(alt(P)), base_t::winThreshold(P), 4);
#elif defined(GUIDE_BY_QSEARCH_LIMITED)
    // limited window
    const int pawn_value2 = Eval::captureValue(newPtypeO(alt(P),PAWN));
    const int current = policy.window().beta();
    int alpha = policy.window().alpha();
    int beta = policy.window().beta();
    if (EvalTraits<P>::notLessThan(alpha, beta))
    {
      const std::pair<int,int> alpha_beta
	= NullWindowToQWindow::halfPawn(current, pawn_value2*4);
      alpha = eval::max(P, FixedEval::winThreshold(alt(P)), 
			alpha_beta.first);
      beta = eval::min(P, FixedEval::winThreshold(P), 
		       alpha_beta.second);
    }
    quiescenceValue<P>(alpha, beta);
#endif
  }
  // killer move を試す
  if ((! record->is_king_in_check)	// TODO: はずす
      && ! record->threatmate().maybeThreatmate(P)
      && (curLimit() >= Probabilities_t::KillerMove))
  {
    // killer move
    MoveLogProbVector moves;
    MoveVector killer_moves;
    getKillerMoves(killer_moves);
    for (MoveVector::const_iterator p=killer_moves.begin(); 
	 p!=killer_moves.end(); ++p)
    {
      assert(p->player() == state().getTurn());
      assert(p->player() == P);
      moves.push_back(MoveLogProb(*p, Probabilities_t::KillerMove));
    }
    // QuiescenceSearch のbest move
    if (record->qrecord.bestMove().isNormal())
    {
      assert(this->state().isValidMove(record->qrecord.bestMove()));
      const MoveLogProb quiescence_move(record->qrecord.bestMove(),
					Probabilities_t::KillerMove);
      moves.push_back(quiescence_move);
    }
    if (! moves.empty())
    {
      const bool try_next 
	= examineMoves<P,Policy,false>
	("killer move", moves, policy, best_move, max_val,record->moves());
      if (! try_next)
      {
	assert(best_move.validMove());
	assert(! base_t::isWinValue(alt(P),max_val));
	goto register_table;
      }
    }
  }

  testTimeOut();

#ifndef DONT_USE_CHECKMATE
  if (root_limit >= 500)
  {
    int depth = curDepth();
    if (record_memorize && (depth <= 1))
      checkmate_limit = checkmate::limitToCheckCount(3500);
    else if (record_memorize && (depth == 2))
      checkmate_limit = 1000;
    else if (record_memorize && (depth == 3))
      checkmate_limit = 200;
    else if (((root_limit - curLimit()) <= 600) || (depth <= 5))
    {
      assert(static_cast<unsigned int>(curLimit()) < 4096);
      checkmate_limit = checkmate::limitToCheckCount(curLimit());
    }
    if (record->threatmate().mayHaveCheckmate(alt(P))
	|| (parent && parent->threatmate().maybeThreatmate(alt(P))))
      checkmate_limit += std::max(100, checkmate_limit);
    if (root_limit < 600)
      checkmate_limit /= 2;
  }
  if (record_memorize)
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    checkmate_limit = record->qrecord.checkmateNodesLeft(checkmate_limit);
    if (checkmate_limit <= 0)
      goto checkmate_done;
  }
  else
  {
    checkmate_limit /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  {
    Move checkmate_move=Move::INVALID();
    base_t::recorder.gotoCheckmateSearch(state(), checkmate_limit);
    const bool win = isWinningState<P>
      (checkmate_limit, checkmate_move, record->qrecord.attack_oracle);
    base_t::recorder.backFromCheckmateSearch();
    if (win)
    {
      assert(checkmate_move.isValid());
      max_val= base_t::winByCheckmate(P);
      base_t::recordWinByCheckmate(P, record, checkmate_move);
      setKillerMove(checkmate_move);
      return max_val;
    }
  }
checkmate_done:
#endif
  search_assert(policy.window().isConsistent(P), lastMove());
  if (curLimit() < 200)
    goto move_generation_failure;
    
  // 既にテーブルに登録された手を試す
  if (record_memorize && (! record->moves().hasOnlyPass()))
  {
    SearchMoveVector moves;
    assert(record->moves().isValidAll());
    {
      SearchMoveSet::range r(record->moves());
      for (SearchMoveSet::const_iterator p=r.first; p!=r.last; ++p)
      {
	if (p->getLogProb() <= curLimit())
	  moves.push_back(&*p);
      }
    }
    // 評価値順に並べる
    //
    const int default_value 
      = ((policy.window().alpha()+policy.window().beta())/2 
	 + Eval::captureValue(newPtypeO(P,PAWN)));
    moves.sortByValue<P>(default_value);
    const bool try_next
      = examineMoves<P,Policy>("recorded", moves, policy, best_move, max_val);
    if (! try_next)
    {
      assert(best_move.validMove());
      assert((! base_t::isWinValue(alt(P),max_val)));
      goto register_table;
    }
  }
  search_assert(policy.window().isConsistent(P), lastMove());
  // カテゴリを順に試す
  {
    const category::CategoryEnv env(&state(), curLimit(), &history(),
				    eval.progress32(),
				    record, curDepth(), &historyTable());
    bool cut_occurred;
    category::CategoryFlags& category_cache = 
      record->prepareGenerate(curLimit(), ReSearchLimitMargin);
    cut_occurred = CategoryListUtil::forEachCategory
      (MoveGenerator(), env,
       framework::CategoryHelper<P,Policy>
       (policy, &best_move, &max_val, &record->moves()), category_cache);
    if (! best_move.validMove())
    {
      assert(! cut_occurred);
      search_assert(policy.window().isConsistent(P), lastMove());
      goto move_generation_failure;
    }
  }
  if (record->moves().hasOnlyPass())
  {
    // goto quiescence search if tried move is only null move
    // ここで !policy.window().isConsistent(P) の場合あり
    goto move_generation_failure;
  }
register_table:
  assert(best_move.validMove());
  assert(eval::isConsistentValue(max_val));

  if (record && record->threatmate().maybeThreatmate(P))
  {
    // もう一度，相手を詰ますことを考える
#ifndef DONT_USE_CHECKMATE
    if (EvalTraits<P>::betterThan(eval.captureValue(newPtypeO(P,KING)), max_val))

      checkmate_limit = record->sumOfNodeCountOfChildren() / 2; // この局面は必死 or 詰将棋以外のalt(P)の勝
    else 
      checkmate_limit = record->sumOfNodeCountOfChildren() / 8;
    {
      Move checkmate_move=Move::INVALID();
      checkmate_limit += 100;
      if (record_memorize)
	checkmate_limit = record->qrecord.checkmateNodesLeft(checkmate_limit*2);
      base_t::recorder.gotoCheckmateSearch(state(), checkmate_limit);
      const bool win = isWinningState<P>
	(checkmate_limit, checkmate_move, record->qrecord.attack_oracle);
      base_t::recorder.backFromCheckmateSearch();
      if (win)
      {
	assert(checkmate_move.isValid());
	max_val= base_t::winByCheckmate(P);
	base_t::recordWinByCheckmate(P, record, checkmate_move);
	setKillerMove(checkmate_move);
	return max_val;
      }
    }
  }
#endif
  if (base_t::isWinValue(alt(P),max_val)) 
  {
    // TODO: 直前の着手が(やけくそ)王手の連続だった場合
    // 必死ではなくて詰扱いの方が良い可能性はある
    max_val = brinkmatePenalty(P, curLimit()) + eval.value();
    if (record_memorize)
    {
      // (この深さでは)上限==下限
      record_memorize->setLowerBound(P, curLimit(), best_move, max_val);
      record_memorize->setUpperBound(P, curLimit(), best_move, max_val);
    }
    return max_val;
  }
  else
  {
    setKillerMove(best_move.getMove());
  }
  if (record_memorize)
    policy.recordToTable(P, record_memorize, curLimit(), best_move, max_val);
  return max_val;
move_generation_failure:
  // 手を生成できなかった
  // limit が 200 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
  max_val = quiescenceValue<P,Policy>(policy);
  if (record_memorize)
  {
    // TODO: 取り合いの指手も登録しておくと次のiterationで得?
    policy.recordToTable(P, record_memorize, curLimit(), SearchMove(), max_val);
  }
  assert(eval::isConsistentValue(max_val));
  return max_val;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
quiescenceValue(int alpha, int beta, int depth)
{
  testTimeOut();
  typedef QuiescenceSearch<eval_t> qsearcher_t;
  qsearcher_t qs(static_cast<SearchStateCore&>(*this), *base_t::table);
  Move last_move = lastMove();
  if (last_move.isInvalid())
    last_move = Move::PASS(alt(P));
  int result;
#ifdef DONT_USE_QSEARCH_PROBCUT
  const bool probcut_suitable = false;
#else
  const Position my_king = state().getKingPosition(P);
  const bool probcut_suitable 
    = (! last_move.isNormal()) 
    || (! Neighboring8Direct::hasEffect(state(), last_move.ptypeO(), 
					last_move.to(), my_king));
#endif
  if (probcut_suitable)
  {
    if (depth >= 8)
      result = qs.template searchProbCut<P>(alpha, beta, eval, last_move);
    else
      result = qs.template search<P>(alpha, beta, eval, last_move, depth);
  }
  else
  {
    result = qs.template search<P>(alpha, beta, eval, last_move, depth);
  }
  node_count += qs.nodeCount();
  base_t::recorder.addQuiescenceCount(qs.nodeCount());
  return result;
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P, class Policy>
inline
int osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
quiescenceValue(const Policy& policy)
{
  typedef typename Policy::window_t window_t;
  const std::pair<int,int> alpha_beta
    = (policy.window().isConsistent(P) 
       ? QuiescenceWindow<window_t>::make(P, policy.window(), eval)
       : QuiescenceWindow<NullWindow>::make(P, NullWindow(policy.window().beta()), eval));
  return quiescenceValue<P>(alpha_beta.first, alpha_beta.second);
}

namespace osl
{
  namespace search
  {
    template <Player P, class Searcher>
    struct NextQuiescenceFramework
    {
      Searcher *searcher;
      const int alpha, beta;
      int result;
      void operator()(Position)
      {
	result = 
	  searcher->template quiescenceValue<P>(alpha, beta);
      }
    };
  }
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
bool osl::search::SearchFramework<Eval,MoveGenerator,Table,Recorder,Probabilities>::
isReasonableMove(Move move, int pawn_sacrifice)
{
  const Player turn = state().getTurn();
  assert(move.player() == turn);
  const int alpha = base_t::winThreshold(alt(turn));
  const int beta  = base_t::winThreshold(turn);
  const int current = (turn == BLACK) 
    ? quiescenceValue<BLACK>(alpha, beta)
    : quiescenceValue<WHITE>(alpha, beta);
  const int pawn_value = Eval::captureValue(newPtypeO(turn, PAWN))*pawn_sacrifice;
  
  const HashKey new_hash = currentHash().newHashWithMove(move);
  int result;
  SimpleHashRecord *record = 0;
  Eval new_eval = eval;
  if (turn == BLACK)
  {
    NextQuiescenceFramework<WHITE,SearchFramework> helper = {this, beta, alpha, 0};
    doUndoMoveOrPass<BLACK>(new_hash, move, &record, helper, new_eval);
    result = helper.result;
  }
  else
  {
    NextQuiescenceFramework<BLACK,SearchFramework> helper = {this, beta, alpha, 0};
    doUndoMoveOrPass<WHITE>(new_hash, move, &record, helper, new_eval);
    result = helper.result;
  }
  return eval::betterThan(turn, result, current + pawn_value);
}

/* ------------------------------------------------------------------------- */

#endif /* _SEARCH_FRAMEWORK_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
