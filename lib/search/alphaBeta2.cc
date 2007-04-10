#ifndef _ALPHABETA_TCC
#define _ALPHABETA_TCC

#include "osl/search/alphaBeta2.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/searchMoveVector.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/dominanceCheck.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/moveGenerator.h"
#include "osl/search/realizationProbability.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/record/csa.h"
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/effect_util/additionalEffect.h"
#ifdef OSL_SMP
#  include "osl/search/parallelSearch.h"
#endif
#include <iostream>
#include <iomanip>

#define search_assert(x, m) assert((x) || SearchState::abort(m))

typedef osl::search::RealizationProbability Probabilities_t;

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

osl::search::AlphaBeta2::
AlphaBeta2(const HashEffectState& s, checkmate_t& c, 
	   SimpleHashTable *t, CountRecorder& r)
  : SearchBase<eval::ProgressEval,SimpleHashTable,CountRecorder,RealizationProbability>(r, t), 
    SearchState(s, c), eval(s), node_count(0), timer(60),
    generators(new MoveGenerator[MaxDepth])
{
#ifdef OSL_SMP
  checkmate_holder.reset(new CheckmateSearcherHolder<checkmate_t>
			 (checkmateSearcher()));
#endif
  assert(hasLastRecord());
}

osl::search::AlphaBeta2::
AlphaBeta2(const AlphaBeta2& src)
  : SearchBase<eval::ProgressEval,SimpleHashTable,CountRecorder,RealizationProbability>(src), 
    SearchState(src), HasTimer(src), eval(src.eval), 
    pass_count(src.pass_count), node_count(0), timer(60),
    generators(new MoveGenerator[MaxDepth])
{
  for (int i=0; i<=curDepth(); ++i) {
    generators[i] = src.generators[i];
  }
}

osl::search::AlphaBeta2::
~AlphaBeta2()
{
}

/* ------------------------------------------------------------------------- */
/*	Methods for alpha beta search					     */
/* ------------------------------------------------------------------------- */

osl::Move osl::search::AlphaBeta2::
computeBestMoveIteratively(int limit, const int step, 
			   const int initial_limit, int node_limit,
			   const misc::RealTime& initial_stop_shedule)
{
  setStopSchedule(initial_stop_shedule);

  const bool use_signal_timer = hasSchedule();
  if (use_signal_timer)
  {
    this->timer = stopSchedule();
    setTimeOut(timer.getTimeLeftInSeconds());
  }
  else
  {
    this->timer = misc::RealTime(6000);
  }

  recorder.resetNodeCount();

  double last_iteration_consumed = 0;
  double total_consumed = 0;
  int limit_iterative = initial_limit;
  Move last_best_move = Move::INVALID();

  try
  {
    MoveLogProb search_move;
    while (limit_iterative < limit)
    {
      this->timer = stopSchedule();
      if (table->isVerbose())
	std::cerr << "=> iteration " << limit_iterative 
		  << " " << timer.getTimeLeftInDouble() << " left\n";

      recorder.startSearch(limit_iterative);
      const int previous_node_count = nodeCount();
      alphaBetaSearchRoot(search_move, limit_iterative);

      last_best_move = search_move.getMove();
      last_iteration_consumed = timer.getConsumedInDouble();
      total_consumed += last_iteration_consumed;

      recorder.setCheckmateCount
	(checkmateSearcher().totalNodeCount());
      recorder.finishSearch(search_move.getMove(), 
			    last_iteration_consumed,
			    false);
      testTimeOut();
      if (table->isVerbose()) {
	std::cerr << "selected " 
		  << record::csa::show(search_move.getMove());
	std::cerr << "  mpn " << mpn.getAverage() 
		  << " cut " << mpn_cut.getAverage() << "\n";
      }
      bool time_over = false;
      if (hasSchedule()) {
	const double current_time_left = stopSchedule().getTimeLeftInDouble();
	if (current_time_left 
	    < last_iteration_consumed * next_iteration_coefficient)
	  time_over = true;
	if (! time_over) {
	  SimpleHashRecord *record
	    = table->find(currentHash());
	  if (record) {
	    record->addNodeCount(nodeCount() - previous_node_count);
	  }
	}
      }
      if (time_over || (recorder.nodeCount() *8 > node_limit)) {
	if (table->isVerbose())
	  std::cerr << "iteration stop at " << limit_iterative << "\n";
	goto finish;
      }
      limit_iterative += step;
    }
    if (table->isVerbose())
      std::cerr << "=> iteration " << limit_iterative 
		<< " " << timer.getTimeLeftInDouble() << " left (final)\n";
    while (true) {
      recorder.startSearch(limit);
      try {
	alphaBetaSearchRoot(search_move, limit);
      } catch (...) {
	const double consumed = timer.getConsumedInDouble();
	recorder.setCheckmateCount
	  (checkmateSearcher().totalNodeCount());
	recorder.finishSearch(search_move.getMove(), consumed,
			      table->isVerbose());
	throw;
      }
      const double consumed = timer.getConsumedInDouble();
      recorder.setCheckmateCount
	(checkmateSearcher().totalNodeCount());
      recorder.finishSearch(search_move.getMove(), consumed,
			    table->isVerbose());
      last_best_move = search_move.getMove();

      if (last_best_move.isNormal())
	break;
      testTimeOut();

      // ほっておくと投了
      if (limit >= 2000)
	break;

      limit += 200;
      if (table->isVerbose())
	std::cerr << "  extend limit to " << limit << " before resign\n";
    }
  }
  catch (std::exception& e)
  {
    std::cerr << "std exception " << e.what() << "\n";
  }
  catch (...)
  {
    std::cerr << "unknown exception\n";
#ifndef NDEBUG
    throw;
#endif
  }
finish:
  if (use_signal_timer)
    resetTimeOut();
  if (table->isVerbose()) {
    std::cerr << "selected " << record::csa::show(last_best_move);
    std::cerr << "  mpn " << mpn.getAverage()
	      << " cut " << mpn_cut.getAverage() << "\n";
  }
  return last_best_move;
}

