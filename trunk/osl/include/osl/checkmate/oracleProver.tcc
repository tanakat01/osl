/* oracleProver.h
 */
#ifndef _ORACLEPROVER_TCC
#define _ORACLEPROVER_TCC

#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/checkmate/checkMateRecorder.h"
#include "osl/applyMove.h"

#ifdef CHECKMATE_DEBUG
#  include "osl/checkmate/checkTableAnalyzer.h"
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
      ProofOracleDefense oracle;
      OracleProverDefense(Prover *p, 
			  CheckHashRecord *r, ProofOracleDefense o)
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
      ProofOracleAttack oracle;
      OracleProverAttack(Prover *p, 
			 CheckHashRecord *r, ProofOracleAttack o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	(*prover).template attack<P>(record, oracle);
	record->isVisited = false;
      }
    };

    inline void findAndSplice(CheckHashRecord *record, CheckMoveList& list,
			      Move checkMove)
    {
      check_assert((&list == &record->noPromoteMoves)
	     || (&list == &record->upwardMoves));
      for (CheckMoveList::iterator p=list.begin(); p!=list.end(); ++p)
      {
	if (p->move == checkMove)
	{
	  record->moves.splice(record->moves.begin(),
			       list, p);
	  record->bestMove = p;
	  break;
	}
      }
    }
  } // namespace checkmate
} // namespace osl

template <class State, class Table>
template <osl::Player P>
bool osl::checkmate::OracleProver<State,Table>::
proofWin(State& state, ProofOracleAttack oracle, 
	 Move& bestMove, int distance)
{
  if (! oracle.isValid())
    return false;
  check_assert(state.getTurn() == P);
#ifdef CHECKMATE_DEBUG
  {
    CheckTableAnalyzer analyzer;
    analyzer.proofTreeSize(oracle.guide, true);
  }
#endif
  this->state = &state;
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = distance;
    CheckTableUtil::allocateRecord(record, table, state.getHash(), root);
  }

  const bool visitedBeforeAttack = record->isVisited;
  attack<P>(record, oracle);
  record->isVisited = visitedBeforeAttack;
  if (isCheckmateSuccess(record->proofDisProof))
  {
    check_assert(record->hasBestMove());
    bestMove = record->bestMove->move;
    check_assert(bestMove && isValid(bestMove));
    check_assert(getPlayer(bestMove) == P);
    return true;
  }
  return false;
}

