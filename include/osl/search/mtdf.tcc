#ifndef _MTDF_TCC
#define _MTDF_TCC
#include "osl/search/mtdf.h"
#include "osl/search/shouldPromoteCut.h"
#include "osl/category/categoryListUtil.h"
#include "osl/record/csa.h"
#include "osl/eval/pieceEval.h"
#include <stdexcept>
#include <iostream>

/* ------------------------------------------------------------------------- */
/*	Constructors							     */
/* ------------------------------------------------------------------------- */

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
MTDF(const HashEffectState& s, Table& t, const Recorder& r) 
  : base_t(r, &t), state(s), 
    checkmateSearcher(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, 
		      base_t::table->isVerbose()),
    memory_tester(s, checkmateSearcher, history, &t, r),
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
osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
computeBestMoveIteratively(int limit, Move last_move, const int step, 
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
      best_move = computeBestMove(limit_iterative,last_move,timer);
#ifndef DONT_USE_CHECKMATE
      base_t::recorder.checkmateStatus(checkmateSearcher.searcher(BLACK).getTotalNodeCount());
      base_t::recorder.checkmateStatus(checkmateSearcher.searcher(WHITE).getTotalNodeCount());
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
      best_move = computeBestMove(limit,last_move,timer);
      if (! best_move.isPass())
	break;

      // ほっておくと投了
      if (limit >= 2000)
	break;

      limit += 200;
      if (base_t::table->isVerbose())
	std::cerr << "extend limit to " << limit << " before resign\n";
    }
    return best_move;
  }
  catch (std::exception& e)
  {
    std::cerr << "std exception " << e.what() << "\n";
    return best_move;
  }
  catch (...)
  {
    std::cerr << "unkown exception\n";
    return best_move;
  }
}

