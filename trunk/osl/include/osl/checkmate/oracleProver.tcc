/* oracleProver.h
 */
#ifndef _ORACLEPROVER_TCC
#define _ORACLEPROVER_TCC

#include "osl/checkmate/checkHashTable.h"
#include "osl/checkmate/checkMoveGenerator.h"
#include "osl/applyMove.h"

// 詰があるはずの depth first search なので loop 対策はしなくて良いと
// 信じているが，きちんと考えていない．

// capture の有無くらい違っても良いと思う

// 不変条件: parent->record != 0 の時は子供ノードの手生成が終了していること
namespace osl
{
  namespace checkmate
  {
    template <Player P, class State>
    bool OracleProver<P,State>::proofWin(State& state, ProofOracleAttack oracle, 
					 Move& bestMove)
    {
      if (! oracle.isValid())
	return false;
      assert(state.getTurn() == P);
      this->state = &state;
      CheckHashRecord *record = 0;
      attack(record, oracle);
      if (record && isCheckmateSuccess(record->proofDisProof))
      {
	if (record->hasBestMove())
	{
	  bestMove = record->bestMove->move;
	  assert(bestMove);
	  assert(isValid(bestMove));
	  assert(getPlayer(bestMove) == P);
	  return true;
	}
	// 詰みだけど record->bestMove がないというのはどんな時?
	// 念のため不詰扱い
	return false;
      }
      return false;
    }

    template <Player P, class State>
    bool OracleProver<P,State>::proofLose(State& state, ProofOracleDefense oracle)
    {
      if (! oracle.isValid())
	return false;
      assert(state.getTurn() == alt(P));
      this->state = &state;
      CheckHashRecord *record = 0;

      defense(record, oracle);
      if (record && isCheckmateSuccess(record->proofDisProof))
      {
	return true;
      }
      return false;
    }

    /**
     * OracleProver::defense を呼ぶhelper
     */
    template <Player P, class State>
    struct OracleProverDefense
    {
      OracleProver<P,State> *prover;
      CheckHashRecord *& record;
      ProofOracleDefense oracle;
      OracleProverDefense(OracleProver<P,State> *p, 
			  CheckHashRecord *&r, ProofOracleDefense o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	prover->defense(record, oracle);
      }
    };

    template <Player P, class State>
    void OracleProver<P,State>::attack(CheckHashRecord *& record, 
				       ProofOracleAttack oracle)
    {
      assert(oracle.isValid());
      if (! record)
      {
	record = table.allocate(state->getHash());
	if (! record)
	  return;
      }
      if (isFinal(record->proofDisProof))
	return;

      const Position targetKingPosition
	=(*state).template getKingPosition<PlayerTraits<P>::opponent>();
      /** 逃げる手になっていなかった場合 */
      if (state->hasEffectBy(P,targetKingPosition))
      {
	record->proofDisProof = NoEscape;
	return;
      }

      const Move checkMove = oracle.oracle();
      if ((checkMove == MOVE_INVALID)
	  || (! (*state).template isAlmostValidMove<false>(checkMove)))
      {
	record = 0;
	return;
      }

      if (record->moves.empty())
      {
	record->moves.push_front(CheckMove(checkMove));
	record->bestMove = record->moves.begin();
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
	{
	  for (CheckMoveList::iterator p=record->noPromoteMoves.begin(); 
	       p!=record->noPromoteMoves.end(); ++p)
	  {
	    if (p->move == checkMove)
	    {
	      record->moves.splice(record->moves.begin(),
				   record->noPromoteMoves, p);
	      record->bestMove = p;
	      break;
	    }
	  }
	}
	if (! record->hasBestMove())
	{
	  record = 0;		// 合法な王手でなかった場合
	  return;
	}
      }
      ProofOracleDefense newOracle = oracle.expandOracle();
      OracleProverDefense<P,State> 
	oracleProver(this, record->bestMove->record, newOracle);
      ApplyMove<P>::doUndoMove(*state, checkMove,oracleProver);
      if (record->bestMove->record
	  && isCheckmateSuccess(record->bestMove->record->proofDisProof)
	  && (! isPawnDropFoul(record->bestMove->record->proofDisProof, checkMove)))
      {
	// oracle の attack で詰んだ時に正解の手だけを残しておくことは
	// 通常は効果的だが，あとで詰将棋を呼んだ時にGHIの問題があるかもしれない
	// が良く分からない
	record->proofDisProof = CheckMate;
	return;
      }

      record->moves.clear();	// CheckmateSearcher で改めて手生成をする
      record->bestMove = record->moves.end();
      record = 0;
      return;
    }

    /**
     * OracleProver::attack を呼ぶhelper
     */
    template <Player P, class State>
    struct OracleProverAttack
    {
      OracleProver<P,State> *prover;
      CheckHashRecord *& record;
      ProofOracleAttack oracle;
      OracleProverAttack(OracleProver<P,State> *p, 
			 CheckHashRecord *&r, ProofOracleAttack o)
	: prover(p), record(r), oracle(o)
      {
      }
      void operator()(Position)
      {
	prover->attack(record, oracle);
      }
    };

    template <Player P, class State>
    void OracleProver<P,State>::defense(CheckHashRecord *& record,
					ProofOracleDefense oracle)
    {
      if (! record)
      {
	record = table.allocate(state->getHash());
	if (! record)
	  return;
      }
      if (isFinal(record->proofDisProof))
	return;

      const Position attackKingPosition=(*state).template getKingPosition<P>();
      const Position defenseKingPosition=(*state).template getKingPosition<PlayerTraits<P>::opponent>();
      // 王手をかけたら自玉が取られる状態 or 王手になっていなかった場合
      if (state->hasEffectBy(alt(P),attackKingPosition)
	  || (! state->hasEffectBy(P,defenseKingPosition)))
      {
	record = 0;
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
      if (! oracle.isValid())
      {
	record = 0;
	return;
      }
      record->proofDisProof = makeProofDisProof(record->moves.size(), 1);
    examine_moves:
      for (CheckMoveList::iterator p=record->moves.begin(); 
	   p!=record->moves.end(); ++p)
      {
	ProofOracleAttack newOracle = oracle.expandOracle(p->move);
	if (! newOracle.isValid())
	  return;
	OracleProverAttack<P,State> 
	  oracleProver(this, p->record, newOracle);
	ApplyMove<PlayerTraits<P>::opponent>::doUndoMove(*state, p->move,oracleProver);
	if (! (p->record && isCheckmateSuccess(p->record->proofDisProof)))
	{
	  p->record = 0;
	  return;			// TODO: proof number を減らしておく
	}
      }
      if (! record->interposeMoves.empty())
      {
	std::copy(record->interposeMoves.begin(), record->interposeMoves.end(),
		  std::back_inserter(record->moves));
	record->interposeMoves.clear();
	goto examine_moves;
      }
      record->proofDisProof = CheckMate;
      return;
    }
  } // namespace checkmate
} // namespace osl

#endif /* _ORACLEPROVER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
