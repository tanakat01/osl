#ifndef _GENERATE_DROP_AROUND_KING8_H
#define _GENERATE_DROP_AROUND_KING8_H
#include "osl/move_generator/pieceOnBoard.h"
//#include "osl/state/simpleState.h"
namespace osl
{
  namespace move_generator
  {
    template <Player P>
    struct DropAroundKing8
    {
      template <class Action>
      static void generate(const SimpleState& state, Action& action)
      {
	PieceOnBoardType<P, KING>::template
 	  generate<Action>(state, state.getKingPiece<P>(), action);
      }
      
    };
  }
} // namespace osl

#endif /* _GENERATE_DROP_AROUND_KING8
_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
