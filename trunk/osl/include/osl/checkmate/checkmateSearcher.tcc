#ifndef _CHECKMATE_SEARHCER_TCC
#define _CHECKMATE_SEARHCER_TCC

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkMateRecorder.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/checkmate/libertyEstimator.h"
#include "osl/checkmate/pieceCost.h"
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/sameBoardList.h"
#include "osl/checkmate/interposeSimulation.h"
#include "osl/checkmate/interposeSimulation.tcc"
#include "osl/checkmate/defenseSimulation.h"
#include "osl/checkmate/defenseSimulation.tcc"
#include "osl/checkmate/pawnCheckmateMoves.h"
#include "osl/applyMoveWithPath.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif
#include <algorithm>


/** 証明のシミュレーションを有効に */
#define PROOF_SIMULATION
/** 反証のシミュレーションを有効に */
#define DISPROOF_SIMULATION
/** twin ノードを利用した反証のシミュレーションを有効に */
#define DISPROOF_TWIN_SIMULATION

/** root で未展開のままだったら打切る閾値 */
#define ROOT_NOEXPAND_TOL 100u
/** root で打切る証明数の閾値 */
#define ROOT_PROOF_TOL 65536ul*1024
/** root で打切る反証数の閾値 */
#define ROOT_DISPROOF_TOL 65536ul*1024

namespace osl
{
  namespace checkmate
  {
    template<Player P, class CheckMateSearcher>
    struct ChildDefenseHelper
    {
      typedef CheckMateSearcher searcher_t;
      searcher_t& searcher;
      int proofNumber, disProofNumber;
      CheckHashRecord *parent;
      CheckHashRecord *record;
      ChildDefenseHelper(searcher_t& s,int pn, int dn,
			 CheckHashRecord *p, CheckHashRecord *r)
	: searcher(s),proofNumber(pn),disProofNumber(dn),
	  parent(p), record(r)
      {
	check_assert(record && (! isFinal(record->proofDisProof)));
      }
      void operator()(Position p)
      {
	searcher.template defense<P>
	  (proofNumber, disProofNumber, parent, record);
	record->isVisited = false;
      }
    };