template <osl::Player P>
int osl::search::AlphaBeta2::
alphaBetaSearchRoot(Window window, MoveLogProb& best_move, int limit)
{
  assert(P == state().getTurn());
  assert(window.alpha(P) % 2);
  assert(window.beta(P) % 2);
  setRoot(limit);
  assert(curDepth() == 0);

  // まずテーブルを牽く
  SimpleHashRecord *record_in_table
    = table->allocate(currentHash(), limit);
  SimpleHashRecord *record = record_in_table;
  boost::scoped_ptr<SimpleHashRecord> record_if_not_allocated;
  if (! record)
  {
    record_if_not_allocated.reset(new SimpleHashRecord());
    record = record_if_not_allocated.get();
  }
  assert(record);
  assert(hasLastRecord());
  assert(rootRecord() == 0 || rootRecord() == record);
  setRootRecord(record);

  if (record_in_table) {
    int table_value;
    const MoveLogProb m = record_in_table->bestMove().moveLogProb();
    if (! m.getMove().isNormal())
      record_in_table->resetValue();
    else if (record->hasGreaterLowerBound<P>(curLimit(), window.beta(P), 
					     table_value)) {
      best_move = m;
      return table_value;
    }
  }

  // gather all moves
  // TODO: clean up losing moves
  MoveLogProbVector moves;
  MoveGenerator& generator = generators[curDepth()];
  const MoveLogProb last_best_move = record->bestMove().moveLogProb();
  record->is_king_in_check = EffectUtil::isKingInCheck(P, state());
  generator.init(curLimit(), record, state(), last_best_move.getMove());
  if (last_best_move.getMove().isNormal())
    moves.push_back(best_move);
  generator.generateAll<P>(*this, moves);
  if (moves.size() == 1) {
    best_move = moves[0];
    return (window.alpha(P)+window.beta(P))/2;	// XXX
  }
  
#ifndef DONT_USE_CHECKMATE
  // 詰将棋を呼んでみる root では沢山呼んでも問題ない
  const int check_limit 
    = ((limit < 500) 
       ? 800 
       : ((limit < 700) ? 3800 : 4000));
  const int checkmate_max = std::max((size_t)20000,
				     checkmate::limitToCheckCount(check_limit));
  const int checkmate_node = record->qrecord.checkmateNodesLeft(checkmate_max);
  if (checkmate_node > 0)
  {
    const bool my_king_in_check
      = state().hasEffectBy(alt(P),state().getKingPosition(P));
    if (my_king_in_check)
    {
      // 相手から王手がかかっている
      recorder.gotoCheckmateSearch(state(), checkmate_node);
      const bool lose = isLosingState<P>(checkmate_node);
      recorder.backFromCheckmateSearch();
      if (lose)
      {
	best_move = MoveLogProb(Move::INVALID(),100);
	recordLoseByCheckmate(P, record);
	return winByCheckmate(alt(P));
      }
    }
    // 詰まされなければ，相手を詰ますことを考える 
    {
      Move checkmate_move;
      recorder.gotoCheckmateSearch(state(), checkmate_node);
      const bool win = isWinningState<P>
	(checkmate_node, checkmate_move, record->qrecord.attack_oracle);
      recorder.backFromCheckmateSearch();
      if (win)
      {
	best_move = MoveLogProb(checkmate_move,100);
	recordWinByCheckmate(P, record, checkmate_move);
	return winByCheckmate(P);
      }
    }
    // 詰めろを考える
    if ((! my_king_in_check)
	&& (! (record->threatmate().isThreatmate(P))))
    {
      Move threatmate_move;
      recorder.gotoCheckmateSearch(state(), checkmate_node);
      const bool threatmate 
	= isThreatmateState<P>
	(checkmate_node, threatmate_move, record->qrecord.threatmate_oracle);
      recorder.backFromCheckmateSearch();
      if (threatmate)
      {
	if (record)
	  record->threatmate().setThreatmate(P, threatmate_move);
	if (table->isVerbose())
	  std::cerr << "  root threatmate " << threatmate_move << "\n";
      }
    }

  }
#endif

  const int ValueNone = window.alpha(P) - EvalTraits<P>::delta;
  int best_value = ValueNone;
  try {
    for (MoveLogProbVector::const_iterator p=moves.begin();
	 p!=moves.end(); ++p) {
      const int last_value = best_value;
      const int result = alphaBetaSearch<P>(*p, window, 
					    best_value == ValueNone);
      if (eval::betterThan(P, result, best_value)) {
	window.alpha(P) = result + EvalTraits<P>::delta;
	best_move = *p;
	best_value = result;
	if (table->isVerbose()
	    && EvalTraits<P>::betterThan(result, last_value)) {
	  std::cerr << "  " << std::setw(6) << result << " ";
	  showPV(std::cerr, p->getMove());
	}
	if (eval::betterThan(P, result, window.beta(P))) {
	  assert(! isWinValue(alt(P), result));
	  break;
	}
      }
    }
  } catch (misc::NoMoreTime&) {
    if (best_move.validMove()
	&& best_move.getMove() != last_best_move.getMove()) {
      if (table->isVerbose())
	std::cerr << "! use better move than the last best move\n";
    }
    else
      throw;
  }
  
  record->setLowerBound(P, curLimit(), SearchMove(best_move),
			best_value);
  return best_value;
}

