/* oracleAdjust.h
 */
#ifndef _ORACLEADUST_H
#define _ORACLEADUST_H

#include "osl/state/numEffectState.h"

namespace osl
{
  namespace checkmate
  {
    struct OracleAdjust
    {
      static const Move attack(const NumEffectState& state, Move check_move) 
      {
	assert(check_move.isValid());
	if (! check_move.isDrop())
	{
	  // capture
	  const Ptype existing = state.getPieceOnBoard(check_move.to()).ptype();
	  if (existing == KING)
	    return Move();
	  check_move.setCapturePtype(existing);

	  // from
	  if (state.getPieceOnBoard(check_move.from()).ptype() != check_move.oldPtype()
	      && Ptype_Table.hasLongMove(check_move.ptype())) {
	    Piece p;
	    switch (unpromote(check_move.ptype())) {
	    case ROOK:   p = state.effectPtype<ROOK>(check_move.player(), check_move.to()); 
	      break;
	    case BISHOP: p = state.effectPtype<BISHOP>(check_move.player(), check_move.to()); 
	      break;
	    case LANCE:  p = state.effectPtype<LANCE>(check_move.player(), check_move.to()); 
	      break;
	    default:
	      assert(0);
	    }
	    if (p.isPiece())
	      check_move.setFrom(p.position());
	  }
	}
	if (! state.isAlmostValidMove<false>(check_move))
	  return Move();
	return check_move;
      }
    };
  }
}


#endif /* _ORACLEADUST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
