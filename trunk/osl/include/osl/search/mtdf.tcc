#ifndef _MTDF_TCC
#define _MTDF_TCC
#include "osl/search/mtdf.h"
#include "osl/search/searchMoveVector.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/category/categoryListUtil.h"
#include "osl/record/csa.h"
#include <stdexcept>
#include <iostream>

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
MTDF(const HashEffectState& s, Table& t, const Recorder& r) 
  : base_t(r, &t), state(s), 
    checkmate_searcher(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, 
		      base_t::table->isVerbose()),
    memory_tester(s, checkmate_searcher, history, &t, r),
    timer(60)
{
  setInitialGuess();
}
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
~MTDF() 
{
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
void osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
setInitialGuess(int guess) 
{
  threshold = (guess & (~1)); 
  threshold -= eval::delta(state.getTurn());
  assert(threshold % 2);
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
void osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
setInitialGuess() 
{ 
  const Eval eval(state);
  setInitialGuess(eval.value());
}

/* ------------------------------------------------------------------------- */
/*	Methods for the toplevel loop					     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
const osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
computeBestMoveIteratively(int limit, const int step, 
			   const int initial_limit, int node_limit, 
			   const RealTime& timer)
{
  this->timer = timer;
  base_t::recorder.resetNodeCount();
  int limit_iterative=initial_limit;
  Move best_move = Move::PASS();
  try
  {
    while (limit_iterative < limit)
    {
      if (base_t::table->isVerbose())
	std::cerr << "iteration " << limit_iterative 
		  << " " << timer.getTimeLeftApprox() << " left\n";
      best_move = computeBestMove(limit_iterative, timer);
      if (base_t::table->isVerbose())
	std::cerr << "selected " << record::csa::show(best_move) << "\n";
#ifndef DONT_USE_CHECKMATE
      base_t::recorder.checkmateStatus(checkmate_searcher.searcher(BLACK).getTotalNodeCount());
      base_t::recorder.checkmateStatus(checkmate_searcher.searcher(WHITE).getTotalNodeCount());
#endif
      if (! best_move.isPass())
      {
	// depth を 200 増やすと8倍くらいになるだろうという読み
	// 終盤は20倍になることもある
	if ((base_t::recorder.currentNodeCount() *8 > node_limit)
	    || (timer.getTimeLeftApprox() <= 1))
	{
	  if (base_t::table->isVerbose())
	    std::cerr << "iteration stop\n";
	  return best_move;
	}
      }
      limit_iterative += step;
    }
    if (base_t::table->isVerbose())
      std::cerr << "final iteration " << limit
		<< " " << timer.getTimeLeftApprox() << " left\n";
    while (true)
    {
      best_move = computeBestMove(limit, timer);
      if (! best_move.isPass())
	break;

      // ほっておくと投了
      if (limit >= 2000)
	break;

      limit += 200;
      if (base_t::table->isVerbose())
	std::cerr << "extend limit to " << limit << " before resign\n";
    }
  }
  catch (std::exception& e)
  {
    std::cerr << "std exception " << e.what() << "\n";
  }
  catch (...)
  {
    std::cerr << "unkown exception\n";
  }
  if (base_t::table->isVerbose())
    std::cerr << "selected " << record::csa::show(best_move) << "\n";
  return best_move;
}

/**
 * メインの探索.
 * 最初に low/high fail を判定し専用関数に後を任せる
 */
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
const osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
computeBestMoveOfPlayer(int limit)
{
  if (base_t::isWinValue(P, threshold))
  {
    threshold = base_t::windowMax(P) - eval::delta(P);
  }
  assert(threshold % 2);
  base_t::recorder.startSearch(limit);
  SimpleHashRecord *record = base_t::table->allocate(state.getHash(), limit);
  memory_tester.setState(state, &record);

  // まずテーブルを牽く
  SearchMove best_move_in_table;
  if (record)
  {
    best_move_in_table = record->bestMove();
    int tableVal;
    if (NullWindowUtil<P,base_t>::isOutOfWindow(*record, limit, 
						NullWindow(threshold), 
						tableVal, base_t::recorder))
      return best_move_in_table.getMove();
  }

  // 全てのカテゴリの手を集める
  SearchMoveSet move_set_in_stack;
  SearchMoveSet& move_set = (record ? record->moves() : move_set_in_stack);
  while (true)
  {
    const category::CategoryEnv env(&state, limit, &history);
    CategoryListUtil::gatherAllMoves<MoveGenerator>(env, move_set);
    if ((move_set.size() > 1) || (limit > 2000))
      break;
    limit += 100;
  }
  if (move_set.size() == 1)
    return move_set.begin()->getMove();

#ifndef DONT_USE_CHECKMATE
  // 詰将棋を呼んでみる root では沢山呼んでも問題ない
  if (record)
  {
    const int check_limit = (limit < 600) ? 800 : 3800;
    const int checkmate_max = checkmate::limitToCheckCount(check_limit);
    const int checkmate_node = record->checkmateNodesLeft(checkmate_max);
    if (checkmate_node > 0)
    {
      PathEncoding path(state.getTurn(), history.size()); // TODO: path 管理
      const bool my_king_in_check
	= state.hasEffectBy(alt(P),state.template getKingPosition<P>());
      if (my_king_in_check)
      {
	// 相手から王手がかかっている
	unsigned short oracle_age_dummy = 0;
	base_t::recorder.gotoCheckmateSearch(state, checkmate_node);
	const bool lose = checkmate_searcher.template isLosingState<P>
	  (checkmate_node, state, path, 
	   (record ? record->oracle_age : oracle_age_dummy), history.lastMove());
	base_t::recorder.backFromCheckmateSearch();
	if (lose)
	{
	  if (record)
	    base_t::recordLoseByCheckmate(P, record);
	  return Move::PASS();
	}
      }
      // 詰まされなければ，相手を詰ますことを考える 
      {
	Move checkmateMove;
	unsigned short oracle_age_dummy = 0;
	base_t::recorder.gotoCheckmateSearch(state, checkmate_node);
	const bool win = checkmate_searcher.template isWinningState<P>
	  (checkmate_node, state, path, checkmateMove,
	   (record ? record->oracle_age : oracle_age_dummy));
	base_t::recorder.backFromCheckmateSearch();
	if (win)
	{
	  if (record)
	    base_t::recordWinByCheckmate(P, record, checkmateMove);
	  return checkmateMove;
	}
      }
      // 詰めろを考える
      if ((! my_king_in_check)
	  && (! (record && record->threatmate.isThreatmate())))
      {
	Move threatmate_move;
	unsigned short oracle_age_dummy = 0;

	state.changeTurn();
	PathEncoding threatmate_path(state.getTurn());
	base_t::recorder.gotoCheckmateSearch(state, checkmate_node);
	const bool threatmate 
	  = checkmate_searcher.template isWinningState<PlayerTraits<P>::opponent>
	  (checkmate_node, state, threatmate_path, threatmate_move,
	   oracle_age_dummy);
	base_t::recorder.backFromCheckmateSearch();
	state.changeTurn();
	if (threatmate)
	{
	  if (record)
	    record->threatmate.setThreatmate();
	  if (base_t::table->isVerbose())
	    std::cerr << "root threatmate " << threatmate_move << "\n";
	}
      }
    }
  }
#endif
  /**
   * threshold を越えた手と越えなかった手を入れる場所
   */
  SearchMoveSorter<P> lower_moves, higher_moves;

  /** 
   * 現在の最善手の評価値 threshold によって upperbound だったり
   * lower bound だったりするので threshold を変更する時は注意 
   */
  int currentVal = base_t::minusInfty(P);
  // 最初に前回の最善手を試す
  base_t::recorder.newCategory("table",limit);
  if (base_t::validTableMove(state, best_move_in_table.moveLogProb(), limit))
  {
    SearchMove trying_move = best_move_in_table;
    trying_move.setLogProbAtMost(Probabilities::tableMove+3);

    int val = base_t::minusInfty(P);
    assert(! eval::isConsistentValue<eval_t>(val));

  assert(! base_t::isWinValue(BLACK, threshold));
  assert(! base_t::isWinValue(WHITE, threshold));
    if (testMove<P>(trying_move, val, currentVal, limit))
    {
      if (base_t::isWinValue(alt(P), currentVal))
	return trying_move.getMove();
      threshold = currentVal + eval::delta(P);
      // record->bestMoveはアドレスがとれない
      SearchMove *stored_move = move_set.find(trying_move.getMove());
      higher_moves.insert(std::make_pair(currentVal, stored_move));
    }
    else if (! base_t::isWinValue(alt(P), val))
    {
      threshold = currentVal - eval::delta(P);
      currentVal = base_t::minusInfty(P);
    }
  }

  // すべての手を試す
  SearchMoveVector all_moves;
  for (SearchMoveSet::iterator p=move_set.begin(); p!=move_set.end(); ++p)
  {
    if (higher_moves.empty() 	// 重複させない
	|| (p->getMove() != higher_moves.begin()->second->getMove()))
    {
      p->setLogProbAtMost(1000);	// 初手だけは漏れの無いように
      all_moves.push_back(&*p);
    }
  }
  all_moves.sortByProbability();
  examineMoves<P>("uniqued moves", currentVal, limit, all_moves,
		  lower_moves, higher_moves);

  if (higher_moves.empty()) {
    // low fail
    return retryByLowerF<P>(record, limit, lower_moves, higher_moves);
  }
  // high fail: loop 先頭での threshold の値以上の手を複数確認
  return selectBestMoveByHigherF<P>(record, limit, lower_moves, higher_moves);
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
void osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *category_name, 
	     int& currentVal, int limit, const SearchMoveVector& moves, 
	     SearchMoveSorter<P>& lower_moves, SearchMoveSorter<P>& higher_moves) 
{
  base_t::recorder.newCategory(category_name, limit);
  for (SearchMoveVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    if (base_t::isWinValue(P, currentVal))
    {
      assert(! higher_moves.empty());
      return;
    }
    if (ShouldPromoteCut::canIgnore((*p)->getMove()))
      continue;
    
    int val;
  assert(! base_t::isWinValue(BLACK, threshold));
  assert(! base_t::isWinValue(WHITE, threshold));
    if (testMove<P>(**p, val, currentVal, limit))
    {
      threshold = currentVal + eval::delta(P);
      higher_moves.insert(std::make_pair(currentVal, *p));
      if ((moves.size() > 30) && base_t::table->isVerbose())
      {
	std::cerr << currentVal << " ";
	csaShow(std::cerr, (*p)->getMove());
	std::cerr << "\n";
      }
    }
    if (higher_moves.empty() 
	&& (! base_t::isWinValue(alt(P), val)))
    {
      // low fail しそうなのでためておく
      lower_moves.insert(std::make_pair(val, *p));
      threshold = val - eval::delta(P); // どんどん f を下げて後で試す
      currentVal = threshold - eval::delta(P);
    }
  }
  assert(higher_moves.isValidAll());
#ifndef DONT_USE_CHECKMATE
  base_t::recorder.checkmateStatus(checkmate_searcher.searcher(BLACK).getTotalNodeCount());
  base_t::recorder.checkmateStatus(checkmate_searcher.searcher(WHITE).getTotalNodeCount());
#endif
}
  
/**
 * トップレベル ループ (一度 low fail した後)
 * 
 * threshold を下げながら探索し，threshold を越える候補手ができたら selectBestMoveByHigherF へ
 */
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
const osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
retryByLowerF(SimpleHashRecord *record, int limit, 
	      SearchMoveSorter<P>& lower_moves, SearchMoveSorter<P>& higher_moves)
{
  assert(higher_moves.empty());
  assert(lower_moves.isValidAll());
  SearchMoveVector moves;
  while (higher_moves.empty() && (lower_moves.size() > 1))
  {
    base_t::recorder.recordTopLevelLowFail(lower_moves.begin()->second->moveLogProb(),
					   threshold);
    if (base_t::table->isVerbose())
      std::cerr << "low fail " << threshold << "\n";
    for (typename SearchMoveSorter<P>::const_iterator p=lower_moves.begin(); p!=lower_moves.end(); ++p)
      moves.push_back(p->second);
    lower_moves.clear();
    // 負けの指し手は登録されないので lower moves はだんだん減ってゆく可能性があある
    int currentVal = base_t::minusInfty(P);
    examineMoves<P>("low fail", currentVal, limit, 
		    moves, lower_moves, higher_moves);
    moves.clear();
    threshold -= Eval::captureValue(newPtypeO(BLACK,PAWN))*eval::delta(P)*4; // 歩8枚さらに下げる
    threshold = EvalTraits<P>::max(threshold, base_t::winThreshold(alt(P)));
  }

  if (! higher_moves.empty())
    return selectBestMoveByHigherF<P>(record, limit, 
				      lower_moves, higher_moves);

  if (lower_moves.size() == 0)
    return Move::PASS();

  assert(lower_moves.size() == 1);
  const SearchMove *best_move = lower_moves.begin()->second;
  const int val = lower_moves.begin()->first;
  assert(limit >= 0);
  if (record)
    base_t::recordLowerBound(P, record, limit, *best_move, val);
  base_t::recorder.finishSearch(best_move->moveLogProb(), 
				val, base_t::table->isVerbose());
  threshold = val - eval::delta(P);
  return best_move->getMove();
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
const osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
selectBestMoveByHigherF(SimpleHashRecord *record,
			int limit, SearchMoveSorter<P>& lower_moves, 
			SearchMoveSorter<P>& higher_moves)
{
  assert(higher_moves.isValidAll());
  assert(lower_moves.isValidAll());
  base_t::recorder.recordTopLevelHighFail(higher_moves.begin()->second->moveLogProb(),
					  threshold);
  // lower_moves から可能性のある手を拾う
  {
    assert(! higher_moves.empty());
    int currentVal = higher_moves.begin()->first;
    threshold = currentVal + eval::delta(P);
    SearchMoveVector moves_maybe_beyond_f;
    for (typename SearchMoveSorter<P>::const_iterator p=lower_moves.begin(); 
	 p!=lower_moves.end(); ++p)
    {
      // p->first には 上限が入っている， lower_moves は上限の高い順に並んでいる
      if (! eval::betterThan(P, p->first, threshold))
	break;
      moves_maybe_beyond_f.push_back(p->second);
    }
    examineMoves<P>("high fail", currentVal, limit,
		    moves_maybe_beyond_f, lower_moves, higher_moves);
  }
#if 0
  // 効果不明
  triageMovesSpeculatively<P>(higher_moves, limit);
#endif  
  while (higher_moves.size() > 1)
  {
    if (base_t::table->isVerbose())
      higher_moves.dump(5);
    typename SearchMoveSorter<P>::iterator p = higher_moves.begin();
    int bestValue = p->first;
    if (base_t::isWinValue(P, bestValue))
    {
      // 十分高ければもうどの手でも良い(現在は詰みを見つけたとき)
      break;
    }

    SearchMoveSorter<P> next_jobs;
    next_jobs.insert(*p);
    while (++p != higher_moves.end())
    {
      threshold = bestValue + eval::delta(P);

      const SearchMove *target = p->second;
      SearchMove move_to_try = *target;
      if (higher_moves.size() <= 3)
	move_to_try.setLogProbAtMost(Probabilities::reSearch);

      int val,maxVal=threshold-eval::delta(P);
  assert(! base_t::isWinValue(BLACK, threshold));
  assert(! base_t::isWinValue(WHITE, threshold));
      if (testMove<P>(move_to_try, val, maxVal, limit))
      {
	bestValue = val;
	next_jobs.insert(std::make_pair(val, target)); // トップ交替
	if (base_t::isWinValue(P, bestValue))
	{
	  // 十分高ければもうどの手でも良い(現在は詰みを見つけたとき)
	  break;
	}
      }
    }
    higher_moves.swap(next_jobs);
  }
  const SearchMove *best_move = higher_moves.begin()->second;
  const int bestValue = higher_moves.begin()->first;
  if (record)
  {
    // base_t::recordUpperBound(P, record, limit, *best_move, threshold-eval::delta(P));
    assert(limit >= 0);
    base_t::recordLowerBound(P, record, limit, *best_move, bestValue);
    assert(record->bestMove().getMove() == best_move->getMove());
  }
  base_t::recorder.finishSearch(best_move->moveLogProb(), 
				bestValue, base_t::table->isVerbose());
  threshold = bestValue - eval::delta(P);
  return best_move->getMove();
}

/**
 * 新たな閾値を与えて higher_moves を絞る.
 * ちまちま選別すると遅いので大雑把に閾値をあげていき，
 * upperbound が定まってから真面目に行う
 */
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
void osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
triageMovesSpeculatively(SearchMoveSorter<P>& higher_moves, int limit)
{
  while (higher_moves.size() > 1)
  {
    if (base_t::table->isVerbose())
      higher_moves.dump(5);

    SearchMoveSorter<P> next_jobs;
    typename SearchMoveSorter<P>::iterator p = higher_moves.begin();
    int bestValue = p->first;
    while (p != higher_moves.end())
    {
      threshold = bestValue + eval::delta(P)*Eval::pawnValue() + eval::delta(P);
      
      SearchMove *move_to_try = p->second; // copy
      if (higher_moves.size() <= 3)
	move_to_try->setLogProbAtMost(Probabilities::reSearch);

      int val;
      int maxVal=threshold-eval::delta(P);
  assert(! base_t::isWinValue(BLACK, threshold));
  assert(! base_t::isWinValue(WHITE, threshold));
      if (testMove<P>(*move_to_try, val, maxVal, limit))
      {
	bestValue = val;
	next_jobs.insert(std::make_pair(val, move_to_try)); // 閾値更新
      }
      ++p;
    }
    if (next_jobs.empty())
      return;
    
    higher_moves.swap(next_jobs);
  }
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
bool osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
testMove(const SearchMove& move, int& val, int& maxVal, int limit)
{
  assert(P == move.getMove().player());
  assert(P == state.getTurn());
  assert(eval::betterThan(P, threshold,maxVal));
  assert(threshold % 2);
  assert(! base_t::isWinValue(BLACK, threshold));
  assert(! base_t::isWinValue(WHITE, threshold));
  assert(! move.getMove().isPass());

  if (! timer.timeLeft())
    throw misc::NoMoreTime();

  val = memory_tester.template nullWindowSearch<P>(threshold, move, limit);
  if (eval::betterThan(P, val,maxVal))
  {
    maxVal = val;
    if (eval::betterThan(P, val,threshold))
      return true;
    // fall thru
  }
  return false;
}

#endif /* _MTDF_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
