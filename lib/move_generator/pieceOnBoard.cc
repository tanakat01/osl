#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/pieceOnBoard.tcc"
#include "osl/move_action/store.h"
#include "osl/state/simpleState.h"

namespace osl
{
  namespace move_generator
  {
    // explicit template instantiation
    template void PieceOnBoardType<BLACK,PAWN>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,LANCE> ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,KNIGHT>::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,SILVER>::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,GOLD>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,BISHOP>::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,ROOK>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<BLACK,KING>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,PAWN>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,LANCE> ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,KNIGHT>::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,SILVER>::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,GOLD>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,BISHOP>::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,ROOK>  ::generate(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoardType<WHITE,KING>  ::generate(const SimpleState&,Piece,move_action::Store&);

    template void PieceOnBoard<BLACK>  ::generateSlow(const SimpleState&,Piece,move_action::Store&);
    template void PieceOnBoard<WHITE>  ::generateSlow(const SimpleState&,Piece,move_action::Store&);
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
