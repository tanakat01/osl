/* oracleProver.tcc
 */
#ifndef _ORACLEPROVER_TCC
#define _ORACLEPROVER_TCC

#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/checkmate/checkmateRecorder.h"
#include "osl/checkmate/proofPieces.h"
#include "osl/applyMoveWithPath.h"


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
  this->state = &state;
  CheckmateRecorder::setState(&state);
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    const PieceStand white_stand(WHITE, state);
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocate(record, table, state.getHash(), 
			     white_stand, path, root);
  }
  if (! isFinal(record->proofDisproof())
      && (! record->findLoop(path, table.getTwinTable())))
  {
    const bool visitedBeforeAttack = record->isVisited;
    CheckmateRecorder::setNextMove(0);
    record->isVisited = false;
    attack<P>(record, oracle);
    record->isVisited = visitedBeforeAttack;
  }
  if (isCheckmateSuccess(record->proofDisproof()))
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
  this->state = &state;
  CheckmateRecorder::setState(&state);
  CheckHashRecord *record = table.find(state.getHash());
  if (! record)
  {
    const PieceStand white_stand(WHITE, state);
    CheckHashRecord *root = table.root();
    root->distance = path.getDepth()-1;
    CheckTableUtil::allocate(record, table, state.getHash(), white_stand,
			     path, root);
  }
  if (record->findLoop(path, table.getTwinTable()))
    return false;
  if (! isFinal(record->proofDisproof()))
  {
    const bool visitedBeforeDefense = record->isVisited;
    CheckmateRecorder::setNextMove(0);
    record->isVisited = false;
    defense<P>(record, oracle);
    record->isVisited = visitedBeforeDefense;
  }
  if (isPawnDropFoul(record->proofDisproof(), lastMove))
    return false;
  return isCheckmateSuccess(record->proofDisproof());
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleProver<State,Table>::
attack(CheckHashRecord *record, ProofOracleAttack<P> oracle)
{
#ifndef NDEBUG
  CheckmateRecorder::Tracer tracer("oracle attack ", record, 
				   state->getHash(), path, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(state->getTurn() == P);
  check_assert(record);
  check_assert(! isFinal(record->proofDisproof()));
  check_assert(! record->findLoop(path, table.getTwinTable()));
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
  unsigned int best_move_proof = 1;
  unsigned int best_move_disproof = 1;
  if (! record->hasBestMove()) // 合法な王手でなかった場合など
    goto failure_end;

  check_assert(record->hasBestMove()
	       && (record->getBestMove()->move == checkMove));
  if (! record->getBestMove()->record)
  {
    CheckTableUtil::allocateNext(checkMove, record->getBestMove()->record, 
				 table, state->getHash(), path, record);
  }

  if ((! record->getBestMove()->record->isVisited)
      && (! record->getBestMove()->findLoop(path, table.getTwinTable())))
  {
    const ProofDisproof& pdp = record->getBestMove()->record->proofDisproof();
    if (! isFinal(pdp))
    {
      OracleProverDefense<P,OracleProver> 
	oracleProver(this, record->getBestMove()->record, newOracle);
      CheckmateRecorder::setNextMove(&*record->getBestMove());
      ApplyMoveWithPath<P>::doUndoMove(*state, path, checkMove, oracleProver);
    }
    if (isCheckmateSuccess(pdp) && (! isPawnDropFoul(pdp, checkMove)))
    {
      if (! isCheckmateSuccess(record->proofDisproof())) 
      {
	check_assert(record->bestMove->record->hasProofPieces());
	record->setProofPiecesAttack(P);
	record->propagateCheckmate<P>(Checkmate);
      }
      return;
    }
    if (! isFinal(pdp))
    {
      // 打歩詰か不詰は除く
      best_move_proof = getProof(pdp);
      best_move_disproof = getDisproof(pdp);
    }
  }
  record->bestMove = 0;
failure_end:
  if (record->moves.empty())
  {
    record->setDisproofPieces(DisproofPieces::leaf(*state, alt(P), 
						   record->stand(alt(P))));
    record->template propagateNoCheckmate<P>(NoCheckmate);
  }
  else
  {
    check_assert(best_move_proof < PROOF_LIMIT);
    check_assert(best_move_disproof < DISPROOF_LIMIT);
    record->setProofDisproof(std::max(getProof(record->proofDisproof()),
				      best_move_proof/4), 
			     std::max((size_t)getDisproof(record->proofDisproof()),
				      best_move_disproof + record->moves.size()));
  }
  return;
}

template <class State, class Table>
template <osl::Player P>
void osl::checkmate::OracleProver<State,Table>::
defense(CheckHashRecord *record, ProofOracleDefense<P> oracle)
{
#ifndef NDEBUG
  CheckmateRecorder::Tracer tracer("oracle defense", record, 
				   state->getHash(), path, 0, 0);
#endif
  check_assert(oracle.isValid());
  check_assert(record);
  check_assert(! record->findLoop(path, table.getTwinTable()));
  check_assert(! isFinal(record->proofDisproof()));
  check_assert(! record->isVisited);
  record->isVisited = true;
#ifndef NDEBUG
  const Position attackKingPosition=(*state).template getKingPosition<P>();
  const Position defenseKingPosition=(*state).template getKingPosition<PlayerTraits<P>::opponent>();
  // 王手をかけたら自玉が取られる状態 or 王手になっていなかった場合
  // 今はないはず
  check_assert((! state->hasEffectBy(alt(P),attackKingPosition))
	       && state->hasEffectBy(P,defenseKingPosition));
#endif
  if (record->needMoveGeneration())
  {
    CheckMoveGenerator<P>::generateEscape(*state, record->moves);
    if (record->moves.empty()) 
    {
      record->setProofPieces(ProofPieces::leaf(*state, P, record->stand(P)));
      record->template propagateCheckmate<P>(NoEscape);
      return;
    }
    record->setProofDisproof(record->moves.size(), 1);
  }
examine_moves:
  int proved = 0;		// このループで証明が判明した数
  unsigned int sum_proof = 0;	// 証明失敗があったかどうかにも使う
  unsigned int min_disproof = DISPROOF_LIMIT;
  for (CheckMoveList::iterator p=record->moves.begin(); 
       p!=record->moves.end(); ++p)
  {
    check_assert(getPlayer(p->move) == alt(P));
    if (! record->filter.isTarget(p->flags)) // 中合など
      continue;
    if (! p->record)
    {
      CheckTableUtil::allocateNext(p->move, p->record, table, 
				   state->getHash(), path, record);
    }
    if (p->record->isVisited)
    {
      record->bestMove = &*p;
      record->setLoopDetection(path, *p, p->record);
      return;
    }
    if (const TwinEntry *loop = p->findLoop(path, table.getTwinTable()))
    {
      record->bestMove = &*p;
      record->template setLoopDetectionTryMerge<P>(path, *p, loop->loopTo);
      return;
    }
    const ProofDisproof& pdp = p->record->proofDisproof();
    if (! isFinal(pdp))
    {
      ProofOracleAttack<P> newOracle = oracle.expandOracle(p->move);
      if (! newOracle.isValid())
	return;
      OracleProverAttack<P,OracleProver> 
	oracleProver(this, p->record, newOracle);
      CheckmateRecorder::setNextMove(&*p);
      ApplyMoveWithPath<PlayerTraits<P>::opponent>::
	doUndoMove(*state, path, p->move, oracleProver);
    }
    if (! isCheckmateSuccess(pdp))
    {
      record->bestMove = &*p;
      if (isCheckmateFail(pdp))
      {
	assert(pdp != LoopDetection);
	record->setDisproofPiecesDefense(alt(P));
	record->template propagateNoCheckmate<P>(pdp);
	return;
      }
      if (const TwinEntry *loop = p->findLoop(path, table.getTwinTable()))
      {
	record->bestMove = &*p;
	record->template setLoopDetectionTryMerge<P>(path, *p, loop->loopTo);
	return;
      }
      sum_proof += getProof(pdp);
      min_disproof = std::min(min_disproof, getDisproof(pdp));
      continue;
    }
    ++proved;
    record->addToSolvedInDefense(*p, p->record->proofDisproof());
  }
  if (sum_proof && (proved == 0))
  {
    CheckmateRecorder::setLeaveReason("no checkmate found");
    assert(min_disproof < DISPROOF_LIMIT);
    assert(sum_proof < PROOF_LIMIT);
    record->setProofDisproof(std::max(getProof(record->proofDisproof()), sum_proof),
			     std::max(getDisproof(record->proofDisproof()), min_disproof));
    return;
  }
  if (sum_proof)
    goto examine_moves;
  if (! record->filter.isTarget(MoveFlags::BlockingBySacrifice))
  {
    record->filter.addTarget(MoveFlags::BlockingBySacrifice);
    goto examine_moves;
  }
  if (! record->filter.isTarget(MoveFlags::Upward))
  {
    record->filter.addTarget(MoveFlags::Upward);
    record->useMaxInsteadOfSum = true;
    goto examine_moves;
  }

  record->setProofPieces(ProofPieces::defense(record->moves, *state,
					      record->stand(P)));
  record->template propagateCheckmate<P>(record->bestResultInSolved);
  check_assert(isCheckmateSuccess(record->proofDisproof()));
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
