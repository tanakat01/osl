/* proofPieces.h
 */
#ifndef _PROOFPIECES_H
#define _PROOFPIECES_H

#include "osl/checkmate/proofPiecesUtil.h"
namespace osl
{
  namespace checkmate
  {
    class CheckMoveList;
    struct ProofPieces
    {
      static const PieceStand leaf(const SimpleState& state, Player attacker)
      {
	assert(state.getTurn() != attacker);
	PieceStand result;
	// TODO: 本当は blockable effect 以外は調整不要
	ProofPiecesUtil::addMonopolizedPieces(state, attacker, result);
	return result;
      }
      static const PieceStand
      attack(Move move, PieceStand prev)
      {
	PieceStand result = prev;
	if (isOffBoard(getFrom(move)))
	{
	  result.tryAdd(getPtype(move));
	}
	else 
	{
	  const Ptype captured = getCapturePtype(move);
	  if (isPiece(captured))
	  {
	    const Ptype ptype = unpromote(captured);
	    result.trySub(ptype);
	  }
	}
	return result;
      }
      static const PieceStand
      defense(const CheckMoveList& moves, const SimpleState& state);
    };
  
  } // namespace checkmate
} // osl

#endif /* _PROOFPIECES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
