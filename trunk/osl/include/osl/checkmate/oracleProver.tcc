/* oracleProver.tcc
 */
#ifndef _ORACLEPROVER_TCC
#define _ORACLEPROVER_TCC

#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/checkmate/checkMateRecorder.h"
#include "osl/applyMoveWithPath.h"

#ifdef CHECKMATE_DEBUG
#  include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#endif

// 不変条件: (! record->needMoveGeneration()) の時は手生成が終了していること
namespace osl
{
  namespace checkmate
  {
    /**
     * OracleProver::defense を呼ぶhelper
     */
    template <Player P, class Prover>
    struct OracleProverDefense
    {
      Prover *prover;
      CheckHashRecord *record;
      ProofOracleDefense<P> oracle;
      OracleProverDefense(Prover *p, 
			  CheckHashRecord *r, ProofOracleDefense<P> o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	(*prover).template defense<P>(record, oracle);
	record->isVisited = false;
      }
    };

    /**
     * OracleProver::attack を呼ぶhelper
     */
    template <Player P, class Prover>
    struct OracleProverAttack
    {
      Prover *prover;
      CheckHashRecord *record;
      ProofOracleAttack<P> oracle;
      OracleProverAttack(Prover *p, 
			 CheckHashRecord *r, ProofOracleAttack<P> o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	(*prover).template attack<P>(record, oracle);
	record->isVisited = false;
      }
    };

  } // namespace checkmate
} // namespace osl

template <class State, class Table>
template <osl::Player P>
bool osl::checkmate::OracleProver<State,Table>::
proofWin(State& state, const PathEncoding& rootPath, 
	 ProofOracleAttack<P> oracle, Move& bestMove)
{
  check_assert(oracle.isValid());
  check_assert(state.getTurn() == P);
  path = rootPath;
#ifdef CHECKMATE_DEBUG
  {
    CheckTableAnalyzer analyzer;
    PathEncoding path(state.getTurn());		// TODO: oracle に path を持たせる
    analyzer.proofTreeSize(oracle.guide, path, true);
  }
#endif
  this->state = &state;
  CheckMateRecorder::setState(&state);
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocateRecord(record, table, state.getHash(), path, root);
  }
  if (! isFinal(record->proofDisProof)
      && (! record->findLoop(path)))
  {
    const bool visitedBeforeAttack = record->isVisited;
    CheckMateRecorder::setNextMove(0);
    record->isVisited = false;
    attack<P>(record, oracle);
    record->isVisited = visitedBeforeAttack;
  }
  if (isCheckmateSuccess(record->proofDisProof))
  {
    check_assert(record->hasBestMove());
    bestMove = record->getBestMove()->move;
    check_assert(bestMove && isValid(bestMove));
    check_assert(getPlayer(bestMove) == P);
    return true;
  }
  return false;
}