    template <Player P, class CheckMateSearcher> 
    struct ChildAttackHelper
    {
      typedef CheckMateSearcher searcher_t;
      searcher_t& searcher;
      int proofNumber, disProofNumber;
      CheckHashRecord *parent;
      CheckHashRecord *record;
      ChildAttackHelper(searcher_t& s,int pn, int dn,
			CheckHashRecord *p, CheckHashRecord *r)
	: searcher(s),proofNumber(pn),disProofNumber(dn),
	  parent(p), record(r)
      {
	check_assert(record && (! isFinal(record->proofDisProof)));
      }
      void operator()(Position p)
      {
	searcher.template attack<P>(proofNumber,disProofNumber,parent,record);
	record->isVisited = false;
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
  : state(0), table(t), 
    nodeCount(0), totalNodeCount(0), totalNodeLimit(limit),
    searchNodeLimit(0), verboseDestructor(verbose),
    attacker(a)
{
  check_assert(t.getAttacker() == attacker);
}

template<typename State,class Table,class HEstimator,class CostEstimator>
osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
~CheckmateSearcher()
{
  clearNodeCount();
  if (verboseDestructor && totalNodeCount)
    CheckMateRecorder::stat("~CheckmateSearcher", attacker, table.size(), 
			    totalNodeCount, totalNodeLimit);
}

template<typename State,class Table,class HEstimator,class CostEstimator>
inline
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
exceedNodeCount(unsigned int futureCost) const
{
  return (nodeCount + futureCost > searchNodeLimit) 
    || (nodeCount > searchNodeLimit);
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
setUpAttackNode(CheckHashRecord *record)
{
  check_assert(record->needMoveGeneration()); // 初めて訪れる局面    
#ifndef NDEBUG
  const Position opKingPosition
    =(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  check_assert(! state->hasEffectBy(P,opKingPosition)); // 逃げる手になっていなかった
#endif  
  CheckMoveGenerator<P>::generateAttack(*state, record->moves);
  for (CheckMoveList::iterator p=record->moves.begin(); p!=record->moves.end(); ++p)
  {
    CostEstimator::setAttackCost(P, *state, *p);
    {
      unsigned int proof, disProof;
      HEstimator::attackH(attacker, *state, p->move, 
			  proof, disProof);
      p->hProof = proof;
      p->hDisProof = disProof;
      check_assert(p->hProof && p->hDisProof);
    }
  }
  if (record->moves.empty())		// 王手をかける手がない
  {
    (*record).template propagateNoCheckMate<P>(NoCheckMate);
    return true; // 不詰み
  }
  return false;
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
void osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
attack(unsigned int proofLimit, unsigned int disProofLimit, 
       CheckHashRecord *parent, CheckHashRecord *record)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("attack ", record, state->getHash(), path,
				   proofLimit, disProofLimit);
#endif
  nodeCount++;

  check_assert(proofLimit < PROOF_LIMIT);
  check_assert(disProofLimit < DISPROOF_LIMIT);
  check_assert(record && parent && record->parent);
  check_assert(! record->isVisited);
  check_assert(! record->findLoop(path));
  check_assert(! isFinal(record->proofDisProof));
  check_assert((getProof(record->proofDisProof) < proofLimit));
  check_assert((getDisProof(record->proofDisProof) < disProofLimit));
  record->confirmParent(parent, true);
  if (record->sameBoards)
  {
    const CheckHashRecord *loop = 
      (*record->sameBoards).template
      findIneffectiveDropLoop<P>(state->getHash().blackStand());
    if (loop)
    {
      record->setLoopDetection(path, loop);
      CheckMateRecorder::setLeaveReason("loop confirmation (drop)");
      return;
    }
  }
  if (record->needMoveGeneration()) // 初めて訪れる局面
  {
    if (setUpAttackNode<P>(record))
      return;
  }
#ifdef PROOF_SIMULATION
  if (record->proofSimulation)
  {
#ifdef CHECKMATE_DEBUG
    static stat::Ratio ratio("proofByPropagatedSimulation (attack)");
#endif
    ProofOracleAttack<P> oracle(record->proofSimulation);
    assert(oracle.isValid());
    typedef OracleProver<State,Table> prover_t;
    prover_t prover(table);
    Move checkMove;
    prover.template proofWin<P>(*state, path, oracle, checkMove);
#ifdef CHECKMATE_DEBUG
    ratio.add(isFinal(record->proofDisProof)|| record->findLoop(path));
#endif      
    if (isFinal(record->proofDisProof) || record->findLoop(path))
      return;
    record->proofSimulation = 0;
  }
#endif
#ifdef DISPROOF_SIMULATION
  if (record->disproofSimulation)
  {
#ifdef CHECKMATE_DEBUG
    static stat::Ratio ratio("disproofByPropagatedSimulation (attack)");
#endif
    DisproofOracleAttack<P> oracle(record->disproofSimulation);
    assert(oracle.isValid());
    typedef OracleDisprover<State,Table> disprover_t;
    disprover_t disprover(table);
    disprover.proofNoCheckmate(*state, path, oracle);
#ifdef CHECKMATE_DEBUG
    ratio.add(isFinal(record->proofDisProof) || record->findLoop(path));
#endif      
    if (isFinal(record->proofDisProof) || record->findLoop(path))
      return;
    record->disproofSimulation = 0;
  }
#  ifdef DISPROOF_TWIN_SIMULATION
  if (! record->twins.empty())
  {
#    ifdef CHECKMATE_DEBUG
    static stat::Ratio ratio("disproof by twins (attack)");
#    endif
    // TODO: 一度したsimulation は記憶しておく?
    for (TwinList::const_iterator p=record->twins.begin(); 
	 p!=record->twins.end(); ++p)
    {
#    ifdef CHECKMATE_DEBUG
      ratio.add(isFinal(record->proofDisProof)|| record->findLoop(path));
#    endif      
      DisproofOracleAttack<P> oracle(record, p->path);
      assert(oracle.isValid());
      typedef OracleDisprover<State,Table> disprover_t;
      disprover_t disprover(table);
      disprover.proofNoCheckmate(*state, path, oracle);
#    ifdef CHECKMATE_DEBUG
      ratio.add(isFinal(record->proofDisProof) || record->findLoop(path));
#    endif      
      if (isFinal(record->proofDisProof) || record->findLoop(path))
	return;
    }
  }
#  endif
#endif

  check_assert(! record->needMoveGeneration());
  check_assert(! record->isVisited);
  record->isVisited = true;
  record->proofDisProof = makeProofDisProof(proofLimit, disProofLimit);
  for (;;)
  {
    check_assert(! record->findLoop(path));
    unsigned int childBestProofNumber, childSecondBestProofNumber;
    unsigned int currentDisProofNumber, childBestDisProofNumber;
    CheckMove *bestMove;
    ProofDisProof bestResultInSolved;
#ifdef CHECK_EXTRA_LIMIT
    const unsigned int proofAverage =
#endif
      record->selectBestAttackMove(path, childBestProofNumber,
				   childSecondBestProofNumber,
				   currentDisProofNumber, childBestDisProofNumber,
				   bestResultInSolved, bestMove);
    if (! bestMove)
    {
      if (bestResultInSolved != LoopDetection)
      {
	record->twins.clear();
	(*record).template propagateNoCheckMate<P>(bestResultInSolved);
	return;
      }
      else
      {
	record->template setLoopDetectionInAttack<P>(path);
	return;
      }
    }
    check_assert(bestMove);
    record->bestMove = bestMove;

    if (! bestMove->record)
    {
      CheckTableUtil::allocateRecord(bestMove->move, bestMove->record, table,
				     state->getHash(), path, record);
      if (bestMove->record->isVisited
	  || bestMove->findLoop(path)
	  || isPawnDropFoul(bestMove->record->proofDisProof, 
			    bestMove->move)
	  || (getProof(bestMove->record->proofDisProof)
	      && ((bestMove->record->proofDisProof
		   != CheckHashRecord::initialProofDisProof())
		  || (bestMove->record->distance <= record->distance))))
	continue; // confluence or something found by using dominance, so perform selection again
    }

    check_assert(bestMove->record);
    check_assert(! bestMove->record->isVisited);
    check_assert(! bestMove->findLoop(path));
    if (getProof(bestMove->record->proofDisProof)==0)
    {
      check_assert(! isPawnDropFoul(bestMove->record->proofDisProof, 
				    bestMove->move));
      check_assert(bestMove == record->bestMove);
      (*record).template propagateCheckMate<P>(CheckMate);
      CheckMateRecorder::setLeaveReason("checkmate found");
      return; // 詰み
    }

    if (childBestProofNumber>=proofLimit 
	|| currentDisProofNumber>=disProofLimit
	|| currentDisProofNumber==0
	|| exceedNodeCount(childBestProofNumber))
    {
      CheckMateRecorder::setLeaveReason("limit over");
      check_assert(currentDisProofNumber <= DISPROOF_LIMIT);
      record->setProofDisProof(childBestProofNumber, currentDisProofNumber);
      return;
    }

    const ProofDisProof& pdp = bestMove->record->proofDisProof;
    check_assert(! isFinal(pdp));
    check_assert(record->useMaxInsteadOfSum
		 || (bestMove->record->distance > record->distance));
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
    CheckMateRecorder::setNextMove(&*bestMove);
    ApplyMoveWithPath<P>::doUndoMove(*state,path,bestMove->move,helper);
    check_assert(bestMove->record->isConfluence
		 || (bestMove->record->parent == record));
    if (isFinal(record->proofDisProof))
    {
      check_assert(record->finalByDominance);
      return;
    }
    if (getProof(pdp) == 0)
    {
      if (! isPawnDropFoul(pdp, bestMove->move))
      {
	if (record->bestMove == 0) // TODO: 誰が書きかえているか追及 2147棋譜 52手付近

	  record->bestMove = bestMove;
	check_assert(bestMove == record->bestMove);
	(*record).template propagateCheckMate<P>(CheckMate); // CheckMate instead of NoEscape
	CheckMateRecorder::setLeaveReason("checkmate found after move");
	return; // 詰み
      }
      // 打歩詰め
      record->addToSolvedInAttack(*bestMove, PawnCheckMate);
      record->filter.addTarget(MoveFlags::NoPromote);
    }
    else if (getDisProof(pdp) == 0) // 不詰
    {
      check_assert(pdp != LoopDetection);
      record->addToSolvedInAttack(*bestMove, pdp);
#ifdef DISPROOF_SIMULATION
      if (isOffBoard(getFrom(bestMove->move)))
      {
	const Ptype ptype = getPtype(bestMove->move);
	if ((ptype == ROOK) || (ptype == BISHOP))
	{
	  DefenseSimulation<P>::disproofDropSibling(*state, path, record,
						    table, *bestMove);
	}
      }
#endif
    }
#ifdef PAWN_CHECKMATE_SENSITIVE
    const TwinEntry *loopDetected = bestMove->findLoop(path);
    if (((pdp == PawnCheckMate) 
	 || (loopDetected && loopDetected->move.record
	     && (loopDetected->move.record->bestResultInSolved
		 == PawnCheckMate)))
	&& PawnCheckmateMoves::hasParingNoPromote(bestMove->move))
    {
      const Move tryNoPromote = noPromote(bestMove->move);
      for (CheckMoveList::iterator p=record->moves.begin(); 
	   p!=record->moves.end(); ++p)
      {
	if (p->move == tryNoPromote)
	{
	  if (! p->record)
	  {
	    p->flags.unset(MoveFlags::NoPromote); // 一つだけ候補に加える
	    CheckTableUtil::allocateRecord
	      (p->move, p->record, table, state->getHash(), path, record);
#ifdef DISPROOF_SIMULATION
	    DefenseSimulation<P>::disproofNoPromote(*state, path, record,
						    table, *p, *bestMove);
#endif	    
	  }
	  break;
	}
      }
    }
#endif
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
setUpDefenseNode(CheckHashRecord *record)
{
  check_assert(record->needMoveGeneration()); // 初めて訪れる局面
#ifdef CHECKMATE_DEBUG
  const Position opKingPosition=(*state).template getKingPosition<P>();
  // 王手をかけたら自玉が取られる状態
  check_assert(! state->hasEffectBy(alt(P),opKingPosition));
#endif
  CheckMoveGenerator<P>::generateEscape(*state, record->moves, 
					record->parent->bestMove->move);
  if (record->moves.empty()) { // 逃げる手がない
    (*record).template propagateCheckMate<P>(NoEscape);
    return true; // 一手ばったり
  }

  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    unsigned int proof, disProof;
    HEstimator::defenseH(attacker, *state, p->move, 
			 proof, disProof);
    p->hProof = proof;
    p->hDisProof = disProof;
    check_assert(p->hProof && p->hDisProof);
  }

  int minCost = 128;		// 正になるよう補正
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    CostEstimator::setDefenseCost(P, *state, *p);
    minCost = std::min((int)p->costDisProof, minCost);
  }
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
    p->costDisProof -= minCost;
  return false;
}
  
template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
void osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
defense(unsigned int proofLimit, unsigned int disProofLimit, 
	CheckHashRecord *parent, CheckHashRecord *record)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("defense", record, state->getHash(), path,
				   proofLimit, disProofLimit);
#endif
  nodeCount++;

  check_assert(proofLimit < PROOF_LIMIT);
  check_assert(disProofLimit < DISPROOF_LIMIT);
  check_assert(record && parent && record->parent);
  check_assert(! record->findLoop(path));
  check_assert(! record->isVisited);
  check_assert(! isFinal(record->proofDisProof));
  check_assert(! (getProof(record->proofDisProof)>proofLimit));
  check_assert(! (getDisProof(record->proofDisProof)>disProofLimit));

  record->confirmParent(parent, false);
  if (record->sameBoards)
  {
    const CheckHashRecord *loop = 
      (*record->sameBoards).template
      findIneffectiveDropLoop<P>(state->getHash().blackStand());
    if (loop)
    {
      record->setLoopDetection(path, loop);
      CheckMateRecorder::setLeaveReason("loop confirmation (drop)");
      return;
    }
  }
  if (record->needMoveGeneration())
  {
    if (setUpDefenseNode<P>(record))
      return;
  }
#ifdef PROOF_SIMULATION
  if (record->proofSimulation)
  {
#  ifdef CHECKMATE_DEBUG
    static stat::Ratio ratio("proofByPropagatedSimulation (defense)");
#  endif
    ProofOracleDefense<P> oracle(record->proofSimulation);
    assert(oracle.isValid());
    typedef OracleProver<State,Table> prover_t;
    prover_t prover(table);
    prover.template proofLose<P>
      (*state, path, oracle, record->parent->bestMove->move);
#  ifdef CHECKMATE_DEBUG
    ratio.add(isFinal(record->proofDisProof)|| record->findLoop(path));
#  endif      
    if (isFinal(record->proofDisProof) || record->findLoop(path))
      return;
    record->proofSimulation = 0;
  }
#endif
#ifdef DISPROOF_SIMULATION
  if (record->disproofSimulation)
  {
#  ifdef CHECKMATE_DEBUG
    static stat::Ratio ratio("disproofByPropagatedSimulation (defense)");
#  endif
    DisproofOracleDefense<P> oracle(record->disproofSimulation);
    assert(oracle.isValid());
    typedef OracleDisprover<State,Table> disprover_t;
    disprover_t prover(table);
    Move escapeMove;
    prover.proofEscape(*state, path, oracle, escapeMove, 
		       record->parent->bestMove->move);
#  ifdef CHECKMATE_DEBUG
    ratio.add(isFinal(record->proofDisProof)|| record->findLoop(path));
#  endif      
    if (isFinal(record->proofDisProof) || (record->findLoop(path)))
      return;
    record->disproofSimulation = 0;
  }
#  ifdef DISPROOF_TWIN_SIMULATION
  if (! record->twins.empty())
  {
#    ifdef CHECKMATE_DEBUG
    static stat::Ratio ratio("disproof by twins (defense)");
#    endif
    // TODO: 一度したsimulation は記憶しておく?
    for (TwinList::const_iterator p=record->twins.begin(); 
	 p!=record->twins.end(); ++p)
    {
      DisproofOracleDefense<P> oracle(record, p->path);
      assert(oracle.isValid());
      typedef OracleDisprover<State,Table> disprover_t;
      disprover_t prover(table);
      Move escapeMove;
      prover.proofEscape(*state, path, oracle, escapeMove, 
			 record->parent->bestMove->move);
#    ifdef CHECKMATE_DEBUG
      ratio.add(isFinal(record->proofDisProof)|| record->findLoop(path));
#    endif      
      if (isFinal(record->proofDisProof) || record->findLoop(path))
	return;
    }
  }
#  endif
#endif

  check_assert(! record->needMoveGeneration());
  record->isVisited = true;
  record->proofDisProof = makeProofDisProof(proofLimit, disProofLimit);
  for (;;)
  {
    check_assert(! record->findLoop(path));
    unsigned int childBestDisProofNumber, childSecondBestDisProofNumber;
    unsigned int currentProofNumber, childBestProofNumber;
    ProofDisProof bestResultInSolved;
    CheckMove *bestMove;
#ifdef CHECK_EXTRA_LIMIT
    unsigned int disProofAverage;
#endif
#ifdef CHECK_EXTRA_LIMIT
    disProofAverage =
#endif
      record->selectBestDefenseMove(path, childBestDisProofNumber,
				    childSecondBestDisProofNumber,
				    currentProofNumber, childBestProofNumber,
				    bestResultInSolved, bestMove);
    if (! bestMove)
    {
      if (! record->filter.isTarget(MoveFlags::Interpose))
      {
	record->filter.addTarget(MoveFlags::Interpose);
	for (CheckMoveList::iterator p=record->moves.begin(); 
	     p!=record->moves.end(); ++p)
	{
	  if (p->flags.isSet(MoveFlags::Interpose))
	  {
	    if (! p->record)
	    {
	      CheckTableUtil::allocateRecord
		(p->move, p->record, table, state->getHash(), path, record);
	    }
#ifdef PROOF_SIMULATION
	    if (InterposeSimulation<P>::proof(*state, path, record, table, *p))
	      p->flags = MoveFlags::Solved;
	    else
#endif
	      bestMove = &*p;
	  }
	}
      }
      if ((! bestMove) && (! record->filter.isTarget(MoveFlags::Upward)))
      {
	record->filter.addTarget(MoveFlags::Upward);
	record->useMaxInsteadOfSum = true;
	continue;
      }
      if (! bestMove)
      {
	CheckMateRecorder::setLeaveReason("no unsolved moves");
	check_assert(getProof(record->bestResultInSolved) == 0);
	(*record).template propagateCheckMate<P>(record->bestResultInSolved);
	return;
      }
      continue;
    }
    check_assert(bestMove);
    record->bestMove = &*bestMove;

    if (! bestMove->record)
    {
      CheckTableUtil::allocateRecord(bestMove->move, bestMove->record, table,
				     state->getHash(), path, record);
      if ((! bestMove->record->isVisited)
	  && (! bestMove->findLoop(path))
	  && getDisProof(bestMove->record->proofDisProof)
	  && ((bestMove->record->proofDisProof 
	       != CheckHashRecord::initialProofDisProof())
	      || (bestMove->record->distance <= record->distance)))
	continue; // confluence or something found by using dominance, so perform selection again
    }

    check_assert(bestMove->record);
    if (getDisProof(bestMove->record->proofDisProof)==0)
    {
      record->twins.clear();
      (*record).template propagateNoCheckMate<P>(bestMove->record->proofDisProof);
      CheckMateRecorder::setLeaveReason("no checkmate found");
      return;
    }
    if (bestMove->record->isVisited)
    {
      record->setLoopDetection(path, *bestMove, bestMove->record);
      CheckMateRecorder::setLeaveReason("loop to visited");
      return;
    }
    if (const TwinEntry *loop = bestMove->findLoop(path))
    {
      record->template setLoopDetectionTryMerge<P>
	(path, *bestMove, loop->loopTo);
      CheckMateRecorder::setLeaveReason("loop found");
      return;
    }

    if (childBestDisProofNumber>=disProofLimit 
	|| currentProofNumber>=proofLimit
	|| exceedNodeCount(currentProofNumber))
    {
      check_assert(currentProofNumber);
      check_assert(currentProofNumber<=PROOF_LIMIT);
      record->setProofDisProof(currentProofNumber, childBestDisProofNumber);
      CheckMateRecorder::setLeaveReason("limit over");
      return;
    }
    check_assert(bestMove->record && (! bestMove->record->isVisited)
		 && (! bestMove->findLoop(path)));
    check_assert(! isFinal(bestMove->record->proofDisProof));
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
    CheckMateRecorder::setNextMove(&*bestMove);
    ApplyMoveWithPath<PlayerTraits<P>::opponent>::doUndoMove
      (*state,path,bestMove->move,helper);
    check_assert(bestMove->record->isConfluence
		 || (bestMove->record->parent == record)
		 || record->finalByDominance);
    if (isFinal(record->proofDisProof))
    {
      check_assert(record->finalByDominance); // TODO: 4638:95 付近
      return;
    }
    if (getDisProof(bestMove->record->proofDisProof)==0)
    {
      record->twins.clear();
      (*record).template propagateNoCheckMate<P>(bestMove->record->proofDisProof);
      CheckMateRecorder::setLeaveReason("no checkmate after move");
      return; // 不詰
    }
#ifdef PROOF_SIMULATION
    if ((getProof(bestMove->record->proofDisProof)==0)
	&& isOffBoard(getFrom(bestMove->move)))
    {
      InterposeSimulation<P>::proofSibling(*state, path, record, table, *bestMove);
    }
#endif
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
inline
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
exceedRootTolerance(unsigned int proofNumber, unsigned int disProofNumber,
		    unsigned int continuousNoExpandLoop)
{
  return (proofNumber >= ROOT_PROOF_TOL)
    || (disProofNumber >= ROOT_DISPROOF_TOL)
    || (continuousNoExpandLoop >= ROOT_NOEXPAND_TOL);
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
osl::checkmate::ProofDisProof osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
hasCheckmateMove(State& s, const PathEncoding& rootPath, 
		 size_t searchNodeLimit, Move& bestMove)
{
  assert(P == attacker);
  check_assert(s.getTurn()==P);
  assert(nodeCount == 0);
  state = &s;
  path = rootPath;
  CheckMateRecorder::setState(state);

  CheckHashRecord *record = table.find(state->getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocateRecord(record, table, state->getHash(), path, root);
  }
  if (isFinal(record->proofDisProof))
  {
    if (record->hasBestMove())
      bestMove = record->bestMove->move;
    check_assert((getProof(record->proofDisProof) != 0) || 
		 (record->hasBestMove() && isValid(bestMove)));
    return record->proofDisProof;
  }
  assert(record->parent);
  if (record->findLoop(path))
    return LoopDetection;
  if (totalNodeCount>totalNodeLimit)
    return CheckUnknown;
  searchNodeLimit=std::min(searchNodeLimit,totalNodeLimit-totalNodeCount);
  this->searchNodeLimit = searchNodeLimit;
  unsigned int proofNumber = getProof(record->proofDisProof);
  unsigned int disProofNumber = getDisProof(record->proofDisProof);
  size_t continuousNoExpandLoop = 0;
  CheckMateRecorder::rootLog("hasCheckmateMove start", table.size(),
			     continuousNoExpandLoop);
  check_assert(! record->isVisited);
  for (;;)
  {
    assert(path == rootPath);
    const size_t nodeSizeAtRoot = table.size();
    CheckMateRecorder::setNextMove(0);
    attack<P>(ROOT_PROOF_TOL, ROOT_DISPROOF_TOL, record->parent, record);
    record->isVisited = false;
    if (record->findLoop(path))
    {
      clearNodeCount();
      return LoopDetection;
    }
    proofNumber=getProof(record->proofDisProof);
    disProofNumber=getDisProof(record->proofDisProof);
    check_assert(!(proofNumber==0 && disProofNumber==0));
    if (proofNumber == 0 || disProofNumber==0 
	|| exceedNodeCount(proofNumber)
	|| exceedRootTolerance(proofNumber, disProofNumber, continuousNoExpandLoop))
    {
      if (record->hasBestMove())
      {
	bestMove = record->bestMove->move;
	check_assert((disProofNumber == 0) || (bestMove && isValid(bestMove)));
      }
      check_assert((proofNumber != 0) || (record->hasBestMove() && isValid(bestMove)));
      clearNodeCount();
      return record->proofDisProof;
    }
    if (nodeSizeAtRoot == table.size())
      ++continuousNoExpandLoop;
    else
      continuousNoExpandLoop = 0;
    CheckMateRecorder::rootLog("hasCheckmateMove", table.size(), continuousNoExpandLoop);
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
osl::checkmate::ProofDisProof osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
hasEscapeMove(State& s, const PathEncoding& rootPath, 
	      size_t searchNodeLimit, Move lastMove)
{
  assert(P == attacker);
  assert(s.getTurn()==alt(P));
  assert(nodeCount == 0);
  state = &s;
  path = rootPath;
  CheckMateRecorder::setState(state);
  check_assert(state->hasEffectBy(P,(*state).template getKingPosition<PlayerTraits<P>::opponent>()));

  CheckHashRecord *record = table.find(state->getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    root->moves.clear();
    root->moves.push_back(CheckMove(lastMove));
    root->bestMove = &*root->moves.begin();
    CheckTableUtil::allocateRecord(record, table, state->getHash(), path, root);
  }
  if (isFinal(record->proofDisProof))
  {
    if (isPawnDropFoul(record->proofDisProof, lastMove))
      return PawnCheckMate;
    return record->proofDisProof;
  }
  if (record->findLoop(path))
    return LoopDetection;
  if (totalNodeCount>totalNodeLimit)
    return CheckUnknown;
  searchNodeLimit=std::min(searchNodeLimit,totalNodeLimit-totalNodeCount);
  this->searchNodeLimit = searchNodeLimit;

  unsigned int proofNumber = getProof(record->proofDisProof);
  unsigned int disProofNumber = getDisProof(record->proofDisProof);
  size_t continuousNoExpandLoop = 0;
  CheckMateRecorder::rootLog("hasEscapeMove start", table.size(),
			     continuousNoExpandLoop);
  check_assert(! record->isVisited);
  for (;;)
  {
    const size_t nodeSizeAtRoot = table.size();
    check_assert(path == rootPath);
    CheckMateRecorder::setNextMove(0);
    defense<P>(ROOT_PROOF_TOL, ROOT_DISPROOF_TOL, record->parent, record);
    record->isVisited = false;
    proofNumber=getProof(record->proofDisProof);
    disProofNumber=getDisProof(record->proofDisProof);
    check_assert(!(proofNumber==0 && disProofNumber==0));
    if (record->findLoop(path))
    {
      clearNodeCount();
      return LoopDetection;
    }
    if (isFinal(record->proofDisProof) 
	|| exceedNodeCount(proofNumber)
	|| exceedRootTolerance(proofNumber, disProofNumber, continuousNoExpandLoop))
    {
      clearNodeCount();
      if (isPawnDropFoul(record->proofDisProof, lastMove))
	return PawnCheckMate;
      return record->proofDisProof;
    }
    if (nodeSizeAtRoot == table.size())
      ++continuousNoExpandLoop;
    else
      continuousNoExpandLoop = 0;
    CheckMateRecorder::rootLog("hasEscapeMove", table.size(), continuousNoExpandLoop);
  }
}

#endif /* _CHECKMATE_SEARHCER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
