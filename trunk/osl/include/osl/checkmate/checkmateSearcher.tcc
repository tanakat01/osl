#ifndef _CHECKMATE_SEARHCER_TCC
#define _CHECKMATE_SEARHCER_TCC

#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkMoveList.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/checkmateRecorder.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/checkmate/libertyEstimator.h"
#include "osl/checkmate/pieceCost.h"
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/sameBoardList.h"
#include "osl/checkmate/blockingSimulation.h"
#include "osl/checkmate/blockingSimulation.tcc"
#include "osl/checkmate/defenseSimulation.h"
#include "osl/checkmate/defenseSimulation.tcc"
#include "osl/checkmate/pawnCheckmateMoves.h"
#include "osl/checkmate/proofPieces.h"
#include "osl/applyMoveWithPath.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif
#include <algorithm>
#include <iostream>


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
    template<Player P, class CheckmateSearcher>
    struct ChildDefenseHelper
    {
      typedef CheckmateSearcher searcher_t;
      searcher_t& searcher;
      int proofNumber, disproofNumber;
      CheckHashRecord *parent;
      CheckHashRecord *record;
      ChildDefenseHelper(searcher_t& s,int pn, int dn,
			 CheckHashRecord *p, CheckHashRecord *r)
	: searcher(s),proofNumber(pn),disproofNumber(dn),
	  parent(p), record(r)
      {
	check_assert(record && (! isFinal(record->proofDisproof)));
      }
      void operator()(Position p)
      {
	searcher.template defense<P>
	  (proofNumber, disproofNumber, parent, record);
	record->isVisited = false;
      }
    };

    template <Player P, class CheckmateSearcher> 
    struct ChildAttackHelper
    {
      typedef CheckmateSearcher searcher_t;
      searcher_t& searcher;
      int proofNumber, disproofNumber;
      CheckHashRecord *parent;
      CheckHashRecord *record;
      ChildAttackHelper(searcher_t& s,int pn, int dn,
			CheckHashRecord *p, CheckHashRecord *r)
	: searcher(s),proofNumber(pn),disproofNumber(dn),
	  parent(p), record(r)
      {
	check_assert(record && (! isFinal(record->proofDisproof)));
      }
      void operator()(Position p)
      {
	searcher.template attack<P>(proofNumber,disproofNumber,parent,record);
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
    CheckmateRecorder::stat("~CheckmateSearcher", attacker, table.size(), 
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
      unsigned int proof, disproof;
      HEstimator::attackH(attacker, *state, p->move, 
			  proof, disproof);
      p->h_proof = proof;
      p->h_disproof = disproof;
      check_assert(p->h_proof && p->h_disproof);
    }
  }
  if (record->moves.empty())		// 王手をかける手がない
  {
    (*record).template propagateNoCheckmate<P>(NoCheckmate);
    return true; // 不詰み
  }
  return false;
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
void osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
attack(unsigned int proofLimit, unsigned int disproofLimit, 
       CheckHashRecord *parent, CheckHashRecord *record)
{
#ifndef NDEBUG
  CheckmateRecorder::Tracer tracer("attack ", record, state->getHash(), path,
				   proofLimit, disproofLimit);
#endif
  nodeCount++;

  check_assert(proofLimit < PROOF_LIMIT);
  check_assert(disproofLimit < DISPROOF_LIMIT);
  check_assert(record && parent && record->parent);
  check_assert(! record->isVisited);
  check_assert(! record->findLoop(path, table.getTwinTable()));
  check_assert(! isFinal(record->proofDisproof));
  check_assert((getProof(record->proofDisproof) < proofLimit));
  check_assert((getDisproof(record->proofDisproof) < disproofLimit));
  record->confirmParent(parent, true);
  if (record->sameBoards)
  {
    const CheckHashRecord *loop = 
      (*record->sameBoards).template
      findIneffectiveDropLoop<P>(state->getHash().blackStand());
    if (loop)
    {
      record->setLoopDetection(path, loop);
      CheckmateRecorder::setLeaveReason("loop confirmation (drop)");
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
    ratio.add(isFinal(record->proofDisproof)
	      || record->findLoop(path, table.getTwinTable()));
#endif      
    if (isFinal(record->proofDisproof) || record->findLoop(path, table.getTwinTable()))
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
    ratio.add(isFinal(record->proofDisproof) || record->findLoop(path, table.getTwinTable()));
#endif      
    if (isFinal(record->proofDisproof) || record->findLoop(path, table.getTwinTable()))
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
      ratio.add(isFinal(record->proofDisproof)|| record->findLoop(path, table.getTwinTable()));
#    endif      
      DisproofOracleAttack<P> oracle(record, p->path);
      assert(oracle.isValid());
      typedef OracleDisprover<State,Table> disprover_t;
      disprover_t disprover(table);
      const bool disproved = disprover.proofNoCheckmate(*state, path, oracle);
#    ifdef CHECKMATE_DEBUG
      ratio.add(disproved);
#    endif      
      if (disproved)
	return;
    }
  }
#  endif
#endif

  check_assert(! record->needMoveGeneration());
  check_assert(! record->isVisited);
  record->isVisited = true;
  record->proofDisproof = makeProofDisproof(proofLimit, disproofLimit);
  for (;;)
  {
    check_assert(! record->findLoop(path, table.getTwinTable()));
    unsigned int childBestProofNumber, childSecondBestProofNumber;
    unsigned int currentDisproofNumber, childBestDisproofNumber;
    CheckMove *bestMove;
    ProofDisproof bestResultInSolved;
#ifdef CHECK_EXTRA_LIMIT_PROOF
    const unsigned int proofAverage =
#endif
      record->selectBestAttackMove(path, table.getTwinTable(),
				   childBestProofNumber,
				   childSecondBestProofNumber,
				   currentDisproofNumber, childBestDisproofNumber,
				   bestResultInSolved, bestMove);
    if (! bestMove)
    {
      if (bestResultInSolved != LoopDetection)
      {
	record->twins.clear();
	(*record).template propagateNoCheckmate<P>(bestResultInSolved);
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
      CheckTableUtil::allocateNext(bestMove->move, bestMove->record, table,
				   state->getHash(), path, record);
      if (bestMove->record->isVisited
	  || bestMove->findLoop(path, table.getTwinTable())
	  || isPawnDropFoul(bestMove->record->proofDisproof, 
			    bestMove->move)
	  || (getProof(bestMove->record->proofDisproof)
	      && ((bestMove->record->proofDisproof
		   != CheckHashRecord::initialProofDisproof())
		  || (bestMove->record->distance <= record->distance))))
	continue; // confluence or something found by using dominance, so perform selection again
    }

    check_assert(bestMove->record);
    check_assert(! bestMove->record->isVisited);
    check_assert(! bestMove->findLoop(path, table.getTwinTable()));
    if (getProof(bestMove->record->proofDisproof)==0)
    {
      check_assert(! isPawnDropFoul(bestMove->record->proofDisproof, 
				    bestMove->move));
      if (record->bestMove == 0)
	record->bestMove = bestMove;
      check_assert(bestMove == record->bestMove);
      check_assert(bestMove->record->hasProofPieces());
      record->setProofPieces(ProofPieces::attack(bestMove->move, bestMove->record->proofPieces()));
      (*record).template propagateCheckmate<P>(Checkmate);
      CheckmateRecorder::setLeaveReason("checkmate found");
      return; // 詰み
    }

    if (childBestProofNumber>=proofLimit 
	|| currentDisproofNumber>=disproofLimit
	|| currentDisproofNumber==0
	|| exceedNodeCount(childBestProofNumber))
    {
      CheckmateRecorder::setLeaveReason("limit over");
      check_assert(currentDisproofNumber <= DISPROOF_LIMIT);
      record->setProofDisproof(childBestProofNumber, currentDisproofNumber);
      return;
    }

    const ProofDisproof& pdp = bestMove->record->proofDisproof;
    check_assert(! isFinal(pdp));
    check_assert(record->useMaxInsteadOfSum
		 || (bestMove->record->distance > record->distance));
#ifdef CHECK_EXTRA_LIMIT_PROOF
    const unsigned int nextProofLimit
      = addWithSaturation(proofLimit, childSecondBestProofNumber, proofAverage)
      - bestMove->cost_proof;
#else
    const unsigned int nextProofLimit
      = ((proofLimit <= childSecondBestProofNumber)
	 ? proofLimit
	 : childSecondBestProofNumber +1)
      - bestMove->cost_proof;
#endif
    const unsigned int nextDisproofLimit
      = disproofLimit-currentDisproofNumber+childBestDisproofNumber;
    ChildDefenseHelper<P,CheckmateSearcher>
      helper(*this, nextProofLimit, nextDisproofLimit, 
	     record, bestMove->record);
    CheckmateRecorder::setNextMove(&*bestMove);
    ApplyMoveWithPath<P>::doUndoMove(*state,path,bestMove->move,helper);
    check_assert(bestMove->record->isConfluence
		 || (bestMove->record->parent == record));
    if (isFinal(record->proofDisproof))
      return;
    if (getProof(pdp) == 0)
    {
      if (! isPawnDropFoul(pdp, bestMove->move))
      {
	if (record->bestMove == 0) // TODO: 2057:72
	  record->bestMove = bestMove;
	check_assert(bestMove == record->bestMove);
	check_assert(bestMove->record->hasProofPieces());
	record->setProofPieces(ProofPieces::attack(bestMove->move, bestMove->record->proofPieces()));
	(*record).template propagateCheckmate<P>(Checkmate); // Checkmate instead of NoEscape
	CheckmateRecorder::setLeaveReason("checkmate found after move");
	return; // 詰み
      }
      // 打歩詰め
      record->addToSolvedInAttack(*bestMove, PawnCheckmate);
      record->filter.addTarget(MoveFlags::NoPromote);
    }
    else if (getDisproof(pdp) == 0) // 不詰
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
    const TwinEntry *loopDetected = bestMove->findLoop(path, table.getTwinTable());
    if (((pdp == PawnCheckmate) 
	 || (loopDetected && loopDetected->move.record
	     && (loopDetected->move.record->bestResultInSolved
		 == PawnCheckmate)))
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
	    CheckTableUtil::allocateNext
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
    record->setProofPieces(ProofPieces::leaf(*state, P));
    (*record).template propagateCheckmate<P>(NoEscape);
    return true; // 一手ばったり
  }

  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    unsigned int proof, disproof;
    HEstimator::defenseH(attacker, *state, p->move, 
			 proof, disproof);
    p->h_proof = proof;
    p->h_disproof = disproof;
    check_assert(p->h_proof && p->h_disproof);
  }

  int minCost = 128;		// 正になるよう補正
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    CostEstimator::setDefenseCost(P, *state, *p);
    minCost = std::min((int)p->cost_disproof, minCost);
  }
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
    p->cost_disproof -= minCost;
  return false;
}
  
template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
void osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
defense(unsigned int proofLimit, unsigned int disproofLimit, 
	CheckHashRecord *parent, CheckHashRecord *record)
{
#ifndef NDEBUG
  CheckmateRecorder::Tracer tracer("defense", record, state->getHash(), path,
				   proofLimit, disproofLimit);
#endif
  nodeCount++;

  check_assert(proofLimit < PROOF_LIMIT);
  check_assert(disproofLimit < DISPROOF_LIMIT);
  check_assert(record && parent && record->parent);
  check_assert(! record->findLoop(path, table.getTwinTable()));
  check_assert(! record->isVisited);
  check_assert(! isFinal(record->proofDisproof));
  check_assert(! (getProof(record->proofDisproof)>proofLimit));
  check_assert(! (getDisproof(record->proofDisproof)>disproofLimit));

  record->confirmParent(parent, false);
  if (record->sameBoards)
  {
    const CheckHashRecord *loop = 
      (*record->sameBoards).template
      findIneffectiveDropLoop<P>(state->getHash().blackStand());
    if (loop)
    {
      record->setLoopDetection(path, loop);
      CheckmateRecorder::setLeaveReason("loop confirmation (drop)");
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
    ratio.add(isFinal(record->proofDisproof)|| record->findLoop(path, table.getTwinTable()));
#  endif      
    if (isFinal(record->proofDisproof) || record->findLoop(path, table.getTwinTable()))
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
    const bool disproved = prover.proofEscape(*state, path, oracle, escapeMove, 
					      record->parent->bestMove->move);
#  ifdef CHECKMATE_DEBUG
    ratio.add(disproved);
#  endif      
    if (disproved)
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
      const bool disproved = prover.proofEscape(*state, path, oracle, escapeMove, 
						record->parent->bestMove->move);
#    ifdef CHECKMATE_DEBUG
      ratio.add(disproved);
#    endif      
      if (disproved)
	return;
    }
  }
#  endif
#endif

  check_assert(! record->needMoveGeneration());
  record->isVisited = true;
  record->proofDisproof = makeProofDisproof(proofLimit, disproofLimit);
  for (;;)
  {
    check_assert(! record->findLoop(path, table.getTwinTable()));
    unsigned int childBestDisproofNumber, childSecondBestDisproofNumber;
    unsigned int currentProofNumber, childBestProofNumber;
    ProofDisproof bestResultInSolved;
    CheckMove *bestMove;
#ifdef CHECK_EXTRA_LIMIT_DISPROOF
    const unsigned int disproofAverage =
#endif
      record->selectBestDefenseMove(path, table.getTwinTable(),
				    childBestDisproofNumber,
				    childSecondBestDisproofNumber,
				    currentProofNumber, childBestProofNumber,
				    bestResultInSolved, bestMove);
    if (! bestMove)
    {
      if (! record->filter.isTarget(MoveFlags::BlockingBySacrifice))
      {
	record->filter.addTarget(MoveFlags::BlockingBySacrifice);
	for (CheckMoveList::iterator p=record->moves.begin(); 
	     p!=record->moves.end(); ++p)
	{
	  if (p->flags.isSet(MoveFlags::BlockingBySacrifice))
	  {
	    if (! p->record)
	    {
	      CheckTableUtil::allocateNext
		(p->move, p->record, table, state->getHash(), path, record);
	    }
#ifdef PROOF_SIMULATION
	    if (BlockingSimulation<P>::proof(*state, path, record, table, *p))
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
	CheckmateRecorder::setLeaveReason("no unsolved moves");
	check_assert(getProof(record->bestResultInSolved) == 0);
	record->setProofPieces(ProofPieces::defense(record->moves, *state));
	(*record).template propagateCheckmate<P>(record->bestResultInSolved);
	return;
      }
      continue;
    }
    check_assert(bestMove);
    record->bestMove = &*bestMove;

    if (! bestMove->record)
    {
      CheckTableUtil::allocateNext(bestMove->move, bestMove->record, table,
				   state->getHash(), path, record);
      if ((! bestMove->record->isVisited)
	  && (! bestMove->findLoop(path, table.getTwinTable()))
	  && getDisproof(bestMove->record->proofDisproof)
	  && ((bestMove->record->proofDisproof 
	       != CheckHashRecord::initialProofDisproof())
	      || (bestMove->record->distance <= record->distance)))
	continue; // confluence or something found by using dominance, so perform selection again
    }

    check_assert(bestMove->record);
    if (getDisproof(bestMove->record->proofDisproof)==0)
    {
      record->twins.clear();
      (*record).template propagateNoCheckmate<P>(bestMove->record->proofDisproof);
      CheckmateRecorder::setLeaveReason("no checkmate found");
      return;
    }
    if (bestMove->record->isVisited)
    {
      record->setLoopDetection(path, *bestMove, bestMove->record);
      CheckmateRecorder::setLeaveReason("loop to visited");
      return;
    }
    if (const TwinEntry *loop = bestMove->findLoop(path, table.getTwinTable()))
    {
      record->template setLoopDetectionTryMerge<P>
	(path, *bestMove, loop->loopTo);
      CheckmateRecorder::setLeaveReason("loop found");
      return;
    }

    if (childBestDisproofNumber>=disproofLimit 
	|| currentProofNumber>=proofLimit
	|| exceedNodeCount(currentProofNumber))
    {
      check_assert(currentProofNumber);
      check_assert(currentProofNumber<=PROOF_LIMIT);
      record->setProofDisproof(currentProofNumber, childBestDisproofNumber);
      CheckmateRecorder::setLeaveReason("limit over");
      return;
    }
    check_assert(bestMove->record && (! bestMove->record->isVisited)
		 && (! bestMove->findLoop(path, table.getTwinTable())));
    check_assert(! isFinal(bestMove->record->proofDisproof));
    const unsigned int nextProofLimit
      = proofLimit-currentProofNumber+childBestProofNumber;
#ifdef CHECK_EXTRA_LIMIT_DISPROOF
    const unsigned int nextDisproofLimit
      = addWithSaturation(disproofLimit, 
			  childSecondBestDisproofNumber, disproofAverage)
      - bestMove->cost_disproof;
#else
    const unsigned int nextDisproofLimit
      = ((disproofLimit <= childSecondBestDisproofNumber)
	 ? disproofLimit 
	 : childSecondBestDisproofNumber +1)
      - bestMove->cost_disproof;
#endif
    ChildAttackHelper<P,CheckmateSearcher> 
      helper(*this, nextProofLimit, nextDisproofLimit, 
	     record, bestMove->record);
    CheckmateRecorder::setNextMove(&*bestMove);
    ApplyMoveWithPath<PlayerTraits<P>::opponent>::doUndoMove
      (*state,path,bestMove->move,helper);
    check_assert(bestMove->record->isConfluence
		 || (bestMove->record->parent == record)
		 || record->finalByDominance());
    if (isFinal(record->proofDisproof))
      return;
    if (getDisproof(bestMove->record->proofDisproof)==0)
    {
      record->twins.clear();
      (*record).template propagateNoCheckmate<P>(bestMove->record->proofDisproof);
      CheckmateRecorder::setLeaveReason("no checkmate after move");
      return; // 不詰
    }
#ifdef PROOF_SIMULATION
    if ((getProof(bestMove->record->proofDisproof)==0)
	&& isOffBoard(getFrom(bestMove->move)))
    {
      BlockingSimulation<P>::proofSibling(*state, path, record, table, *bestMove);
    }
#endif
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
inline
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
exceedRootTolerance(unsigned int proofNumber, unsigned int disproofNumber,
		    unsigned int continuousNoExpandLoop)
{
  return (proofNumber >= ROOT_PROOF_TOL)
    || (disproofNumber >= ROOT_DISPROOF_TOL)
    || (continuousNoExpandLoop >= ROOT_NOEXPAND_TOL);
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
osl::checkmate::ProofDisproof osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
hasCheckmateMove(State& s, const PathEncoding& rootPath, 
		 size_t searchNodeLimit, Move& bestMove)
{
  assert(P == attacker);
  check_assert(s.getTurn()==P);
  assert(nodeCount == 0);
  state = &s;
  path = rootPath;
  CheckmateRecorder::setState(state);

  CheckHashRecord *record = table.find(state->getHash());
  if (! record)
  {
    const PieceStand white_stand(WHITE, *state);

    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocate(record, table, state->getHash(), white_stand,
			     path, root);
  }
  if (isFinal(record->proofDisproof))
  {
    if (record->hasBestMove())
      bestMove = record->bestMove->move;
    check_assert((getProof(record->proofDisproof) != 0) || 
		 (record->hasBestMove() && isValid(bestMove)));
    return record->proofDisproof;
  }
  assert(record->parent);
  if (record->findLoop(path, table.getTwinTable()))
    return LoopDetection;
  if (totalNodeCount>totalNodeLimit)
    return CheckUnknown;
  searchNodeLimit=std::min(searchNodeLimit,totalNodeLimit-totalNodeCount);
  this->searchNodeLimit = searchNodeLimit;
  unsigned int proofNumber = getProof(record->proofDisproof);
  unsigned int disproofNumber = getDisproof(record->proofDisproof);
  size_t continuousNoExpandLoop = 0;
  CheckmateRecorder::rootLog("hasCheckmateMove start", table.size(),
			     continuousNoExpandLoop);
  check_assert(! record->isVisited);
  for (;;)
  {
    assert(path == rootPath);
    const size_t nodeSizeAtRoot = table.size();
    CheckmateRecorder::setNextMove(0);
    attack<P>(ROOT_PROOF_TOL, ROOT_DISPROOF_TOL, record->parent, record);
    record->isVisited = false;
    if (record->findLoop(path, table.getTwinTable()))
    {
      clearNodeCount();
      return LoopDetection;
    }
    proofNumber=getProof(record->proofDisproof);
    disproofNumber=getDisproof(record->proofDisproof);
    check_assert(!(proofNumber==0 && disproofNumber==0));
    if (proofNumber == 0 || disproofNumber==0 
	|| exceedNodeCount(proofNumber)
	|| exceedRootTolerance(proofNumber, disproofNumber, continuousNoExpandLoop))
    {
      if (record->hasBestMove())
      {
	bestMove = record->bestMove->move;
	check_assert((disproofNumber == 0) || (bestMove && isValid(bestMove)));
      }
      check_assert((proofNumber != 0) || (record->hasBestMove() && isValid(bestMove)));
      clearNodeCount();
      return record->proofDisproof;
    }
    if (nodeSizeAtRoot == table.size())
      ++continuousNoExpandLoop;
    else
      continuousNoExpandLoop = 0;
    CheckmateRecorder::rootLog("hasCheckmateMove", table.size(), continuousNoExpandLoop);
  }
}

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
osl::checkmate::ProofDisproof osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
hasEscapeMove(State& s, const PathEncoding& rootPath, 
	      size_t searchNodeLimit, Move lastMove)
{
  assert(P == attacker);
  assert(s.getTurn()==alt(P));
  assert(nodeCount == 0);
  state = &s;
  path = rootPath;
  CheckmateRecorder::setState(state);
  check_assert(state->hasEffectBy(P,(*state).template getKingPosition<PlayerTraits<P>::opponent>()));

  CheckHashRecord *record = table.find(state->getHash());
  if (! record)
  {
    const PieceStand white_stand(WHITE, *state);
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    root->moves.clear();
    root->moves.push_back(CheckMove(lastMove));
    root->bestMove = &*root->moves.begin();
    CheckTableUtil::allocate(record, table, state->getHash(), white_stand,
			     path, root);
  }
  if (isFinal(record->proofDisproof))
  {
    if (isPawnDropFoul(record->proofDisproof, lastMove))
      return PawnCheckmate;
    return record->proofDisproof;
  }
  if (record->findLoop(path, table.getTwinTable()))
    return LoopDetection;
  if (totalNodeCount>totalNodeLimit)
    return CheckUnknown;
  searchNodeLimit=std::min(searchNodeLimit,totalNodeLimit-totalNodeCount);
  this->searchNodeLimit = searchNodeLimit;

  unsigned int proofNumber = getProof(record->proofDisproof);
  unsigned int disproofNumber = getDisproof(record->proofDisproof);
  size_t continuousNoExpandLoop = 0;
  CheckmateRecorder::rootLog("hasEscapeMove start", table.size(),
			     continuousNoExpandLoop);
  check_assert(! record->isVisited);
  for (;;)
  {
    const size_t nodeSizeAtRoot = table.size();
    check_assert(path == rootPath);
    CheckmateRecorder::setNextMove(0);
    defense<P>(ROOT_PROOF_TOL, ROOT_DISPROOF_TOL, record->parent, record);
    record->isVisited = false;
    proofNumber=getProof(record->proofDisproof);
    disproofNumber=getDisproof(record->proofDisproof);
    check_assert(!(proofNumber==0 && disproofNumber==0));
    if (record->findLoop(path, table.getTwinTable()))
    {
      clearNodeCount();
      return LoopDetection;
    }
    if (isFinal(record->proofDisproof) 
	|| exceedNodeCount(proofNumber)
	|| exceedRootTolerance(proofNumber, disproofNumber, continuousNoExpandLoop))
    {
      clearNodeCount();
      if (isPawnDropFoul(record->proofDisproof, lastMove))
	return PawnCheckmate;
      return record->proofDisproof;
    }
    if (nodeSizeAtRoot == table.size())
      ++continuousNoExpandLoop;
    else
      continuousNoExpandLoop = 0;
    CheckmateRecorder::rootLog("hasEscapeMove", table.size(), continuousNoExpandLoop);
  }
}

#endif /* _CHECKMATE_SEARHCER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