template <osl::Player P>
struct osl::search::AlphaBeta2::NextMove
{
  AlphaBeta2 *searcher;
  const MoveLogProb& moved;
  Window window;
  int *result;
  bool in_pv;
  NextMove(AlphaBeta2 *s, const MoveLogProb& md, Window w, int *r,
	   bool p)
    : searcher(s), moved(md), window(w), result(r), in_pv(p) {
    assert(P == md.getMove().player());
  }
  void operator()(Position /*last_to*/) {
#ifndef NDEBUG
    const int cur_limit = searcher->curLimit();
#endif
    *result = 
      searcher->alphaBetaSearchAfterMove<P>(moved, window, in_pv);
    assert(cur_limit == searcher->curLimit());
  }
};

template <osl::Player P>
int osl::search::AlphaBeta2::
alphaBetaSearch(const MoveLogProb& search_move, Window w, bool in_pv)
{
  assert(w.alpha(P) % 2);
  assert(w.beta(P) % 2);
  const Move move = search_move.getMove();
  assert(P == move.player());
  assert(P == state().getTurn());
  assert(eval::notLessThan(P, w.beta(P), w.alpha(P)));

  if ((! timerAvailable()) && (! timer.isInvalid()) && (! timer.timeLeft()))
    throw misc::NoMoreTime();
#ifdef OSL_SMP
  parallelSearch.checkStop();
#endif
  if (! move.isPass()
      && (move_classifier::MoveAdaptor<move_classifier::PawnDropCheckmate<P> >
	  ::isMember(state(), move))) {
    return winByFoul(alt(P));
  }

  const HashKey new_hash = currentHash().newHashWithMove(move);
  assert(P == move.player());

  if (move.isPass())
    pass_count.inc(P);

  // 千日手確認
  if (! pass_count.loopByBothPass()) {
    const Sennichite next_sennichite
      = repetition_counter.isAlmostSennichite(new_hash);
    if (next_sennichite.isDraw())
      return drawValue();
    if (next_sennichite.hasWinner())
      return winByFoul(next_sennichite.winner());
    assert(next_sennichite.isNormal());
  }

  if (! move.isPass()) {
    // 優越関係確認
    const DominanceCheck::Result has_dominance
      = DominanceCheck::detect(repetition_counter.history(), new_hash);
    if (has_dominance == DominanceCheck::LOSE)
      return winByLoop(alt(P));
    if (has_dominance == DominanceCheck::WIN)
      return winByLoop(P);
    // 連続王手駒捨て
    if (move.capturePtype() == PTYPE_EMPTY) {
      const int sacrifice_count = countSacrificeCheck2(curDepth());
      if (sacrifice_count == 2) {
	// 3回目は指さない
	const Position to = move.to();
	int offence = state().countEffect(P, to) + (move.isDrop() ? 1 : 0);
	const int deffense = state().hasEffectBy(alt(P), to); // max1
	if (offence <= deffense)
	  offence += AdditionalEffect::count2(state(), to, P);
	if (offence <= deffense) {
	  return winByLoop(alt(P));
	}
      }
    }
  }

  // 探索
  int result;
  NextMove<P> helper(this, search_move, w, &result, in_pv);

  recorder.addNodeCount();  
  const eval_t old_eval = eval;
  ApplyMoveOfTurn::doMove(eval, state(), move);
  doUndoMoveOrPass<P,NextMove<P> >
    (new_hash, move, record_stack.nextSeed(), helper);
  eval = old_eval;

  if (move.isPass())
    pass_count.dec(P);

  return result;
}