template <class State, class Table>
template <osl::Player P>
bool osl::checkmate::OracleProver<State,Table>::
proofLose(State& state, ProofOracleDefense oracle, int distance)
{
  if (! oracle.isValid())
    return false;
  check_assert(state.getTurn() == alt(P));
#ifdef CHECKMATE_DEBUG
  {
    CheckTableAnalyzer analyzer;
    analyzer.proofTreeSize(oracle.guide, false);
  }
#endif
  this->state = &state;
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    CheckHashRecord *root = table.root();
    root->distance = distance;
    CheckTableUtil::allocateRecord(record, table, state.getHash(), root);
  }

  const bool visitedBeforeDefense = record->isVisited;
  defense<P>(record, oracle);
  record->isVisited = visitedBeforeDefense;
  if (isCheckmateSuccess(record->proofDisProof))
    return true;

  return false;
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleProver<State,Table>::
attack(CheckHashRecord *record, ProofOracleAttack oracle)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("oracle attack ", record, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(record);
  check_assert(! record->isVisited);
  record->isVisited = true;
  if (isFinal(record->proofDisProof))
    return;
  ProofOracleDefense newOracle = oracle.expandOracle();
  if (! newOracle.isValid())
    return;

  const Position targetKingPosition
    =(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  /** 逃げる手になっていなかった場合 */
  if (state->hasEffectBy(P,targetKingPosition))
  {
    record->proofDisProof = NoEscape;
    return;
  }

  Move checkMove = oracle.oracle();
  setCapturePtype(checkMove, 
		  getPtype(state->getPieceOnBoard(getTo(checkMove))));
  if ((checkMove == MOVE_INVALID)
      || (! (*state).template isAlmostValidMove<false>(checkMove)))
    return;

  bool addOneMove = false;
  if (record->moves.empty())
  {
    record->moves.push_front(CheckMove(checkMove));
    record->bestMove = record->moves.begin();
    addOneMove = true;
  }
  else
  {
    for (CheckMoveList::iterator p=record->moves.begin(); 
	 p!=record->moves.end(); ++p)
    {
      if (p->move == checkMove)
      {
	record->bestMove = p;
	break;
      }
    }
    if (! record->hasBestMove())
      findAndSplice(record, record->noPromoteMoves, checkMove);
    if (! record->hasBestMove())
      findAndSplice(record, record->upwardMoves, checkMove);
    if (! record->hasBestMove()) // 合法な王手でなかった場合
      return;
  }

  if (! record->bestMove->record)
  {
    const HashKey& newKey 
      = state->getHash().newHashWithMove(checkMove);
    CheckTableUtil::allocateRecord(record->bestMove->record, table, newKey, record);
  }

  if (! record->bestMove->record->isVisited)
  {
    OracleProverDefense<P,OracleProver> 
      oracleProver(this, record->bestMove->record, newOracle);
    CheckMateRecorder::setNextMove(&*record->bestMove);
    ApplyMove<P>::doUndoMove(*state, checkMove,oracleProver);
    if (isCheckmateSuccess(record->bestMove->record->proofDisProof)
	&& (! isPawnDropFoul(record->bestMove->record->proofDisProof, checkMove)))
    {
      record->proofDisProof = CheckMate;
      return;
    }
  }
  if (addOneMove)
    record->moves.clear();	// TODO: CheckmateSearcher での再利用 pdp だけでも?
  record->bestMove = record->moves.end();
  return;
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleProver<State,Table>::
defense(CheckHashRecord *record, ProofOracleDefense oracle)
{
#ifndef NDEBUG
  CheckMateRecorder::Tracer tracer("oracle defense", record, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(record);
  check_assert(! record->isVisited);
  record->isVisited = true;

  if (isFinal(record->proofDisProof))
    return;

  const Position attackKingPosition=(*state).template getKingPosition<P>();
  const Position defenseKingPosition=(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  // 王手をかけたら自玉が取られる状態 or 王手になっていなかった場合
  if (state->hasEffectBy(alt(P),attackKingPosition)
      || (! state->hasEffectBy(P,defenseKingPosition)))
  {
    record->proofDisProof = NoCheckMate;
    return;
  }

  if (record->moves.empty())
  {
    const size_t moveSize
      = CheckMoveGenerator<P>::generateEscape
      (*state, record->moves, record->interposeMoves);
    if (moveSize == 0) 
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
    ProofOracleAttack newOracle = oracle.expandOracle(p->move);
    if (! newOracle.isValid())
      return;

    if (! p->record)
    {
      const HashKey& newKey 
	= state->getHash().newHashWithMove(p->move);
      CheckTableUtil::allocateRecord(p->record, table, newKey, record);
    }
    if (p->record->isVisited)
      return;
    
    OracleProverAttack<P,OracleProver> 
      oracleProver(this, p->record, newOracle);
    CheckMateRecorder::setNextMove(&*record->bestMove);
    ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(*state, p->move,oracleProver);
    if (! (p->record && isCheckmateSuccess(p->record->proofDisProof)))
    {
      p->record = 0;
      return;			// TODO: proof number を計算する
    }
  }
  if (! record->interposeMoves.empty())
  {
    record->solvedMoves.splice(record->solvedMoves.begin(), record->moves);
    record->moves.splice(record->moves.begin(), record->interposeMoves);
    goto examine_moves;
  }
  record->proofDisProof = CheckMate;
  return;
}

#endif /* _ORACLEPROVER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
