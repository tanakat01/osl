#ifndef _CHECKMATE_SEARHCER_TCC
#define _CHECKMATE_SEARHCER_TCC

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMateRecorder.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/libertyEstimator.h"
#include "osl/checkmate/pieceCost.h"
#include "osl/move_generator/addEffect.h"
#include "osl/move_action/store.h"
#include "osl/moveVector.h"
#include "osl/applyMove.h"
#include <algorithm>
/** root で未展開のままだったら打切る閾値 */
#define ROOT_NOEXPAND_TOL 100u
/** root で打切る証明数の閾値 */
#define ROOT_PROOF_TOL 65536ul
/** root で打切る反証数の閾値 */
#define ROOT_DISPROOF_TOL 65536ul


/** dfpn+ として攻撃する手の cost を調整する */
// #define ENABLE_ATTACK_COST
// #define ENABLE_DEFENSE_COST

/** 途中のノードでカウントチェックをさせない場合は以下を定義する */ 
// #define CHECKMATE_NO_INTERNAL_COUNT_CHECK

/** 打歩詰と普通の不詰を区別するときに定義
 * 定義しないと PawnCheckMate を返すべきところで NoCheckMate が帰ることがある
 * 定義すると，打歩詰になるまで，飛角歩が成らない手は読まない最適化を行う
 */
#define PAWN_CHECKMATE_SENSITIVE

/**
 * サイクル対策 (Kishimoto2003)
 */
#define CHECK_DELAY_UPWARDS

/**
 * 内部ノードの再展開抑制のための大きめの閾値 (Kishimoto2003?)
 */
#define CHECK_EXTRA_LIMIT

#define check_assert(x) assert((x) || (CheckMateRecorder::dumpStack(),0))

namespace osl
{
  namespace checkmate
  {
    static const unsigned int toleranceForExpandFailure = 24;
  
    template<Player P, class CheckMateSearcher>
    struct ChildDefenseHelper
    {
      typedef CheckMateSearcher searcher_t;
      searcher_t& searcher;
      int proofNumber, disProofNumber;
      CheckHashRecord * parent;
      CheckHashRecord *& record;
      ChildDefenseHelper(searcher_t& s,int pn, int dn,
			 CheckHashRecord *p, CheckHashRecord *&r)
	: searcher(s),proofNumber(pn),disProofNumber(dn),
	  parent(p), record(r)
      {
	check_assert((record == 0) || (! isFinal(record->proofDisProof)));
      }
      void operator()(Position p)
      {
	searcher.distance++;
	searcher.template defense<P>
	  (proofNumber, disProofNumber, parent, record);
	record->isVisited = false;
	searcher.distance--;
      }
    };

    template <Player P, class CheckMateSearcher> 
    struct ChildAttackHelper
    {
      typedef CheckMateSearcher searcher_t;
      searcher_t& searcher;
      int proofNumber, disProofNumber;
      CheckHashRecord * parent;
      CheckHashRecord *& record;
      ChildAttackHelper(searcher_t& s,int pn, int dn,
			CheckHashRecord *p, CheckHashRecord *&r)
	: searcher(s),proofNumber(pn),disProofNumber(dn),
	  parent(p), record(r)
      {
	check_assert((record == 0) || (! isFinal(record->proofDisProof)));
      }
      void operator()(Position p)
      {
	searcher.distance++;
	searcher.template attack<P>(proofNumber,disProofNumber,parent,record);
	record->isVisited = false;
	searcher.distance--;
      }
    };

    inline
    unsigned int addWithSaturation(unsigned int limit, 
				   unsigned int l, unsigned int r)
    {
      if (limit < l)
	return limit;
      const unsigned int sum = l+r;
      if (limit < sum)
	return limit;
      // guard against overflow
      if (sum < l)
	return limit;
      check_assert(r < sum);
      return sum;
    }
  } // namespace checkmate
} // namespace osl

template<typename State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
CheckmateSearcher(Player a, Table& t, size_t limit, bool verbose)
  : state(0), table(t), distance(0), 
    nodeCount(0), totalNodeCount(0), totalNodeLimit(limit),
    searchNodeLimit(0), verboseDestructor(verbose),
    attacker(a)
{
  check_assert(t.getAttacker() == attacker);
}

template<typename State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::~CheckmateSearcher()
{
  clearNodeCount();
  if (verboseDestructor && totalNodeCount)
    CheckMateRecorder::stat("~CheckmateSearcher", attacker, table.size(), 
			    totalNodeCount, totalNodeLimit);
}