template <osl::Player P>
int osl::search::AlphaBeta2::
alphaBetaSearchAfterMove(const MoveLogProb& moved, Window w,
			 bool in_pv)
{
  assert(w.alpha(P) % 2);
  assert(w.beta(P) % 2);
  assert(alt(P) == state().getTurn());
  assert(P == moved.getMove().player());
  assert(eval::notLessThan(P, w.beta(P), w.alpha(P)));

  // Pが指した後でPの王に利きがある => 直前の手が非合法手
  if (EffectUtil::isKingInCheck(P, state())) {
    return this->minusInfty(P);
  }
  const Player Turn = PlayerTraits<P>::opponent;
  const size_t previous_node_count = nodeCount();
  int result;
  // 局面表が利用不可能の場合にこの関数と子孫で利用するrecord
  // TODO: class に max_depth だけ持たせるべき
  boost::scoped_ptr<SimpleHashRecord> record_if_unavailable;
  SimpleHashRecord *record 
    = table->allocate(currentHash(), curLimit());
  const bool has_table_record = record;
  if (! record) {
    record_if_unavailable.reset(new SimpleHashRecord());
    record = record_if_unavailable.get(); // memorize してはいけない
  }
  *lastRecordPtr(0) = record;
  record->is_king_in_check = EffectUtil::isKingInCheck(Turn, state());
#if 0
  // harmful now
  if (pass_count.loopByBothPass()) {
    return quiesce<Turn>(w);
  }
#endif
  ++node_count;
  int consumption = moved.getLogProb();
  if (record->is_king_in_check)
    consumption = std::min(150, consumption);
  
  // hash の手がない場合のiid
  if (in_pv 
      && (! record->bestMove().getMove().isNormal())) {
    for (int limit = curLimit(); limit > consumption+200;
	 limit -= 200) {
      searchAllMoves<Turn>(moved.getMove(), limit, 
			   record, w);
      if (! record->bestMove().validMove()) {
	Move quiesce_best = record->qrecord.bestMove();
	if (quiesce_best.isNormal())
	  record->setBestMove(SearchMove(MoveLogProb(quiesce_best, 100)));
      }
    }
  }
  if (! in_pv) {
    // null window search
    result = searchAllMoves<Turn>
      (moved.getMove(), consumption, record, 
       Window(w.alpha(P), w.alpha(P)));
  } else {
    // normal search
    result = searchAllMoves<Turn>(moved.getMove(), consumption, 
				  record, w);
  }
  // extension if the alpha value is updated
  if (eval::betterThan(P, result, w.alpha(P))) {
    const bool is_pass = moved.getMove().isPass();
    if ((! in_pv && ! is_pass)
	|| (consumption > 100 && ! is_pass)
	|| (in_pv && is_pass)) {
      result = searchAllMoves<Turn>(moved.getMove(), 100, record, w);
    }
  }

  if (has_table_record)
    record->addNodeCount(nodeCount() - previous_node_count);
  return result;
}