/**
 ** メインの探索
 * 最初に low/high fail を判定し専用関数に後を任せる
 */
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
computeBestMoveOfPlayer(int limit)
{
  assert(threshold % 2);
  base_t::recorder.startSearch(limit);
  memory_tester.setState(state);

  // まずテーブルを牽く
  const MoveLogProb *bestMoveInTable=0;
  SimpleHashRecord *record = base_t::table->allocate(state.getHash(), limit);
  if (record)
  {
    bestMoveInTable = &(record->bestMove);
    int tableVal;
    if (NullWindowUtil<P,base_t>::isOutOfWindow(*record, limit, 
						NullWindow(threshold), 
						tableVal, base_t::recorder))
      return bestMoveInTable->getMove();
  }

  // 全てのカテゴリの手を集める
  MoveLogProbSet moveSet;
  while (true)
  {
    const category::CategoryEnv env(&state, limit, &history);
    CategoryListUtil::gatherAllMoves<MoveGenerator>(env, moveSet);
    if ((moveSet.size() > 1) || (limit > 2000))
      break;
    limit += 100;
  }
#if 1
  if (record)	// 分析用: 効率を追及する時にははずしても良い
    record->moves = moveSet;
#endif
  if (moveSet.size() == 1)
    return moveSet.begin()->getMove();

#ifndef DONT_USE_CHECKMATE
  // 詰将棋を呼んでみる root では沢山呼んでも問題ない
  if (record)
  {
    const int check_limit = (limit < 800) ? 800 : 3800;
    const int rootCheckmateMax = checkmate::limitToCheckCount(check_limit);
    int rootCheckmateLimit = rootCheckmateMax - record->checkmateNodes;
    if (rootCheckmateLimit >= 0)
    {
      PathEncoding path(state.getTurn(), history.size()); // TODO: path 管理
      record->checkmateNodes = rootCheckmateMax;
      if (state.hasEffectBy(alt(P),state.template getKingPosition<P>()))
      {
	// 相手から王手がかかっている
	unsigned short oracle_age_dummy = 0;
	base_t::recorder.gotoCheckmateSearch(state, rootCheckmateLimit);
	const bool lose = checkmateSearcher.template isLosingState<P>
	  (rootCheckmateLimit, state, path, 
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
	base_t::recorder.gotoCheckmateSearch(state, rootCheckmateLimit);
	const bool win = checkmateSearcher.template isWinningState<P>
	  (rootCheckmateLimit, state, path, checkmateMove,
	   (record ? record->oracle_age : oracle_age_dummy));
	base_t::recorder.backFromCheckmateSearch();
	if (win)
	{
	  if (record)
	    base_t::recordWinByCheckmate(P, record, checkmateMove);
	  return checkmateMove;
	}
      }
    }
  }
#endif
  /**
   * threshold を越えた手と越えなかった手を入れる場所
   */
  MtdfMoveSorter<P> lowerMoves, higherMoves;

  /** 
   * 現在の最善手の評価値 threshold によって upperbound だったり
   * lower bound だったりするので threshold を変更する時は注意 
   */
  int currentVal = base_t::minusInfty(P);
  // 最初に前回の最善手を試す
  base_t::recorder.newCategory("table",limit);
  if (bestMoveInTable 
      && base_t::validTableMove(state, *bestMoveInTable, limit))
  {
    MoveLogProb tryingMove=*bestMoveInTable;
    tryingMove.setLogProbAtMost(Probabilities::tableMove);

    int val = base_t::minusInfty(P);
    assert(! eval::isConsistentValue<eval_t>(val));

    if (testMove<P>(tryingMove, val, currentVal, limit))
    {
      threshold = currentVal + eval::delta(P);
      higherMoves.insert(std::make_pair(currentVal, tryingMove));
    }
    else if (! base_t::isWinValue(alt(P), val))
    {
      threshold = currentVal - eval::delta(P);
      currentVal = base_t::minusInfty(P);
    }
  }

  // すべての手を試す
  MoveLogProbVector allMoves;
  for (MoveLogProbSet::const_iterator p=moveSet.begin(); p!=moveSet.end(); ++p)
  {
    if (higherMoves.empty() 
	|| (p->getMove() != higherMoves.begin()->second.getMove()))
    allMoves.push_back(*p);
  }
  allMoves.sortByProbability();
#if 1
  for (MoveLogProbVector::iterator p=allMoves.begin(); p!=allMoves.end(); ++p)
  {
    p->setLogProbAtMost(1000);	// 初手だけは漏れの無いように
  }
#endif
  examineMoves<P>("uniqued moves", currentVal, limit, allMoves,
		  lowerMoves, higherMoves);

  if (higherMoves.empty()) {
    // low fail
    return retryByLowerF<P>(record, limit, lowerMoves, higherMoves);
  }
  // high fail: loop 先頭での threshold の値以上の手を複数確認
  return selectBestMoveByHigherF<P>(record, limit, lowerMoves, higherMoves);
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
void osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
examineMoves(const char *categoryName, 
	     int& currentVal, int limit, const MoveLogProbVector& moves, 
	     MtdfMoveSorter<P>& lowerMoves, MtdfMoveSorter<P>& higherMoves) 
{
  base_t::recorder.newCategory(categoryName, limit);
  for(MoveLogProbVector::const_iterator p=moves.begin(); p!=moves.end(); ++p)
  {
    if (base_t::isWinValue(P, currentVal))
    {
      assert(! higherMoves.empty());
      return;
    }
    if (ShouldPromoteCut::canIgnore(p->getMove()))
      continue;
    
    int val;
    if (testMove<P>(*p, val, currentVal, limit))
    {
      threshold = currentVal + eval::delta(P);
      higherMoves.insert(std::make_pair(currentVal, *p));
      if ((moves.size() > 30) && base_t::table->isVerbose())
      {
	std::cerr << currentVal << " ";
	csaShow(std::cerr, p->getMove());
	std::cerr << "\n";
      }
    }
    if (higherMoves.empty() 
	&& (! base_t::isWinValue(alt(P), val)))
    {
      // low fail しそうなのでためておく
      lowerMoves.insert(std::make_pair(val, *p));
      threshold = val - eval::delta(P); // どんどん f を下げて後で試す
      currentVal = threshold - eval::delta(P);
    }
  }
#ifndef DONT_USE_CHECKMATE
  base_t::recorder.checkmateStatus(checkmateSearcher.searcher(BLACK).getTotalNodeCount());
  base_t::recorder.checkmateStatus(checkmateSearcher.searcher(WHITE).getTotalNodeCount());
#endif
}
  
/**
 * トップレベル ループ (一度 low fail した後)
 * 
 * threshold を下げながら探索し，threshold を越える候補手ができたら selectBestMoveByHigherF へ
 */
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
retryByLowerF(SimpleHashRecord *record, int limit, 
	      MtdfMoveSorter<P>& lowerMoves, MtdfMoveSorter<P>& higherMoves)
{
  assert(higherMoves.empty());
  MoveLogProbVector moves;
  while (higherMoves.empty() && (lowerMoves.size() > 1))
  {
    base_t::recorder.recordTopLevelLowFail(lowerMoves.begin()->second, threshold);
    if (base_t::table->isVerbose())
      std::cerr << "low fail " << threshold << "\n";
    for (typename MtdfMoveSorter<P>::const_iterator p=lowerMoves.begin(); p!=lowerMoves.end(); ++p)
      moves.push_back(p->second);
    lowerMoves.clear();
    // 負けの指し手は登録されないので lower moves はだんだん減ってゆく可能性があある
    int currentVal = base_t::minusInfty(P);
    examineMoves<P>("low fail", currentVal, limit, 
		    moves, lowerMoves, higherMoves);
    moves.clear();
    threshold -= Eval::pawnValue()*eval::delta(P)*8; // 歩8枚さらに下げる
    threshold = EvalTraits<P>::max(threshold, base_t::winThreshold(alt(P)));
  }

  if (! higherMoves.empty())
    return selectBestMoveByHigherF<P>(record, limit, 
				      lowerMoves, higherMoves);

  if (lowerMoves.size() == 0)
    return Move::PASS();

  assert(lowerMoves.size() == 1);
  const MoveLogProb& bestMove = lowerMoves.begin()->second;
  const int val = lowerMoves.begin()->first;
  if (record)
    base_t::recordLowerBound(P, record, limit, bestMove, val);
  base_t::recorder.finishSearch(bestMove, val, base_t::table->isVerbose());
  threshold = val - eval::delta(P);
  return bestMove.getMove();
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
osl::Move osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
selectBestMoveByHigherF(SimpleHashRecord *record,
			int limit, MtdfMoveSorter<P>& lowerMoves, 
			MtdfMoveSorter<P>& higherMoves)
{
  base_t::recorder.recordTopLevelHighFail(higherMoves.begin()->second, threshold);
  // lowerMoves から可能性のある手を拾う
  {
    assert(! higherMoves.empty());
    int currentVal = higherMoves.begin()->first;
    threshold = currentVal + eval::delta(P);
    MoveLogProbVector movesMayBeBeyondF;
    for (typename MtdfMoveSorter<P>::const_iterator p=lowerMoves.begin(); p!=lowerMoves.end(); ++p)
    {
      // p->first には 上限が入っている， lowerMoves は上限の高い順に並んでいる
      if (! eval::betterThan(P, p->first, threshold))
	break;
      movesMayBeBeyondF.push_back(p->second);
    }
    examineMoves<P>("high fail", currentVal, limit,
		    movesMayBeBeyondF, lowerMoves, higherMoves);
  }
#if 0
  // 効果不明
  triageMovesSpeculatively<P>(higherMoves, limit);
#endif  
  while (higherMoves.size() > 1)
  {
    if (base_t::table->isVerbose())
      higherMoves.dump(5);
    typename MtdfMoveSorter<P>::iterator p = higherMoves.begin();
    int bestValue = p->first;
    if (base_t::isWinValue(P, bestValue))
    {
      // 十分高ければもうどの手でも良い(現在は詰みを見つけたとき)
      break;
    }

    MtdfMoveSorter<P> nextJobs;
    nextJobs.insert(*p);
    while (++p != higherMoves.end())
    {
      threshold = bestValue + eval::delta(P);

      MoveLogProb moveToTry = p->second; // copy
      if (higherMoves.size() <= 3)
	moveToTry.setLogProbAtMost(Probabilities::reSearch);

      int val,maxVal=threshold-eval::delta(P);
      if (testMove<P>(moveToTry, val, maxVal, limit))
      {
	bestValue = val;
	nextJobs.insert(std::make_pair(val, moveToTry)); // トップ交替
	if (base_t::isWinValue(P, bestValue))
	{
	  // 十分高ければもうどの手でも良い(現在は詰みを見つけたとき)
	  break;
	}
      }
    }
    higherMoves.swap(nextJobs);
  }
  if (base_t::table->isVerbose())
    higherMoves.dump(1);
  const MoveLogProb& bestMove = higherMoves.begin()->second;
  const int bestValue = higherMoves.begin()->first;
  if (record)
  {
    base_t::recordUpperBound(P, record, limit, bestMove, threshold-eval::delta(P));
    base_t::recordLowerBound(P, record, limit, bestMove, bestValue);
  }
  base_t::recorder.finishSearch(bestMove, bestValue, base_t::table->isVerbose());
  threshold = bestValue - eval::delta(P);
  return bestMove.getMove();
}

/**
 * 新たな閾値を与えて higherMoves を絞る.
 * ちまちま選別すると遅いので大雑把に閾値をあげていき，
 * upperbound が定まってから真面目に行う
 */
template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
void osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
triageMovesSpeculatively(MtdfMoveSorter<P>& higherMoves, int limit)
{
  while (higherMoves.size() > 1)
  {
    if (base_t::table->isVerbose())
      higherMoves.dump(5);

    MtdfMoveSorter<P> nextJobs;
    typename MtdfMoveSorter<P>::iterator p = higherMoves.begin();
    int bestValue = p->first;
    while (p != higherMoves.end())
    {
      threshold = bestValue + eval::delta(P)*Eval::pawnValue() + eval::delta(P);

      MoveLogProb moveToTry = p->second; // copy
      if (higherMoves.size() <= 3)
	moveToTry.setLogProbAtMost(Probabilities::reSearch);

      int val,maxVal=threshold-eval::delta(P);
      if (testMove<P>(moveToTry, val, maxVal, limit))
      {
	bestValue = val;
	nextJobs.insert(std::make_pair(val, moveToTry)); // 閾値更新
      }
      ++p;
    }
    if (nextJobs.empty())
      return;
    
    higherMoves.swap(nextJobs);
  }
}

template <class Eval,typename MoveGenerator, typename Table, typename Recorder, typename Probabilities>
template <osl::Player P>
bool osl::search::MTDF<Eval,MoveGenerator,Table,Recorder,Probabilities>::
testMove(const MoveLogProb& move, int& val,
	 int& maxVal, int limit)
{
  assert(P == move.getMove().player());
  assert(P == state.getTurn());
  assert(eval::betterThan(P, threshold,maxVal));
  assert(threshold % 2);
  assert(! base_t::isWinValue(BLACK, threshold));
  assert(! base_t::isWinValue(WHITE, threshold));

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
