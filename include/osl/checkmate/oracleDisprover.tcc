/* oracleDisprover.tcc
 */
#ifndef _ORACLEDISPROVER_TCC
#define _ORACLEDISPROVER_TCC

#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/checkmate/checkMateRecorder.h"
#include "osl/checkmate/sameBoardList.h"
#include "osl/applyMoveWithPath.h"
#include <iostream>

#ifdef CHECKMATE_DEBUG
#  include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#endif

// 不変条件: (! record->needMoveGeneration()) の時は手生成が終了していること
namespace osl
{
  namespace checkmate
  {
    /**
     * OracleDisprover::defense を呼ぶhelper
     * @param P 攻撃側
     */
    template <Player P, class Disprover>
    struct OracleDisproverDefense
    {
      Disprover *prover;
      CheckHashRecord *record;
      DisproofOracleDefense<P> oracle;
      OracleDisproverDefense(Disprover *p, 
			     CheckHashRecord *r, DisproofOracleDefense<P> o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	assert(! record->isVisited);
	(*prover).template defense<P>(record, oracle);
	record->isVisited = false;
      }
    };

    /**
     * OracleDisprover::attack を呼ぶhelper
     * @param P 攻撃側
     */
    template <Player P, class Disprover>
    struct OracleDisproverAttack
    {
      Disprover *prover;
      CheckHashRecord *record;
      DisproofOracleAttack<P> oracle;
      OracleDisproverAttack(Disprover *p, 
			    CheckHashRecord *r, DisproofOracleAttack<P> o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	assert(! record->isVisited);
	(*prover).template attack<P>(record, oracle);
	record->isVisited = false;
      }
    };

  } // namespace checkmate
} // namespace osl

template <class State, class Table>
template <osl::Player P>
bool osl::checkmate::OracleDisprover<State,Table>::
proofNoCheckmate(State& state, const PathEncoding& rootPath,
		 DisproofOracleAttack<P> oracle)
{
  check_assert(oracle.isValid());
  check_assert(state.getTurn() == P);
#ifdef CHECKMATE_DEBUG
  try
  {
    CheckTableAnalyzer analyzer;
    analyzer.disproofTreeSize(oracle.guide, oracle.path, false, true);
  }
  catch(...)
  {
    std::cerr << "OracleDisprover::proofNoCheckmate confirmation failed\n";
    check_assert((oracle.guide->dump(), 0));
    throw;
  }
#endif
  path = rootPath;
  this->state = &state;
  CheckMateRecorder::setState(&state);
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocateRecord(record, table, state.getHash(), path, root);
  }

  if ((! isFinal(record->proofDisProof))
      && (! record->findLoop(path)))
  {
    const bool visitedBeforeAttack = record->isVisited;
    CheckMateRecorder::setNextMove(0);
    record->isVisited = false;
    attack<P>(record, oracle);
    record->isVisited = visitedBeforeAttack;
  }
  if (isCheckmateFail(record->proofDisProof)
      || record->findLoop(path))
    return true;

  return false;
}