template <osl::Player Turn>
int osl::search::AlphaBeta2::
searchAllMoves(Move m, int limit_consumption, SimpleHashRecord *record, 
	       Window w)
{
  const Player P = PlayerTraits<Turn>::opponent;
  recorder.tryMove(MoveLogProb(m, limit_consumption),
		   w.alpha(P), curLimit());
  subLimit(limit_consumption);

  const int result = searchAllMoves<Turn>(record, w);

  addLimit(limit_consumption);
  recorder.recordValue(MoveLogProb(m, limit_consumption),
		       result,eval::betterThan(P, result, w.alpha(P)),
		       curLimit());
  return result;
}

template <osl::Player P>
void osl::search::AlphaBeta2::
testThreatmate(SimpleHashRecord *record)
{
  if ((! record->is_king_in_check)
      && (! (record && record->threatmate().isThreatmate(P)))
      && tryThreatmate())
  {
    int threatmate_limit = 4500-curDepth()*1000;
    threatmate_limit = std::max(threatmate_limit, 100);
    if (true /*record_memorize*/)
    {
      threatmate_limit = record->qrecord.threatmateNodesLeft(threatmate_limit);
    }
    else
    {
      threatmate_limit /= 2;		// for safety against multiple calls
    }
    Move threatmate_move;
    recorder.gotoCheckmateSearch(state(), threatmate_limit);
    const bool threatmate
      = isThreatmateState<P>(threatmate_limit, threatmate_move, 
			     record->qrecord.threatmate_oracle);
    recorder.backFromCheckmateSearch();
    if (threatmate)
    {
      record->threatmate().setThreatmate(P, threatmate_move);
    }
  }
}

template <osl::Player P>
bool osl::search::AlphaBeta2::
tryCheckmate(SimpleHashRecord *record, Move& checkmate_move)
{
  int checkmate_limit = 1;
  if (root_limit >= 500) {
    int depth = curDepth();
    if (root_limit >= 700 && depth <= 3) {
      if (/*record_memorize &&*/ (depth <= 1))
	checkmate_limit = checkmate::limitToCheckCount(3500);
      else if (/* record_memorize &&*/ (depth == 2))
	checkmate_limit = 1000;
      else if (/* record_memorize &&*/ (depth == 3))
	checkmate_limit = 200;
    }
    else if (((root_limit - curLimit()) <= 600) || (depth <= 5))
    {
      assert(static_cast<unsigned int>(curLimit()) < 4096);
      checkmate_limit = checkmate::limitToCheckCount(curLimit());
    }
    const SimpleHashRecord *parent = lastRecord(1);
    if (record->threatmate().mayHaveCheckmate(alt(P))
	|| (parent && parent->threatmate().maybeThreatmate(alt(P))))
      checkmate_limit += std::max(100, checkmate_limit);
    if (root_limit < 600)
      checkmate_limit /= 2;
  }
  if (true /*record_memorize*/)
  {
    // 詰将棋はある程度深さが増えたときだけ呼ぶ
    checkmate_limit = record->qrecord.checkmateNodesLeft(checkmate_limit);
    if (checkmate_limit <= 0)
      return false;
  }
  else
  {
    checkmate_limit /= 2;		// for safety against multiple calls
  }
  
  // 相手を詰ますことを考える 
  recorder.gotoCheckmateSearch(state(), checkmate_limit);
  const bool win = isWinningState<P>
    (checkmate_limit, checkmate_move, record->qrecord.attack_oracle);
  recorder.backFromCheckmateSearch();
  return win;
}

