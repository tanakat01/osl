/* silver.h
 */
#ifndef _SILVER_H
#define _SILVER_H

#include "osl/category/categoryEnv.h"
namespace osl
{
  namespace category
  {
    /**
     * ³äÂÇ¤Á
     */
    struct StabInTheBack
    {
      static const bool hasGenerator = false;
      static const bool useTableProbability = false;
      static size_t minimumProb() { return 274; } // 0.149371
      static size_t fixedProb() { return 274; }
      static const char *getName() const { return "StabInTheBack"; }
      static bool isEffective(const CategoryEnv& env) { return true; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	CategoryEnv::state_t& state = env.state();
	const Player P = getPlayer(move);
	const Piece backL = 
	  state.getPieceAt(directionTable.nextPosition((P, getTo(move), DL)));
	const Piece backR = 
	  state.getPieceAt(directionTable.nextPosition((P, getTo(move), DR)));
	return (getPtype(move) == SILVER)
	  && (getFrom(move) == OFFBOARD)
	  && isPiece(backR)
	  && (getOwner(backR) == alt(P))
	  && isPiece(backL)
	  && (getOwner(backL) == alt(P))
	  && ((getPtype(backL) == GOLD)
	      || (getPtype(backL) == ROOK))
	  && ((getPtype(backR) == GOLD)
	      || (getPtype(backR) == ROOK))
	  && (! state.hasEffectBy(alt(P), getTo(move)));
      }
    };
  } // namespace category
} // namespace osl


#endif /* _SILVER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
