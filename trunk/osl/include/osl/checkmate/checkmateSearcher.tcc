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
#define ROOT_PROOF_TOL 65536ul
/** root で打切る反証数の閾値 */
#define ROOT_DISPROOF_TOL 65536ul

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
  const Position opKingPosition
    =(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  check_assert(! state->hasEffectBy(P,opKingPosition)); // 逃げる手になっていなかった
  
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
  check_assert(! record->isLoopDetection(path));
  check_assert(! isFinal(record->proofDisProof));
  check_assert((getProof(record->proofDisProof) < proofLimit));
  check_assert((getDisProof(record->proofDisProof) < disProofLimit));
  record->confirmParent(parent, true);
  if (record->sameBoards && (*record->sameBoards).template
      findIneffectiveDropLoop<P>(state->getHash().blackStand()))
  {
    record->setLoopDetection(path);
    CheckMateRecorder::setLeaveReason("loop confirmation (drop)");
    return;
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
    ratio.add(isFinal(record->proofDisProof)|| record->isLoopDetection(path));
#endif      
    if (isFinal(record->proofDisProof) || record->isLoopDetection(path))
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
    ratio.add(isFinal(record->proofDisProof) || record->isLoopDetection(path));
#endif      
    if (isFinal(record->proofDisProof) || record->isLoopDetection(path))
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
      ratio.add(isFinal(record->proofDisProof)|| record->isLoopDetection(path));
#    endif      
      DisproofOracleAttack<P> oracle(record, p->path);
      assert(oracle.isValid());
      typedef OracleDisprover<State,Table> disprover_t;
      disprover_t disprover(table);
      disprover.proofNoCheckmate(*state, path, oracle);
#    ifdef CHECKMATE_DEBUG
      ratio.add(isFinal(record->proofDisProof) || record->isLoopDetection(path));
#    endif      
      if (isFinal(record->proofDisProof) || record->isLoopDetection(path))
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
    check_assert(! record->isLoopDetection(path));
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
	record->setLoopDetection(path);
	return;
      }
    }
    check_assert(bestMove);
    record->bestMove = bestMove;

    if (! bestMove->record)
    {
      CheckTableUtil::allocateRecord
	(bestMove->record, table, 
	 state->getHash().newHashWithMove(bestMove->move), 
	 PathEncoding(path, bestMove->move), record);
      if (bestMove->record->isVisited
	  || bestMove->isLoopDetection(path)
	  || isPawnDropFoul(bestMove->record->proofDisProof, 
			    bestMove->move)
	  || (getProof(bestMove->record->proofDisProof)
	      && ((bestMove->record->proofDisProof
		   != CheckHashRecord::initialProofDisProof())
		  || (bestMove->record->distance <= record->distance))))
	continue; // confluence or something found by using dominance, so perform selection again
    }

    check_assert(bestMove->record && (! bestMove->record->isVisited)
		 && (! bestMove->isLoopDetection(path)));
    if (getProof(bestMove->record->proofDisProof)==0)
    {
      check_assert(! isPawnDropFoul(bestMove->record->proofDisProof, 
				    bestMove->move));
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
      continue;
    }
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
  check_assert(! record->isLoopDetection(path));
  check_assert(! record->isVisited);
  check_assert(! isFinal(record->proofDisProof));
  check_assert(! (getProof(record->proofDisProof)>proofLimit));
  check_assert(! (getDisProof(record->proofDisProof)>disProofLimit));

  record->confirmParent(parent, false);
  if (record->sameBoards && (*record->sameBoards).template
      findIneffectiveDropLoop<P>(state->getHash().blackStand()))
  {
    record->setLoopDetection(path);
    CheckMateRecorder::setLeaveReason("loop confirmation (drop)");
    return;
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
    ratio.add(isFinal(record->proofDisProof)|| record->isLoopDetection(path));
#  endif      
    if (isFinal(record->proofDisProof) || record->isLoopDetection(path))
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
    ratio.add(isFinal(record->proofDisProof)|| record->isLoopDetection(path));
#  endif      
    if (isFinal(record->proofDisProof) || (record->isLoopDetection(path)))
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
      ratio.add(isFinal(record->proofDisProof)|| record->isLoopDetection(path));
#    endif      
      if (isFinal(record->proofDisProof) || record->isLoopDetection(path))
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
    check_assert(! record->isLoopDetection(path));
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
	record->useMaxInsteadOfSum = true;
	for (CheckMoveList::iterator p=record->moves.begin(); 
	     p!=record->moves.end(); ++p)
	{
	  if (p->flags.isSet(MoveFlags::Interpose))
	  {
	    CheckTableUtil::allocateRecord
	      (p->record, table, 
	       state->getHash().newHashWithMove(p->move), 
	       PathEncoding(path, p->move), record);
#ifdef PROOF_SIMULATION
	    if (proofBySimulation<P>(record, *p))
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
      CheckTableUtil::allocateRecord
	(bestMove->record, table, 
	 state->getHash().newHashWithMove(bestMove->move), 
	 PathEncoding(path, bestMove->move), record);
      if ((! bestMove->record->isVisited)
	  && (! bestMove->isLoopDetection(path))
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
      return; // 詰みなし
    }
    if (bestMove->record->isVisited
	|| bestMove->isLoopDetection(path))
    {
      record->setLoopDetection(path, *bestMove);
      CheckMateRecorder::setLeaveReason("loop found");
      return; // 詰みなし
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
		 && (! bestMove->isLoopDetection(path)));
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
      check_assert(record->finalByDominance);
      return;
    }
    if (getDisProof(bestMove->record->proofDisProof)==0)
    {
      record->twins.clear();
      (*record).template propagateNoCheckMate<P>(bestMove->record->proofDisProof);
      CheckMateRecorder::setLeaveReason("no checkmate after move");
      return; // 不詰
    }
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
  if (record->isLoopDetection(path))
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
  for (;;){
    assert(path == rootPath);
    const size_t nodeSizeAtRoot = table.size();
    CheckMateRecorder::setNextMove(0);
    attack<P>(ROOT_PROOF_TOL, ROOT_DISPROOF_TOL, record->parent, record);
    record->isVisited = false;
    if (record->isLoopDetection(path))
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
  if (record->isLoopDetection(path))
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
    if (record->isLoopDetection(path))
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

namespace osl
{
  namespace checkmate
  {
    template <class Prover, Player P>
    struct CallProver
    {
      typedef typename Prover::state_t state_t;
      bool *result;
      Prover *prover;
      state_t *state;
      ProofOracleAttack<P> oracle;
      const PathEncoding& path;
      CallProver(bool *r, Prover *p, state_t *s, 
		 ProofOracleAttack<P> o, const PathEncoding& pa)
	: result(r), prover(p), state(s), oracle(o), path(pa)
      {
      }
      void operator()(Position p)
      {
	Move checkMove; // 本当は不要 interface 増やす?
	*result = (*prover).template proofWin<P>
	  (*state, path, oracle, checkMove);
      }
    };
  } // namespace checkmate
} // namespace osl

template<typename State,class Table,class HEstimator,class CostEstimator>
template<osl::Player P>
bool osl::checkmate::CheckmateSearcher<State,Table,HEstimator,CostEstimator>::
proofBySimulation(const CheckHashRecord *record, const CheckMove& move)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio oracleFound("interpose proof:oracle found"), 
    proven("interpose proof:sim success");
#endif
  CheckMoveList::const_iterator p=record->moves.begin();
  for (; p!=record->moves.end(); ++p)
  {
    if (p->flags.isSet(MoveFlags::Solved)
	&& (getTo(p->move) == getTo(move.move)))
      break;
  }
#ifdef CHECKMATE_DEBUG
  oracleFound.add(p != record->moves.end());
#endif    
  if (p == record->moves.end())
    return false;
  
  ProofOracleAttack<P> oracle(p->record);
  assert(oracle.isValid());
  typedef OracleProver<State,Table> prover_t;
  prover_t prover(table);
  bool result;
  CallProver<prover_t,P> helper(&result, &prover, state, oracle, path);
  ApplyMoveWithPath<PlayerTraits<P>::opponent>::doUndoMove
    (*state, path, move.move, helper);
#ifdef CHECKMATE_DEBUG
  proven.add(result);
#endif
  return result;
}

#endif /* _CHECKMATE_SEARHCER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
