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
      static const PieceStand leaf(const SimpleState& state, Player attacker,
				   const PieceStand max)
      {
	assert(state.getTurn() != attacker);
	PieceStand result;
	// TODO: 本当は blockable effect 以外は調整不要
	ProofPiecesUtil::addMonopolizedPieces(state, attacker, max, result);
	return result;
      }
      static const PieceStand
      attack(const PieceStand prev, Move move, const PieceStand max)
      {
	PieceStand result = prev;
	if (isOffBoard(getFrom(move)))
	{
	  const Ptype ptype = getPtype(move);
	  if (result.get(ptype) < max.get(ptype))
	    result.add(ptype);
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
      defense(const CheckMoveList& moves, const SimpleState& state,
	      PieceStand max);
    };
  
  } // namespace checkmate
} // osl

#endif /* _PROOFPIECES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