template <class State, class Table>
template <osl::Player P>
bool osl::checkmate::OracleDisprover<State,Table>::
proofEscape(State& state, const PathEncoding& rootPath,
	    DisproofOracleDefense<P> oracle, Move& bestMove, Move lastMove)
{
  check_assert(oracle.isValid());
  check_assert(state.getTurn() == alt(P));
#ifdef CHECKMATE_DEBUG
  try
  {
    check_assert(isCheckmateFail(oracle.guide->proofDisProof)
		 || oracle.guide->findLoop(oracle.path)
		 || ((! oracle.guide->twins.empty())
		     && oracle.guide->hasBestMove()
		     && oracle.guide->getBestMove()->findLoop(oracle.path))
		 || oracle.guide->proofDisProof == NoEscape
		 || (oracle.guide->dump(), 0));
    CheckTableAnalyzer analyzer;
    analyzer.disproofTreeSize(oracle.guide, oracle.path, true, true);
  }
  catch(...)
  {
    std::cerr << "OracleDisprover::proofEscape confirmation failed\n";
    check_assert(0);
    throw;
  }
#endif
  path = rootPath;
  this->state = &state;
  CheckMateRecorder::setState(&state);
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocateRecord(record, table, state.getHash(), path, root);
  }

  if ((! isFinal(record->proofDisProof))
      && (! record->findLoop(path)))
  {
    const bool visitedBeforeDefense = record->isVisited;
    CheckMateRecorder::setNextMove(0);
    record->isVisited = false;
    defense<P>(record, oracle);
    record->isVisited = visitedBeforeDefense;
  }
  if (isCheckmateFail(record->proofDisProof)
      || record->findLoop(path))
  {
    if (record->hasBestMove())
    {
      bestMove = record->getBestMove()->move;
      check_assert(bestMove && isValid(bestMove));
      check_assert(getPlayer(bestMove) == alt(P));
    }
    else
    {
      check_assert(record->findLoop(path));
    }
    return true;
  }
  if (isPawnDropFoul(record->proofDisProof, lastMove))
    return true;
  return false;
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleDisprover<State,Table>::
attack(CheckHashRecord *record, DisproofOracleAttack<P> oracle)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("disproof oracle attack ", record, 
				   state->getHash(), path, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(state->getTurn() == P);
  check_assert(record);
  check_assert(! record->isVisited);
  check_assert(! record->findLoop(path));
  record->isVisited = true;
  check_assert(! isFinal(record->proofDisProof));

  const Position targetKingPosition
    =(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  // 逃げる手になっていなかった場合，oracle なのでありうる
  if (state->hasEffectBy(P,targetKingPosition))
  {
    record->proofDisProof = NoEscape;
    CheckMateRecorder::setLeaveReason("invalid defense");
    return;
  }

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
    CheckMoveGenerator<P>::generateAttack(*state, record->moves);
    if (record->moves.empty()) 
    {
      record->proofDisProof = NoCheckMate;
      CheckMateRecorder::setLeaveReason("no attack moves");
      return;
    }
  }
  record->proofDisProof = makeProofDisProof(1, record->moves.size());
  record->filter = MoveFilter(); // danger?
  ProofDisProof bestResultInSolved = record->bestResultInSolved;
examine_moves:
  for (CheckMoveList::iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    check_assert(getPlayer(p->move) == P);
    if (! record->filter.isTarget(p->flags)) // 不成など
      continue;
    if (! p->record)
    {
      CheckTableUtil::allocateRecord(p->move, p->record, table, 
				     state->getHash(), path, record);
    }
    const TwinEntry *loopDetected = p->findLoop(path);
    if (loopDetected)
    {
#ifdef PAWN_CHECKMATE_SENSITIVE
      if ((record->bestResultInSolved != PawnCheckMate)
	  && loopDetected->move.record
	  && (loopDetected->move.record->bestResultInSolved == PawnCheckMate))
      {
	record->bestResultInSolved 
	  = betterForAttack(record->bestResultInSolved, PawnCheckMate);
      }
#endif
      bestResultInSolved = betterForAttack(bestResultInSolved, LoopDetection);
      continue;
    }
    if (p->record->isVisited)
    {
      if (p->record->proofDisProof == PawnCheckMate)
	record->bestResultInSolved 
	  = betterForAttack(record->bestResultInSolved, PawnCheckMate);
      bestResultInSolved = betterForAttack(bestResultInSolved, LoopDetection);
      continue;
    }
    if (! isFinal(p->record->proofDisProof))
    {
      DisproofOracleDefense<P> newOracle = oracle.expandOracle(p->move);
      if (! newOracle.isValid())
      {
	CheckMateRecorder::setLeaveReason("invalid oracle");
#ifdef CHECKMATE_DEBUG
	CheckMateRecorder::DepthTracer::stream() << p->move << "\n";
#endif
	return;
      }
      if (! isFinal(p->record->proofDisProof))
      {
	OracleDisproverDefense<P,OracleDisprover> 
	  oracleDisprover(this, p->record, newOracle);
	CheckMateRecorder::setNextMove(&*p);
	ApplyMoveWithPath<P>::doUndoMove(*state, path, p->move,oracleDisprover);
      }
    }
    if (isCheckmateFail(p->record->proofDisProof))
    {
      check_assert(p->record->proofDisProof != LoopDetection);
      record->addToSolvedInAttack(*p, p->record->proofDisProof);
      continue;
    }
    if (isPawnDropFoul(p->record->proofDisProof, p->move))
    {
      record->addToSolvedInAttack(*p, PawnCheckMate);
      continue;
    }
    if (p->findLoop(path))
    {
      bestResultInSolved = betterForAttack(bestResultInSolved, LoopDetection);
      continue;
    }
    assert(! isCheckmateFail(p->record->proofDisProof));
    CheckMateRecorder::setLeaveReason("no-nocheckmate move found");
#ifdef CHECKMATE_DEBUG
    CheckMateRecorder::DepthTracer::stream() << p->move << "\n";
#endif
    record->bestMove = &*p;
    return;
  }
#ifdef DELAY_SACRIFICE
  if (! record->filter.isTarget(MoveFlags::Sacrifice))
  {
    record->filter.addTarget(MoveFlags::Sacrifice);
    goto examine_moves;
  }
#endif
  if ((record->bestResultInSolved == PawnCheckMate)
      && (! record->filter.isTarget(MoveFlags::NoPromote)))
  {
    if (! oracle.guide->filter.isTarget(MoveFlags::NoPromote))
    {
      CheckMateRecorder::setLeaveReason("NoPromote in oracle");
      return;
    }
    record->filter.addTarget(MoveFlags::NoPromote);
    goto examine_moves;
  }
  if (! record->filter.isTarget(MoveFlags::Upward))
  {
    record->filter.addTarget(MoveFlags::Upward);
    record->useMaxInsteadOfSum = true;
    goto examine_moves;
  }
  bestResultInSolved = betterForAttack(bestResultInSolved, 
				       record->bestResultInSolved);
  check_assert(isCheckmateFail(bestResultInSolved));
  if (bestResultInSolved == LoopDetection)
    record->template setLoopDetectionInAttack<P>(path);
  else
  {
    record->proofDisProof = record->bestResultInSolved;
    record->twins.clear();
  }
  return;
}

