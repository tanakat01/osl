#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/pieceOnBoard.tcc"
#include "osl/move_action/store.h"
#include "osl/simpleState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template class PieceOnBoard<SimpleState, move_action::Store>;
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,PAWN>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,LANCE>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,KNIGHT>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,SILVER>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,GOLD>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,BISHOP>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,ROOK>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<BLACK,KING>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,PAWN>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,LANCE>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,KNIGHT>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,SILVER>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,GOLD>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,BISHOP>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,ROOK>(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<SimpleState, move_action::Store>::generateMoves<WHITE,KING>(const SimpleState&,Piece,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
