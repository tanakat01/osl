/* unblockableCheck.h
 */
#ifndef _UNBLOCKABLECHECK_H
#define _UNBLOCKABLECHECK_H

#include "osl/numEffectState.h"
namespace osl
{
  namespace utility
  {

    struct UnblockableCheck
    {
      /**
       * target の王に合駒可能でない王手がかかっているかどうか.
       * - 両王手 => 真
       * - unblockable な利きだけ => 真
       * - blockable な利きだけ => 偽
       * - 王手でない => 偽
       */
      static bool isMember(Player target, const NumEffectState& state)
      {
	const Position king_position = state.getKingPosition(target);
	Piece attacker_piece;
	if (state.hasEffectBy(alt(target), king_position, attacker_piece))
	{
	  if (attacker_piece == PIECE_EMPTY)
	    return true;	// multiple pieces

	  // sigle check
	  const Position from = getPosition(attacker_piece);
	  const EffectContent effect
	    = ptypeTable.getEffect(getPtypeO(attacker_piece), 
				   from, king_position);
	  return hasUnblockableEffect(effect);
	}
	// no check
	return false;
      }
    };
    
  } // namespace utility
} // namespace osl

#endif /* _UNBLOCKABLECHECK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