template <class State, class Table>
template <osl::Player P>
bool osl::checkmate::OracleProver<State,Table>::
proofLose(State& state, const PathEncoding& rootPath, 
	  ProofOracleDefense<P> oracle, Move lastMove)
{
  check_assert(oracle.isValid());
  check_assert(state.getTurn() == alt(P));
  path = rootPath;
#ifdef CHECKMATE_DEBUG
  {
    CheckTableAnalyzer analyzer;
    PathEncoding path(state.getTurn());		// TODO: oracle に path を持たせる
    analyzer.proofTreeSize(oracle.guide, path, false);
  }
#endif
  this->state = &state;
  CheckMateRecorder::setState(&state);
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocateRecord(record, table, state.getHash(), path, root);
  }
  if (record->findLoop(path))
    return false;
  if (! isFinal(record->proofDisProof))
  {
    const bool visitedBeforeDefense = record->isVisited;
    CheckMateRecorder::setNextMove(0);
    record->isVisited = false;
    defense<P>(record, oracle);
    record->isVisited = visitedBeforeDefense;
  }
  if (isPawnDropFoul(record->proofDisProof, lastMove))
    return false;
  return isCheckmateSuccess(record->proofDisProof);
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleProver<State,Table>::
attack(CheckHashRecord *record, ProofOracleAttack<P> oracle)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("oracle attack ", record, 
				   state->getHash(), path, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(state->getTurn() == P);
  check_assert(record);
  check_assert(! isFinal(record->proofDisProof));
  check_assert(! record->findLoop(path));
  check_assert(! record->isVisited);
  record->isVisited = true;
#ifdef CHECKMATE_DEBUG
  const Position targetKingPosition
    =(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  check_assert(! state->hasEffectBy(P,targetKingPosition)); // 逃げる手になっていなかった
#endif
  ProofOracleDefense<P> newOracle = oracle.expandOracle();
  if (! newOracle.isValid())
    return;
  Move checkMove = oracle.oracle();
  check_assert(getPlayer(checkMove) == P);
  setCapturePtype(checkMove, 
		  getPtype(state->getPieceOnBoard(getTo(checkMove))));
  if (! (*state).template isAlmostValidMove<false>(checkMove))
    return;

  if (record->moves.empty())
    CheckMoveGenerator<P>::generateAttack(*state, record->moves);

  record->bestMove = 0;
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    if (p->move == checkMove)
    {
      if (! p->flags.isSet(MoveFlags::Solved))
	record->bestMove = &*p;
      break;
    }
  }
  if (! record->hasBestMove()) // 合法な王手でなかった場合など
    return;

  check_assert(record->hasBestMove()
	       && (record->getBestMove()->move == checkMove));
  if (! record->getBestMove()->record)
  {
    CheckTableUtil::allocateRecord(checkMove, record->getBestMove()->record, 
				   table, state->getHash(), path, record);
  }

  if ((! record->getBestMove()->record->isVisited)
      && (! record->getBestMove()->findLoop(path)))
  {
    const ProofDisProof& pdp = record->getBestMove()->record->proofDisProof;
    if (! isFinal(pdp))
    {
      OracleProverDefense<P,OracleProver> 
	oracleProver(this, record->getBestMove()->record, newOracle);
      CheckMateRecorder::setNextMove(&*record->getBestMove());
      ApplyMoveWithPath<P>::doUndoMove(*state, path, checkMove, oracleProver);
    }
    if (isCheckmateSuccess(pdp) && (! isPawnDropFoul(pdp, checkMove)))
    {
      record->proofDisProof = CheckMate;
      return;
    }
  }
  record->bestMove = 0;
  return;
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleProver<State,Table>::
defense(CheckHashRecord *record, ProofOracleDefense<P> oracle)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("oracle defense", record, 
				   state->getHash(), path, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(record);
  check_assert(! record->findLoop(path));
  check_assert(! isFinal(record->proofDisProof));
  check_assert(! record->isVisited);
  record->isVisited = true;

  const Position attackKingPosition=(*state).template getKingPosition<P>();
  const Position defenseKingPosition=(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  // 王手をかけたら自玉が取られる状態 or 王手になっていなかった場合
  // (oracle なのでありうる)
  if (state->hasEffectBy(alt(P),attackKingPosition)
      || (! state->hasEffectBy(P,defenseKingPosition)))
  {
    record->proofDisProof = NoCheckMate;
    return;
  }

  if (record->needMoveGeneration())
  {
    CheckMoveGenerator<P>::generateEscape(*state, record->moves);
    if (record->moves.empty()) 
    {
      record->proofDisProof = NoEscape;
      return;
    }
  }
  record->proofDisProof = makeProofDisProof(record->moves.size(), 1);
examine_moves:
  for (CheckMoveList::iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    check_assert(getPlayer(p->move) == alt(P));
    if (! record->filter.isTarget(p->flags)) // 中合など
      continue;
    if (! p->record)
    {
      CheckTableUtil::allocateRecord(p->move, p->record, table, 
				     state->getHash(), path, record);
    }
    if (p->record->isVisited)
    {
      record->bestMove = &*p;
      record->setLoopDetection(path, *p, p->record);
      return;
    }
    if (const TwinEntry *loop = p->findLoop(path))
    {
      record->bestMove = &*p;
      record->template setLoopDetectionTryMerge<P>(path, *p, loop->loopTo);
      return;
    }
    const ProofDisProof& pdp = p->record->proofDisProof;
    if (! isFinal(pdp))
    {
      ProofOracleAttack<P> newOracle = oracle.expandOracle(p->move);
      if (! newOracle.isValid())
	return;
      OracleProverAttack<P,OracleProver> 
	oracleProver(this, p->record, newOracle);
      CheckMateRecorder::setNextMove(&*p);
      ApplyMoveWithPath<PlayerTraits<P>::opponent>::
	doUndoMove(*state, path, p->move, oracleProver);
    }
    if (! isCheckmateSuccess(pdp))
    {
      record->bestMove = &*p;
      return;
    }
    record->addToSolvedInDefense(*p, p->record->proofDisProof);
  }
  if (! record->filter.isTarget(MoveFlags::Interpose))
  {
    record->filter.addTarget(MoveFlags::Interpose);
    goto examine_moves;
  }
  if (! record->filter.isTarget(MoveFlags::Upward))
  {
    record->filter.addTarget(MoveFlags::Upward);
    record->useMaxInsteadOfSum = true;
    goto examine_moves;
  }
  record->proofDisProof = record->bestResultInSolved;
  check_assert(isCheckmateSuccess(record->proofDisProof));
  return;
}

template <class State, class Table>
bool osl::checkmate::OracleProver<State,Table>::
proofWin(State& state, const PathEncoding& path,
	 const CheckHashRecord *record, Move& bestMove)
{
  if (state.getTurn() == BLACK)
  {
    ProofOracleAttack<BLACK> oracle(record);
    return proofWin(state, path, oracle, bestMove);
  }
  else
  {
    ProofOracleAttack<WHITE> oracle(record);
    return proofWin(state, path, oracle, bestMove);
  }
}

template <class State, class Table>
bool osl::checkmate::OracleProver<State,Table>::
proofLose(State& state, const PathEncoding& path,
	  const CheckHashRecord *record, Move lastMove=MOVE_INVALID)
{
  if (state.getTurn() == BLACK)
  {
    ProofOracleDefense<WHITE> oracle(record);
    return proofLose(state, path, oracle, lastMove);
  }
  else
  {
    ProofOracleDefense<BLACK> oracle(record);
    return proofLose(state, path, oracle, lastMove);
  }
}


#endif /* _ORACLEPROVER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
