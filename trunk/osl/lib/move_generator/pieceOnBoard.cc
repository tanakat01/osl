#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/pieceOnBoard.tcc"
#include "osl/move_action/store.h"
#include "osl/bitSimpleState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template class PieceOnBoard<BitSimpleState, move_action::Store>;
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,PAWN>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,LANCE>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,KNIGHT>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,SILVER>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,GOLD>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,BISHOP>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,ROOK>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<BLACK,KING>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,PAWN>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,LANCE>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,KNIGHT>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,SILVER>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,GOLD>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,BISHOP>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,ROOK>(const BitSimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<BitSimpleState, move_action::Store>::generateMoves<WHITE,KING>(const BitSimpleState&,Piece,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