template <osl::Player P>
bool osl::search::AlphaBeta2::
tryCheckmateAgain(SimpleHashRecord *record, Move& checkmate_move,
		  int node_count, int best_value)
{
  int checkmate_limit = 1;
  if (EvalTraits<P>::betterThan(eval.captureValue(newPtypeO(P,KING)), best_value))
    checkmate_limit = node_count / 2; // この局面は必死 or 詰将棋以外のalt(P)の勝
  else 
    checkmate_limit = node_count / 8;

  checkmate_limit += 100;
  if (true /*record_memorize*/)
    checkmate_limit = record->qrecord.checkmateNodesLeft(checkmate_limit*2);
  recorder.gotoCheckmateSearch(state(), checkmate_limit);
  const bool win = isWinningState<P>
    (checkmate_limit, checkmate_move, record->qrecord.attack_oracle);
  recorder.backFromCheckmateSearch();

  return win;
}

template <osl::Player P>
int osl::search::AlphaBeta2::
searchAllMoves(SimpleHashRecord *record, Window w)
{
#ifndef NDEBUG
  checkPointSearchAllMoves();
#endif
  assert(P == state().getTurn());
  search_assert(w.isConsistent(), lastMove());
  assert(curLimit() >= 0);

  assert(hasLastRecord(1));
  const SimpleHashRecord *parent = lastRecord(1);
  const int node_count_at_beginning = nodeCount();

  const bool in_pv = ! w.null();

  // テーブルにある値を調べる
  if (record) {
    if (! in_pv) {
      int table_value;
      if (record->hasGreaterLowerBound<P>(curLimit(), w.alpha(P), 
					  table_value)) {
	assert(eval::isConsistentValue(table_value));
	w.alpha(P) = table_value + EvalTraits<P>::delta;
	if (EvalTraits<P>::betterThan(table_value, w.beta(P))) {
	  recorder.tableHitLowerBound(P, table_value, w.beta(P), curLimit());
	  return table_value;
	}
      } 
      if (record->hasLesserUpperBound<P>(curLimit(), w.beta(P), table_value)) {
	assert(eval::isConsistentValue(table_value));
	w.beta(P) = table_value - EvalTraits<P>::delta;
	if (EvalTraits<P>::betterThan(w.alpha(P), table_value))
	{
	  recorder.tableHitUpperBound(P, table_value, w.alpha(P), curLimit());
	  return table_value;
	}
      }
    }

    Move checkmate_move=Move::INVALID();
    if ((!record->is_king_in_check)
	&& record->qrecord.checkmateNodesLeft(1)
	&& (checkmate::ImmediateCheckmate::hasCheckmateMove<P>
	    (state(), checkmate_move)))
    {
      recordWinByCheckmate(P, record, checkmate_move);
      return winByCheckmate(P);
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
    recorder.gotoCheckmateSearch(state(), additional_limit);
    const bool win = isWinningState<P>(additional_limit, checkmate_move, 
				       record->qrecord.attack_oracle);
    recorder.backFromCheckmateSearch();
    if (win) {      
      assert(checkmate_move.isValid());
      recordWinByCheckmate(P, record, checkmate_move);
      return winByCheckmate(P);
    }
#endif
  }
#ifdef OSL_SMP
  parallelSearch.checkStop();
#endif

  search_assert(w.isConsistent(), lastMove());
  const int initial_alpha = w.alpha(P);

#ifndef DONT_USE_CHECKMATE
  // 詰めろを考える
  testThreatmate<P>(record);
#endif
  // 探索前に ThreatmateState を設定
  record->threatmate().update(P, (parent ? &(parent->threatmate()) : 0), 
			      EffectUtil::isKingInCheck(P, state()));

  MoveLogProb best_move;	// invalidated
  int best_value = minusInfty(P);
  int tried_moves = 0;

  MoveGenerator& generator = generators[curDepth()];
  // テーブルの最善手を試す
  const MoveLogProb best_move_in_table = record->bestMove().moveLogProb();
  generator.init(curLimit(), record, state(), 
		 best_move_in_table.getMove());

  if (best_move_in_table.validMove() && 
      validTableMove(state(), best_move_in_table, curLimit())) {
    recorder.newCategory("table", curLimit());
    ++tried_moves;
    const bool cut = examineOneMove<P>
      (best_move_in_table, w, best_move, best_value, true);
    if (cut) {
      assert(best_move.validMove());
      assert(! isWinValue(alt(P), best_value));
      goto register_table;
    }
  }
  testTimeOut();

#ifndef DONT_USE_CHECKMATE
  {
    Move checkmate_move;
    if (tryCheckmate<P>(record, checkmate_move)) {
      assert(checkmate_move.isValid());
      best_value= winByCheckmate(P);
      recordWinByCheckmate(P, record, checkmate_move);
      return best_value;
    }
  }
#endif
  search_assert(w.isConsistent(), lastMove());
  if (curLimit() < 200)
    goto move_generation_failure;
    
  // TODO? 既にテーブルに登録された全ての手を試す?
  // tactical moves
  for (MoveLogProb m = generator.nextTacticalMove<P>(*this); 
       m.validMove(); m = generator.nextTacticalMove<P>(*this)) {
    ++tried_moves;
    const bool cut
      = examineOneMove<P>(m, w, best_move, best_value,
			  ! best_move.validMove());
    if (cut) {
      assert(best_move.validMove());
      mpn_cut.add(tried_moves);
      goto register_table;
    }
    // TODO: 打歩詰めはここでチェックすると早そう
  }
  // killer moves
  if ((! record->is_king_in_check)
      && ! record->threatmate().maybeThreatmate(P)
      && (curLimit() >= 300))
  {
    MoveVector killer_moves;
    getKillerMoves(killer_moves);
    for (MoveVector::const_iterator p=killer_moves.begin(); 
	 p!=killer_moves.end(); ++p) {
      ++tried_moves;
      const bool cut
	= examineOneMove<P>(MoveLogProb(*p, 300),
			    w, best_move, best_value,
			    ! best_move.validMove());
      generator.registerMove(state(), *p);
      if (cut) {
	assert(best_move.validMove());
	mpn_cut.add(tried_moves);
	goto register_table;
      }
    }
  }
  // null move pruning 
  assert(record->is_king_in_check == EffectUtil::isKingInCheck(P, state()));
  if (/*! in_pv
      &&*/ ! record->is_king_in_check
      && ! record->threatmate().maybeThreatmate(P))
  {
    const int pass_consumption = (curLimit() >= 500) ? 300 : 200;
    ++tried_moves;
    const bool cut
      = examineOneMove<P>(MoveLogProb(Move::PASS(P), pass_consumption),
			  w, best_move, best_value,
			  ! best_move.validMove());
    if (cut) {
      mpn_cut.add(tried_moves);
      goto register_table;
    }
  }
  // TODO: pass の後の最善手
  // other moves
  for (MoveLogProb m = generator.nextMove<P>(*this); 
       m.validMove(); m = generator.nextMove<P>(*this)) {
    ++tried_moves;
    const bool cut
      = examineOneMove<P>(m, w, best_move, best_value,
			  ! best_move.validMove());
    if (cut) {
      assert(best_move.validMove());
      setKillerMove(best_move.getMove());
      mpn_cut.add(tried_moves);
      goto register_table;
    }
  }
#if 1
  if (tried_moves <= 1) {
    // goto quiescence search if tried move is only null move
    goto move_generation_failure;
  }
#endif
  mpn.add(tried_moves);
register_table:
  assert(best_value == minusInfty(P) || best_move.validMove());
  assert(eval::isConsistentValue(best_value));

  if (record && record->threatmate().maybeThreatmate(P)) {
    // もう一度，相手を詰ますことを考える
#ifndef DONT_USE_CHECKMATE
    Move checkmate_move=Move::INVALID();
    if (tryCheckmateAgain<P>(record, checkmate_move, 
			     nodeCount() - node_count_at_beginning,
			     best_value)) {
      assert(checkmate_move.isValid());
      best_value= winByCheckmate(P);
      recordWinByCheckmate(P, record, checkmate_move);
      return best_value;
    }
  }
#endif
  if (isWinValue(alt(P), w.alpha(P)))
  {
    // TODO: 直前の着手が(やけくそ)王手の連続だった場合
    // 必死ではなくて詰扱いの方が良い可能性はある
    best_value = brinkmatePenalty(P, curLimit()) + eval.value();

    // (この深さでは)上限==下限
    record->setAbsoluteValue(best_move, best_value, curLimit());
    return best_value;
  }
  else if (EvalTraits<P>::betterThan(w.alpha(P), initial_alpha)) {
    if (best_move.validMove()) {
      best_move.setLogProb(RealizationProbability::TableMove);
      record->setLowerBound(P, curLimit(), 
			    SearchMove(best_move), best_value);
    }
  }
  if (EvalTraits<P>::betterThan(w.beta(P), best_value)) {
    if (best_move.validMove()) {
      best_move.setLogProb(RealizationProbability::TableMove);
      record->setUpperBound(P, curLimit(), 
			    SearchMove(best_move), best_value);
    }
  }
  return best_value;
move_generation_failure:
  // 手を生成できなかった
  // limit が 200 未満だった場合と，以上だったが move generator が limit 以下の手を生成できなかった場合ここに来る
  best_value = quiesce<P>(w);
  if (record)
  {
    if (EvalTraits<P>::betterThan(best_value, initial_alpha)) {
      if (EvalTraits<P>::betterThan(w.beta(P), best_value)) {
	record->setAbsoluteValue(MoveLogProb(), best_value, curLimit());
      } else {
	recordLowerBound(P, record, curLimit(), SearchMove(), best_value);
      }
    }
    else 
    {
      assert(EvalTraits<P>::betterThan(w.beta(P), best_value));
      recordUpperBound(P, record, curLimit(), SearchMove(), best_value);
    }
  }
  assert(eval::isConsistentValue(best_value));
  return best_value;
}

template <osl::Player P>
bool osl::search::AlphaBeta2::
examineOneMove(const MoveLogProb& m, Window& w, MoveLogProb& best_move,
	       int& best_value, bool in_pv)
{
  assert(eval::betterThan(P, w.alpha(P), best_value));
  const int result = alphaBetaSearch<P>(m, w, in_pv);
  if (eval::betterThan(P, result, best_value)) {
    best_value = result;
    best_move = m;
    if (eval::betterThan(P, best_value, w.alpha(P))) {
      w.alpha(P) = result + EvalTraits<P>::delta;;
      assert(best_move.validMove());
      if (eval::betterThan(P, result, w.beta(P))) {
	return true;
      }
    }
  }
  return false;
}

template <osl::Player P>
int osl::search::AlphaBeta2::
quiesce(Window w)
{
  testTimeOut();
  typedef QuiescenceSearch<eval_t> qsearcher_t;
  qsearcher_t qs(static_cast<SearchStateCore&>(*this), *table);
  Move last_move = lastMove();
  if (last_move.isInvalid())
    last_move = Move::PASS(alt(P));

  // 静止探索が詰将棋読みすぎ?
  // knight capture depth を何とかする
  int result = // eval.value();
    qs.template search<P>(w.alpha(P), w.beta(P), eval, last_move, 2);

  node_count += qs.nodeCount();
  recorder.addQuiescenceCount(qs.nodeCount());
  return result;
}

bool osl::search::AlphaBeta2::
isReasonableMove(Move /*move*/, int /*pawn_sacrifice*/)
{
  return true;
}

void osl::search::AlphaBeta2::
showPV(std::ostream& os, Move m) const
{
  assert(m.isNormal()); // do not pass at root
  MoveVector moves;
  moves.push_back(m);
  HashKey key = currentHash().newHashWithMove(m);
  table->getPV(key, moves);

  for (size_t i=0; i<moves.size(); ++i) {
    os << record::csa::show(moves[i]) << " ";
  }
  os << std::endl;
}

/* ------------------------------------------------------------------------- */

#endif /* _ALPHABETA_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
