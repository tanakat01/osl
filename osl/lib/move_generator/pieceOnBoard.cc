#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/pieceOnBoard.tcc"
#include "osl/move_action/store.h"
#include "osl/state/simpleState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template void PieceOnBoard<BLACK>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<WHITE>  ::generate(const SimpleState&,Piece,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
