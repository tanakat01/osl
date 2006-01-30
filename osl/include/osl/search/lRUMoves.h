/* lRUMoves.h
 */
#ifndef OSL_SEARCH_LRUMOVES_H
#define OSL_SEARCH_LRUMOVES_H

#include "osl/move.h"
#include "osl/misc/carray.h"

namespace osl
{
  namespace search
  {
    struct LRUMoves
    {
      typedef CArray<Move, 2> moves_t;
      moves_t moves;
      void clear()
      {
	moves.fill(Move::INVALID());
      }
      void setMove(Move best_move)
      {
	if (best_move.isNormal() && moves[0] != best_move)
	{
	  moves[1] = moves[0];
	  moves[0] = best_move;
	}
      }
      const Move operator[](size_t i) const
      {
	return moves[i];
      }
      static size_t capacity() { return moves_t::capacity(); }
    };
  }
} // namespace osl

#endif /* OSL_SEARCH_LRUMOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