namespace osl
{
  namespace checkmate
  {
    template <class State, Player Attacker>
    struct ConfirmNoEscape
    {
      State *state;
      bool *result;
      ConfirmNoEscape(State *s, bool *r) : state(s), result(r)
      {
      }
      void operator()(Position)
      {
	const Position defenseKingPosition
	  = (*state).template getKingPosition<PlayerTraits<Attacker>::opponent>();
	*result = state->hasEffectBy(Attacker, defenseKingPosition);
      }
    };
  } // namespace checkmate
} // namespace osl

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleDisprover<State,Table>::
confirmNoEscape(CheckHashRecord *record)
{
  if (record->moves.empty())
    CheckMoveGenerator<P>::generateEscape(*state, record->moves);
  if (record->moves.empty()) 
  {
    record->proofDisProof = NoEscape;
    return;
  }
#ifdef CHECKMATE_DEBUG
  for (CheckMoveList::iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    if (p->record)
    {
      if (p->record->proofDisProof != NoEscape)
	return;
    }
    else
    {
      CheckTableUtil::allocateRecord(p->move, p->record, table, 
				     state->getHash(), path, record);
    }

    bool isNoEscape;
    ConfirmNoEscape<State,P> confirm(state, &isNoEscape);
    ApplyMoveWithPath<PlayerTraits<P>::opponent>::doUndoMove
      (*state, path, p->move, confirm);
    if (! isNoEscape)
      return;
  }
  check_assert(0);		// SafeMove ならここにはこない
#endif
  return;
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleDisprover<State,Table>::
defense(CheckHashRecord *record, DisproofOracleDefense<P> oracle)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("disproof oracle defense", record, 
				   state->getHash(), path, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(record);
  check_assert(! record->isVisited);
  record->isVisited = true;
  check_assert(! isFinal(record->proofDisProof));
  check_assert(! record->findLoop(path));
#ifdef CHECKMATE_DEBUG
  const Position attackKingPosition=(*state).template getKingPosition<P>();
  const Position defenseKingPosition=(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  check_assert(! state->hasEffectBy(alt(P),attackKingPosition)); // 王手をかけたら自玉が取られる
  check_assert(state->hasEffectBy(P,defenseKingPosition)); // 王手になってない
#endif
  if (oracle.guide->proofDisProof == NoEscape)
  {
    confirmNoEscape<P>(record);
    return;
  }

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
  
  if (! oracle.bestMove)
  {
    // TODO: この分岐は事前にとれそうな気がする
    CheckMateRecorder::setLeaveReason("empty defense oracle");
    return;
  }
  Move escapeMove = oracle.bestMove;
  check_assert(getPlayer(escapeMove) == alt(P));
  setCapturePtype(escapeMove, 
		  getPtype(state->getPieceOnBoard(getTo(escapeMove))));
  if (! (*state).template isAlmostValidMove<false>(escapeMove))
  {
    CheckMateRecorder::setLeaveReason("invalid defense oracle");
    return;
  }
  
  if (record->moves.empty())
    CheckMoveGenerator<P>::generateEscape(*state, record->moves);

  record->bestMove = 0;
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    if (p->move == escapeMove)
    {
      if (! p->flags.isSet(MoveFlags::Solved))
	record->bestMove = &*p;
      break;
    }
  }
  if (! record->hasBestMove()) // 合法な受手でなかった場合など
  {
    CheckMateRecorder::setLeaveReason("oracle not found");
#ifdef CHECKMATE_DEBUG
    CheckMateRecorder::DepthTracer::stream() << escapeMove << " " << path << " " << oracle.path << "\n";
#endif
    return;
  }

  check_assert(record->hasBestMove()
	       && (record->getBestMove()->move == escapeMove));
  if (! record->getBestMove()->record)
  {
    CheckTableUtil::allocateRecord(escapeMove, record->getBestMove()->record, 
				   table, state->getHash(), path, record);
  }

  if (record->getBestMove()->record->isVisited)
  {
    record->setLoopDetection(path, *record->getBestMove(), 
			     record->getBestMove()->record);
    CheckMateRecorder::setLeaveReason("loop confirmation");
    return;
  }
  if (const TwinEntry *loop = record->getBestMove()->findLoop(path))
  {
    record->template setLoopDetectionTryMerge<P>
      (path, *record->getBestMove(), loop->loopTo);
    CheckMateRecorder::setLeaveReason("loop confirmation");
    return;
  }

  const ProofDisProof& pdp = record->getBestMove()->record->proofDisProof;
  if (! isFinal(pdp))
  {
    DisproofOracleAttack<P> newOracle = oracle.expandOracle();
    if (newOracle.isValid())
    {
      OracleDisproverAttack<P,OracleDisprover> 
	oracleDisprover(this, record->getBestMove()->record, newOracle);
      CheckMateRecorder::setNextMove(&*record->getBestMove());
      ApplyMoveWithPath<PlayerTraits<P>::opponent>::doUndoMove
	(*state, path, escapeMove,oracleDisprover);
    }
  }
  if (isCheckmateFail(pdp))
  {
    check_assert(pdp != LoopDetection);
    record->proofDisProof = pdp;
    record->twins.clear();
    return;
  }
  if (const TwinEntry *loop = record->getBestMove()->findLoop(path))
  {
    record->template
      setLoopDetectionTryMerge<P>(path, *record->getBestMove(), loop->loopTo);
    CheckMateRecorder::setLeaveReason("loop confirmation after move");
    return;
  }
  
  record->bestMove = 0;
  return;
}

template <class State, class Table>
bool osl::checkmate::OracleDisprover<State,Table>::
proofNoCheckmate(State& state, const PathEncoding& path,
		 const CheckHashRecord *record, const PathEncoding& opath)
{
  if (state.getTurn() == BLACK)
  {
    DisproofOracleAttack<BLACK> oracle(record, opath);
    return proofNoCheckmate(state, path, oracle);
  }
  else
  {
    DisproofOracleAttack<WHITE> oracle(record, opath);
    return proofNoCheckmate(state, path, oracle);
  }
}

template <class State, class Table>
bool osl::checkmate::OracleDisprover<State,Table>::
proofEscape(State& state, const PathEncoding& path,
	    CheckHashRecord *record, const PathEncoding& opath,
	    Move& bestMove, Move lastMove)
{
  if (state.getTurn() == BLACK)
  {
    DisproofOracleDefense<WHITE> oracle(record, opath);
    return proofEscape(state, path, oracle, bestMove, lastMove);
  }
  else
  {
    DisproofOracleDefense<BLACK> oracle(record, opath);
    return proofEscape(state, path, oracle, bestMove, lastMove);
  }
}

#endif /* _ORACLEDISPROVER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