// proof number が同じならdisproof number が小さい方を選ぶ
// => NoEscape より NoCheckMate を選ぶ
template<typename State,class Table,class HEstimator,class CostEstimator>
unsigned int osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
selectBestAttackMove(CheckHashRecord *record,
		     unsigned int& childBestProofNumber,
		     unsigned int& childSecondBestProofNumber,
		     unsigned int& currentDisProofNumber,
		     unsigned int& childBestDisProofNumber,
		     CheckMoveList::iterator& bestChild)
{
  {
    // TODO: 前半はループの中にいれる．後半は?
    CheckMoveList::iterator p=record->moves.begin();
    while (p != record->moves.end())
    {
      CheckMoveList::iterator nextP = p;
      ++nextP;
      if (p->record)
      {
	if (((getDisProof(p->record->proofDisProof) == 0)
	     && (p->record->proofDisProof == PawnCheckMate))
	    || ((getProof(p->record->proofDisProof) == 0)
		&& isPawnDropFoul(p->record->proofDisProof, 
				  p->move)))
	{
	  record->hasPawnCheckMate = true;
	  record->solvedMoves.splice(record->solvedMoves.begin(), 
				     record->moves, p);
	}
	else if ((p->record->isConfluence)
		 && (nextP != record->moves.end())
		 && nextP->record && (! nextP->record->isConfluence))
	{
	  record->moves.splice(record->moves.end(), record->moves, p);
	}
      }
      p = nextP;
    }
  }

  childBestProofNumber=BigProofNumber;
  childSecondBestProofNumber=BigProofNumber;
  currentDisProofNumber=0;
  childBestDisProofNumber=BigProofNumber;
  bestChild = record->moves.end();
  unsigned int sumProofs = 0;
  for (CheckMoveList::iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    const Move move=p->move;
    unsigned int childProof, childDisProof;
    if (p->record)		// move を指した後のrecord
    {
#ifndef CHECK_DELAY_UPWARDS
      if (p->record->isVisited)
	record->markLoop(p->record);
#endif
      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      childProof=getProof(childProofDisProof);
      childDisProof=getDisProof(childProofDisProof);
      if (childProof==0)
      {
	assert(! isPawnDropFoul(childProofDisProof, move));
	// 合流があって別のルートで詰と分かった場合
	bestChild = p;
	return 0;
      }
    }
    else
    {
      // childRecord が登録されていなかった場合
      HEstimator::attackH(attacker, *state, move, 
			  childProof, childDisProof);
    }
    check_assert(childProof != 0);
    if (childDisProof != 0)
    {
      p->addCost(childProof,childDisProof);
      sumProofs += childProof;
    }

    if (childProof <= childSecondBestProofNumber)
    {
      if ((childProof < childBestProofNumber)
	  || ((childProof == childBestProofNumber)
	      && (childDisProof < childBestDisProofNumber)))
      {
	bestChild=p;
	childSecondBestProofNumber=childBestProofNumber;
	childBestProofNumber=childProof;
	childBestDisProofNumber=childDisProof;
      }
      else
      {
	childSecondBestProofNumber=childProof;
      }
      currentDisProofNumber 
	= record->add(childDisProof, currentDisProofNumber);
      continue;
    }
    // 見込みの少ない合流ノードは当面無視する
    if (! (p->record && (record != p->record->parent)))
      currentDisProofNumber 
	= record->add(childDisProof, currentDisProofNumber);
  }

  for (CheckMoveList::iterator p=record->upwardMoves.begin(); 
       p!=record->upwardMoves.end(); ++p)
  {
    if (p->record)
    {
      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      const unsigned int childProof=getProof(childProofDisProof);
      if ((childProof==0)
	  && (! isPawnDropFoul(childProofDisProof, p->move)))
      {
	bestChild = p;
	return 0;
      }
    }
  }
  // (分母が)いい加減な平均
  const unsigned int proofAverage = 
    std::max((size_t)1u, sumProofs / (record->moves.size()+1)); // guard against div by 0 
  return proofAverage;
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
setUpAttackNode(unsigned int proofLimit, unsigned int disProofLimit, 
		CheckHashRecord *parent, CheckHashRecord *& record)
{
  HashKey const& hashKey=state->getHash();
  record = table.allocate(hashKey);
  if (record->needMoveGeneration()) // 初めて訪れる局面
  {
    record->parent = parent;
    record->distance = distance;
    const Position opKingPosition
      =(*state).template getKingPosition<PlayerTraits<P>::opponent>();
    if (state->hasEffectBy(P,opKingPosition)) // 逃げる手になっていなかった
    {
      record->propagateCheckMate(NoEscape);
      return true; // 詰み
    }
    if (isFinal(record->proofDisProof))
    {
      CheckMateRecorder::setLeaveReason("final by dominance");
      return true;
    }
    const size_t moveSize = 
      generateAttackMoves<P>(opKingPosition, 
			     record->moves, record->noPromoteMoves);
    if (moveSize == 0)		// 王手をかける手がない
    {
      record->propagateNoCheckMate(NoCheckMate);
      return true; // 不詰み
    }
    if ((getProof(record->proofDisProof) >= proofLimit)
	|| (getDisProof(record->proofDisProof) >= disProofLimit))
    {
      CheckMateRecorder::setLeaveReason("limit over by dominance");
      return true;
    }
  }
  else
  {
    // 合流した局面
    record->confirmParent(parent, distance, true);
    if (record->isVisited)
    {
      CheckMateRecorder::setLeaveReason("loop detection in confluence");
      return true;
    }
    const ProofDisProof& proofDisProof = record->proofDisProof;
    if (isFinal(proofDisProof))
    {
      CheckMateRecorder::setLeaveReason("final in confluence");
      return true;
    }
    if ((getProof(proofDisProof) >= proofLimit)
	|| (getDisProof(proofDisProof) >= disProofLimit))
    {
      CheckMateRecorder::setLeaveReason("limit over in confluence");
      return true;
    }
  }
  return false;
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
void osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
attack(unsigned int proofLimit, unsigned int disProofLimit, 
       CheckHashRecord *parent, CheckHashRecord *& record)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("attack", record, proofLimit, disProofLimit);
#endif
  nodeCount++;
    
  if (! record) 
  {
    const bool leave = setUpAttackNode<P>(proofLimit, disProofLimit, parent, record);
#ifndef NDEBUG
    tracer.allocate();
#endif
    if (leave)
      return;
  }
  else
  {
    // テーブルに登録されていることを認識していた局面
    record->confirmParent(parent, distance, true);
    check_assert(! isFinal(record->proofDisProof));
    check_assert(! (getProof(record->proofDisProof) >= proofLimit));
    check_assert(! (getDisProof(record->proofDisProof) >= disProofLimit));
  }
  check_assert(record);
  check_assert(! record->needMoveGeneration());
  check_assert(! record->isVisited);
  record->isVisited = true;
  /**
   * ループを防ぐためにテーブルに登録
   * 連続王手の千日手は禁手なので，一旦は詰まないことにしておく
   * ただし，これは実はGHIの問題がある(長井論文を参照のこと)
   */
  record->proofDisProof = NoCheckMate;
  for (;;)
  {
    unsigned int childBestProofNumber, childSecondBestProofNumber;
    unsigned int currentDisProofNumber, childBestDisProofNumber;
    CheckMoveList::iterator& bestMove = record->bestMove;	// short alias
    unsigned int proofAverage
      = selectBestAttackMove(record, childBestProofNumber,
			     childSecondBestProofNumber,
			     currentDisProofNumber, childBestDisProofNumber,
			     bestMove);
    if ((bestMove != record->moves.end())
	&& bestMove->record
	&& getProof(bestMove->record->proofDisProof)==0)
    {
      record->propagateCheckMate();
      CheckMateRecorder::setLeaveReason("checkmate found");
      return; // 詰み
    }

    if (bestMove == record->moves.end())
    {
      if (record->hasPawnCheckMate
	  && (! record->noPromoteMoves.empty()))
      {
	record->moves.splice(record->moves.begin(), record->noPromoteMoves);
	continue;
      }
#ifdef CHECK_DELAY_UPWARDS
      if (! record->upwardMoves.empty())
      {
	for (CheckMoveList::iterator p=record->upwardMoves.begin();
	     p!=record->upwardMoves.end(); ++p)
	  if (record->distance > p->record->distance)
	    record->distance = p->record->distance;
	record->moves.splice(record->moves.begin(), record->upwardMoves);
	record->useMaxInsteadOfSum = true;
	continue;
      }
#endif
      else
      {
	if (record->hasPawnCheckMate)
	  record->proofDisProof = PawnCheckMate;
	else
	  record->propagateNoCheckMate(NoCheckMate);
	return;
      }
    }
      
    if (childBestProofNumber>=proofLimit 
	|| currentDisProofNumber>=disProofLimit
	|| currentDisProofNumber==0
#ifndef CHECKMATE_NO_INTERNAL_COUNT_CHECK
	|| (nodeCount > searchNodeLimit)
	|| ((nodeCount + childBestProofNumber) > searchNodeLimit)
#endif
      )
    {
      check_assert((currentDisProofNumber<=DISPROOF_LIMIT)
	     || (CheckMateRecorder::dumpRecord
		 (*state, record, proofLimit, disProofLimit,
		  childBestProofNumber, currentDisProofNumber),0));
      CheckMateRecorder::setLeaveReason("limit over");
      record->propagateProofDisProof
	(childBestProofNumber, 
	 std::min(currentDisProofNumber,DISPROOF_LIMIT));
      return;
    }

    check_assert((record->hasBestMove()
	    && ((! bestMove->record)
		|| (! isFinal(bestMove->record->proofDisProof)))));
    CheckMateRecorder::setNextMove(&*bestMove);
#ifdef CHECK_EXTRA_LIMIT
    const unsigned int nextProofLimit
      = addWithSaturation(proofLimit, childSecondBestProofNumber, proofAverage)
      - bestMove->costProof;
#else
   const unsigned int nextProofLimit
     = ((proofLimit <= childSecondBestProofNumber)
        ? proofLimit
        : childSecondBestProofNumber +1)
     - bestMove->costProof;
#endif
    const unsigned int nextDisProofLimit
      = disProofLimit-currentDisProofNumber+childBestDisProofNumber;
    ChildDefenseHelper<P,CheckmateSearcher>
      helper(*this, nextProofLimit, nextDisProofLimit, 
	     record, bestMove->record);
    ApplyMove<P>::doUndoMove(*state,bestMove->move,helper);
    check_assert(bestMove->record->isConfluence
	   || (bestMove->record->parent == record)
	   || record->finalByDominance);

    if ((getProof(bestMove->record->proofDisProof) == 0)
	&& (! isPawnDropFoul(bestMove->record->proofDisProof, 
			     bestMove->move)))
    {
      record->propagateCheckMate();
      CheckMateRecorder::setLeaveReason("checkmate found after move");
      return; // 詰み
    }
    if (getProof(bestMove->record->proofDisProof) == 0)
    {
      // 打歩詰め
      record->hasPawnCheckMate = true;
      record->solvedMoves.splice(record->solvedMoves.begin(), 
				 record->moves, bestMove);
      continue;
    }
    if (getDisProof(bestMove->record->proofDisProof) == 0) // 不詰
    {
      if (bestMove->record->proofDisProof == PawnCheckMate)
	record->hasPawnCheckMate = true;
      record->solvedMoves.splice(record->solvedMoves.begin(), 
				 record->moves, bestMove);
      continue;
    }
#ifdef CHECK_DELAY_UPWARDS
    if ((bestMove->record->distance <= distance)
	&& (! (record->upwardMoves.empty() 
	       && record->useMaxInsteadOfSum)))
    {
      record->upwardMoves.splice(record->upwardMoves.begin(), 
				 record->moves, bestMove);
    }
#endif
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
unsigned int osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
selectBestDefenseMove(CheckHashRecord *record,
		      unsigned int& childBestDisProofNumber,
		      unsigned int& childSecondBestDisProofNumber,
		      unsigned int& currentProofNumber,
		      unsigned int& childBestProofNumber,
		      CheckMoveList::iterator& bestChild)
{
  {
    // TODO: ループの中にいれる
    CheckMoveList::iterator p=record->moves.begin();
    while (p != record->moves.end())
    {
      CheckMoveList::iterator nextP = p;
      ++nextP;
      if (p->record)
      {
	if (getProof(p->record->proofDisProof) == 0)
	{
	  if (p->record->proofDisProof == CheckMate)
	    record->hasCheckMate = true;
	  record->solvedMoves.splice(record->solvedMoves.begin(), 
				     record->moves, p);
	}
	else if ((p->record->isConfluence)
		 && (nextP != record->moves.end())
		 && nextP->record && (! nextP->record->isConfluence))
	{
	  record->moves.splice(record->moves.end(), record->moves, p);
	}
      }
      p = nextP;
    }
  }

  childBestDisProofNumber=BigProofNumber;
  childSecondBestDisProofNumber=BigProofNumber;
  currentProofNumber=0;
  childBestProofNumber=BigProofNumber;
  bestChild = record->moves.end();
  unsigned int sumDisProofs = 0;
  for (CheckMoveList::iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    unsigned int childProof, childDisProof;
    if (p->record)
    {
#ifndef CHECK_DELAY_UPWARDS
      if (p->record->isVisited)
	record->markLoop(p->record);
#endif
      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      childProof=getProof(childProofDisProof);
      childDisProof=getDisProof(childProofDisProof);
    }
    else
    {
      HEstimator::defenseH(attacker, *state, p->move, 
			   childProof, childDisProof);
    }
      
    if (childDisProof==0)
    {
      // 合流があるとここで不詰が分かる場合がある
      bestChild=p;
      return 0;
    }
    if (childProof != 0)
    {
      p->addCost(childProof, childDisProof);
      sumDisProofs += childDisProof;
    }

    if ((childDisProof < childBestDisProofNumber)
	|| ((childDisProof == childBestDisProofNumber)
	    && (childProof < childBestProofNumber)))
    {
      bestChild=p;

      childSecondBestDisProofNumber=childBestDisProofNumber;
      childBestDisProofNumber=childDisProof;
      childBestProofNumber=childProof;
      currentProofNumber = record->add(currentProofNumber, childProof);
    }
    else if (childDisProof < childSecondBestDisProofNumber)
    {
      childSecondBestDisProofNumber=childDisProof;
      currentProofNumber = record->add(currentProofNumber, childProof);
    }
    else if (! (p->record && (record != p->record->parent)))
      currentProofNumber = record->add(currentProofNumber, childProof);
  }

  for (CheckMoveList::iterator p=record->upwardMoves.begin(); 
       p!=record->upwardMoves.end(); ++p)
  {
    if (p->record)
    {
      const ProofDisProof& childProofDisProof = p->record->proofDisProof;
      const unsigned int childDisProof=getDisProof(childProofDisProof);
      if (childDisProof==0)
      {
	bestChild = p;
	return 0;
      }
    }
  }

  const unsigned int disProofAverage
    = std::max((size_t)1u, sumDisProofs / (record->moves.size() +1)); // guard against div by 0 
  return disProofAverage;
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
setUpDefenseNode(unsigned int proofLimit, unsigned int disProofLimit, 
		 CheckHashRecord *parent, CheckHashRecord *& record)
{
  HashKey const& hashKey=state->getHash();
  record = table.allocate(hashKey);
  if (record->needMoveGeneration()) // 初めて訪れる局面
  {
    record->parent = parent;
    record->distance = distance;
    const Position opKingPosition=(*state).template getKingPosition<P>();
    /** 王手をかけたら自玉が取られる状態になった場合 */
    if (state->hasEffectBy(alt(P),opKingPosition)){
      record->propagateNoCheckMate();
      return true; // 不詰み
    }
    if (isFinal(record->proofDisProof))
    {
      CheckMateRecorder::setLeaveReason("final by dominance");
      return true;
    }
    const size_t moveSize = 
      CheckMoveGenerator<P>::generateEscape(*state, record->moves, 
					    record->interposeMoves,
					    (record->parent 
					     ? record->parent->bestMove->move
					     : MOVE_INVALID));
#ifdef ENABLE_DEFENSE_COST
    // CheckMoveGenerator に移動? simulation では無駄だが．．
    int minCost = BigProofNumber;
    for (CheckMoveList::iterator p=record->moves.begin();
	 p!=record->moves.end(); ++p)
    {
      int proof, disProof;
      CostEstimator::defenseCost(P, *state, p->move, proof, disProof);
      p->costProof = proof;
      p->costDisProof = disProof;
      minCost = std::min(disProof, minCost);
    }
    for (CheckMoveList::iterator p=record->moves.begin();
	 p!=record->moves.end(); ++p)
      p->costDisProof -= minCost;
#endif
    if (moveSize == 0) { // 逃げる手がない
      record->propagateCheckMate(NoEscape);
      return true; // 一手ばったり
    }
    if ((getProof(record->proofDisProof) >= proofLimit)
	|| (getDisProof(record->proofDisProof) >= disProofLimit))
    {
      CheckMateRecorder::setLeaveReason("limit over by dominance");
      return true;
    }
  }
  else
  {
    // 合流した局面
    record->confirmParent(parent, distance, false);
    if (record->isVisited)
    {
      CheckMateRecorder::setLeaveReason("loop detection in confluence");
      return true;
    }
    const ProofDisProof& proofDisProof = record->proofDisProof;
    if (isFinal(proofDisProof))
    {
      CheckMateRecorder::setLeaveReason("final in confluence");
      return true;
    }
    if ((getProof(proofDisProof) >= proofLimit)
	|| (getDisProof(proofDisProof) >= disProofLimit))
    {
      CheckMateRecorder::setLeaveReason("limit over in confluence");
      return true;
    }
  }
  return false;
}
  
template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
void osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
defense(unsigned int proofLimit, unsigned int disProofLimit, 
	CheckHashRecord *parent, CheckHashRecord *& record)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("defense", record, proofLimit, disProofLimit);
#endif
  nodeCount++;

  if (! record)
  {
    const bool leave = setUpDefenseNode<P>(proofLimit, disProofLimit, parent, record);
#ifndef NDEBUG
    tracer.allocate();
#endif
    if (leave)
      return;
  }
  else
  {
    // テーブルに登録されていることを認識していた局面
    record->confirmParent(parent, distance, false);
    check_assert(! isFinal(record->proofDisProof));
    check_assert(! (getProof(record->proofDisProof)>proofLimit));
    check_assert(! (getDisProof(record->proofDisProof)>disProofLimit));
  }
  check_assert(record);
  check_assert(! record->needMoveGeneration());
  check_assert(! record->isVisited);
  record->isVisited = true;
  /**
   * 連続王手の千日手は禁手なので，一旦は詰まないことにしておく
   * ただし，これは実はGHIの問題がある(長井論文を参照のこと)
   */
  record->proofDisProof = NoCheckMate;
  /**
   * childの値の updateは滅多に起きないと考えられるので
   * 以下は priority queueにした方が良い
   */
  for (;;){
    unsigned int childBestDisProofNumber, childSecondBestDisProofNumber;
    unsigned int currentProofNumber, childBestProofNumber;
    CheckMoveList::iterator& bestMove = record->bestMove; // short alias
#ifdef CHECK_EXTRA_LIMIT
    unsigned int disProofAverage =
#endif
      selectBestDefenseMove(record,
			    childBestDisProofNumber,
			    childSecondBestDisProofNumber,
			    currentProofNumber, childBestProofNumber,
			    bestMove);
    if ((bestMove != record->moves.end())
	&& bestMove->record 
	&& getDisProof(bestMove->record->proofDisProof)==0)
    {
      record->propagateNoCheckMate();
      CheckMateRecorder::setLeaveReason("no checkmate found");
      return; // 詰みなし
    }
    if (bestMove == record->moves.end())
    {
      if (! record->interposeMoves.empty())
      {
	// TODO: ここでシミュレーションする
	record->moves.splice(record->moves.begin(), record->interposeMoves);
	continue;
      }
#ifdef CHECK_DELAY_UPWARDS
      if (! record->upwardMoves.empty())
      {
	// TODO: upward link を眺めると速く不詰が分かることがある
	for (CheckMoveList::const_iterator p=record->upwardMoves.begin(); 
	     p!=record->upwardMoves.end(); ++p)
	{
	  if (record->distance > p->record->distance)
	    record->distance = p->record->distance;
	}
	record->moves.splice(record->moves.begin(), record->upwardMoves);
	record->useMaxInsteadOfSum = true;
	continue;
      }
#endif
      CheckMateRecorder::setLeaveReason("no unsolved moves");
      bestMove = record->solvedMoves.begin();
      if (record->hasCheckMate)
	record->propagateCheckMate();
      else
	record->propagateCheckMate(NoEscape);
      return;
    }
    check_assert(record->hasBestMove());
    if (childBestDisProofNumber>=disProofLimit 
	|| currentProofNumber>=proofLimit
#ifndef CHECKMATE_NO_INTERNAL_COUNT_CHECK
	|| (nodeCount > searchNodeLimit)
	|| (nodeCount + currentProofNumber > searchNodeLimit)
#endif
      )
    {
      // check_assert(currentProofNumber);
      check_assert(currentProofNumber<=PROOF_LIMIT);
      record->propagateProofDisProof(std::min(currentProofNumber,PROOF_LIMIT),
				     childBestDisProofNumber);
      CheckMateRecorder::setLeaveReason("limit over");
      return;
    }
    check_assert((bestMove->record == 0)
	   || (! isFinal(bestMove->record->proofDisProof)));
    CheckMateRecorder::setNextMove(&*bestMove);
    const unsigned int nextProofLimit
      = proofLimit-currentProofNumber+childBestProofNumber;
#ifdef CHECK_EXTRA_LIMIT
    const unsigned int nextDisProofLimit
      = addWithSaturation(disProofLimit, 
			  childSecondBestDisProofNumber, disProofAverage)
      - bestMove->costDisProof;
#else
    const unsigned int nextDisProofLimit
      = ((disProofLimit <= childSecondBestDisProofNumber)
	 ? disProofLimit 
	 : childSecondBestDisProofNumber +1)
      - bestMove->costDisProof;
#endif
    ChildAttackHelper<P,CheckmateSearcher> 
      helper(*this, nextProofLimit, nextDisProofLimit, 
	     record, bestMove->record);
    ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(*state,bestMove->move,helper);
    check_assert(bestMove->record->isConfluence
	   || (bestMove->record->parent == record)
	   || record->finalByDominance);
    if (getDisProof(bestMove->record->proofDisProof)==0)
    {
      record->propagateNoCheckMate(bestMove->record->proofDisProof);
      CheckMateRecorder::setLeaveReason("no checkmate after move");
      return; // 不詰
    }
#ifdef CHECK_DELAY_UPWARDS
    if ((bestMove->record->distance <= distance)
	&& (! (record->upwardMoves.empty() 
	       && record->useMaxInsteadOfSum)))
    {
      record->upwardMoves.splice(record->upwardMoves.begin(), 
				 record->moves, bestMove);
      continue;
    }
#endif
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
osl::checkmate::ProofDisProof osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
hasCheckmateMove(State& s, size_t searchNodeLimit, Move& bestMove)
{
  assert(P == attacker);
  check_assert(distance == 0);
  state = &s;
  check_assert(state->getTurn()==P);
  clearNodeCount();

  CheckHashRecord *record = table.find(state->getHash());
  if (record && isFinal(record->proofDisProof))
  {
    if (record->bestMove != record->moves.end())
      bestMove = record->bestMove->move;
    check_assert((getProof(record->proofDisProof) != 0) || 
	   (record->hasBestMove() && isValid(bestMove)));
    return record->proofDisProof;
  }
  if (totalNodeCount>totalNodeLimit)
    return CheckUnknown;

  searchNodeLimit=std::min(searchNodeLimit,totalNodeLimit-totalNodeCount);
  this->searchNodeLimit = searchNodeLimit;
  unsigned int proofNumber=1;
  unsigned int disProofNumber=1;
  if (record)
  {
    proofNumber = getProof(record->proofDisProof);
    disProofNumber = getDisProof(record->proofDisProof);
    if (record->moves.empty())
      record = 0;
  }
  size_t continuousNoExpandLoop = 0;
  CheckMateRecorder::rootLog("hasCheckmateMove start", table.size(),
			     continuousNoExpandLoop);
  for (;;){
    const size_t nodeSizeAtRoot = table.size();
    CheckMateRecorder::setNextMove(0);
    attack<P>(proofNumber+1, disProofNumber+1, 
	      (record ? record->parent : 0), record);
    record->isVisited = false;
    proofNumber=getProof(record->proofDisProof);
    disProofNumber=getDisProof(record->proofDisProof);
    check_assert(!(proofNumber==0 && disProofNumber==0));
    if (proofNumber == 0 || disProofNumber==0 
	|| (nodeCount > searchNodeLimit)
	|| (((nodeCount + proofNumber) > searchNodeLimit)
	    && ((nodeCount + disProofNumber > searchNodeLimit)))
	|| (proofNumber > ROOT_PROOF_TOL)
	|| (disProofNumber > ROOT_DISPROOF_TOL)
	|| (continuousNoExpandLoop > ROOT_NOEXPAND_TOL)
      )
    {
      check_assert(record);
      if (record->hasBestMove())
      {
	bestMove = record->bestMove->move;
	check_assert(bestMove || (disProofNumber == 0));
	check_assert(isValid(bestMove) || (disProofNumber == 0));
      }
      check_assert((proofNumber != 0) || 
	     (record->hasBestMove() && isValid(bestMove)));
      clearNodeCount();
#ifdef CHECKMATE_DEBUG
      table.confirmNoVisitedRecords();
#endif
      return record->proofDisProof;
    }
    if (nodeSizeAtRoot == table.size())
    {
      if (++continuousNoExpandLoop > toleranceForExpandFailure)
      {
	CheckMateRecorder::rootLog("leave by no expansion", table.size(),
				   continuousNoExpandLoop);
	clearNodeCount();
	return record->proofDisProof;
      }
    }
    else
    {
      continuousNoExpandLoop = 0;
    }
    CheckMateRecorder::rootLog("hasCheckmateMove", table.size(),
			       continuousNoExpandLoop);
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
osl::checkmate::ProofDisProof osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
hasEscapeMove(State& s, size_t searchNodeLimit, Move lastMove)
{
  assert(P == attacker);
  check_assert(distance == 0);
  state = &s;
  check_assert(state->getTurn()==alt(P));
  /** 探索のノード数を0にセット */
  clearNodeCount();

  CheckHashRecord *record = table.find(state->getHash());
  if (record && isFinal(record->proofDisProof))
    return record->proofDisProof;

  /** もしもtotalNodeCountがtotalNodeLimitを超えたらUnknownを返す */
  if (totalNodeCount>totalNodeLimit)
    return CheckUnknown;
  searchNodeLimit=std::min(searchNodeLimit,totalNodeLimit-totalNodeCount);
  this->searchNodeLimit = searchNodeLimit;

  /** 王手がかかっていない状態で呼ばれてないか */
  check_assert(state->hasEffectBy(P,(*state).template getKingPosition<PlayerTraits<P>::opponent>()));
  unsigned int proofNumber=1;
  unsigned int disProofNumber=1;
  if (record)
  {
    proofNumber = getProof(record->proofDisProof);
    disProofNumber = getDisProof(record->proofDisProof);
  }
  size_t continuousNoExpandLoop = 0;
  CheckMateRecorder::rootLog("hasEscapeMove start", table.size(),
			     continuousNoExpandLoop);
  for (;;){
    const size_t nodeSizeAtRoot = table.size();
    CheckMateRecorder::setNextMove(0);
    defense<P>(proofNumber+1, disProofNumber+1, 
	       (record ? record->parent : 0), record);
    record->isVisited = false;
    /** 両方とも0になることはない */
    proofNumber=getProof(record->proofDisProof);
    disProofNumber=getDisProof(record->proofDisProof);
    check_assert(!(proofNumber==0 && disProofNumber==0));
    if (isFinal(record->proofDisProof) 
	|| (nodeCount > searchNodeLimit)
	|| (((nodeCount + proofNumber) > searchNodeLimit)
	    && ((nodeCount + disProofNumber > searchNodeLimit)))
	|| (proofNumber > ROOT_PROOF_TOL)
	|| (disProofNumber > ROOT_DISPROOF_TOL)
	|| (continuousNoExpandLoop > ROOT_NOEXPAND_TOL)
      )
    {
      clearNodeCount();
#ifdef CHECKMATE_DEBUG
      table.confirmNoVisitedRecords();
#endif
      return record->proofDisProof;
    }
    if (nodeSizeAtRoot == table.size())
    {
      if (++continuousNoExpandLoop > toleranceForExpandFailure)
      {
	CheckMateRecorder::rootLog("leave by no expansion", table.size(),
				   continuousNoExpandLoop);
	return record->proofDisProof;
      }
    }
    else
    {	
      continuousNoExpandLoop = 0;
    }
    CheckMateRecorder::rootLog("hasEscapeMove", table.size(),
			       continuousNoExpandLoop);
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
size_t osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
generateAttackMoves(Position opKingPosition, 
		    CheckMoveList& out,
		    CheckMoveList& noPromotionOut) const
{
  check_assert(out.empty());
  typedef typename State::effect_state_t effect_state_t;
  MoveVector moves;
  move_action::Store store(moves);
  move_generator::AddEffect<effect_state_t, move_action::Store>::
    generateMoves(P,*state,opKingPosition,store);

  size_t numMoves = 0;
  // out.reserve(moves.size());
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Ptype ptype = getPtype(moves[i]);
    const Position to = getTo(moves[i]);
    // 王で王を取りに行く手は読まない
    if ((ptype == KING)
	&& state->hasEffectBy(alt(P), to))
      continue;
#ifdef PAWN_CHECKMATE_SENSITIVE
    const Position from = getFrom(moves[i]);
    if (!isOffBoard(from)
	&& ((ptype == PAWN) || (ptype == ROOK) || (ptype == BISHOP))
	&& (canPromotePosition<P>(from)
	    || canPromotePosition<P>(to)))
    {
      noPromotionOut.push_back(CheckMove(moves[i]));
#ifdef ENABLE_ATTACK_COST
      CheckMove& added = noPromotionOut.back();
      int proof, disProof;
      CostEstimator::attackCost(P, *state, added.move, proof, disProof);
      added.costProof = proof;
      added.costDisProof = disProof;
#endif
      continue;
    }
#endif
    if (std::find(moves.begin(), moves.begin()+i, moves[i]) 
	== moves.begin()+i)
    {
      ++numMoves;
      out.push_back(CheckMove(moves[i]));
#ifdef ENABLE_ATTACK_COST
      CheckMove& added = out.back();
      int proof, disProof;
      CostEstimator::attackCost(P, *state, added.move, proof, disProof);
      added.costProof = proof;
      added.costDisProof = disProof;
#endif
    }
  }
  return numMoves;
}

#endif /* _CHECKMATE_SEARHCER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
