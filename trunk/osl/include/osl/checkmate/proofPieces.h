/* proofPieces.h
 */
#ifndef _PROOFPIECES_H
#define _PROOFPIECES_H

#include "osl/pieceStand.h"
#include "osl/simpleState.h"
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
	addMonopolizedPieces(state, attacker, result);
	return result;
      }
      static const PieceStand
      attack(Move move, PieceStand prev)
      {
	PieceStand result = prev;
	if (isOffBoard(getFrom(move)))
	{
	  result.add(getPtype(move));
	}
	else 
	{
	  const Ptype captured = getCapturePtype(move);
	  if (isPiece(captured))
	  {
	    const Ptype ptype = unpromote(captured);
	    if (result.get(ptype))
	      result.sub(ptype);
	  }
	}
	return result;
      }
      static const PieceStand
      defense(const CheckMoveList& moves, const SimpleState& state);
      static 
      void addMonopolizedPieces(const SimpleState& state, Player attacker,
				PieceStand& out)
      {
	for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
	{
	  const Ptype ptype = PieceStand::order[i];
	  if ((! state.hasPieceInStand(alt(attacker), ptype))
	      && (state.hasPieceInStand(attacker, ptype)))
	  {
	    const int max 
	      = ptypeTable.getIndexLimit(ptype) - ptypeTable.getIndexMin(ptype);
	    assert(max >= 0);
	    if (static_cast<int>(out.get(ptype)) != max)
	      out.add(ptype);
	  }
	}
      }
    };
  
  } // namespace checkmate
} // osl

#endif /* _PROOFPIECES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
