/* quiescenceGenerator.cc
 */
#include "osl/search/quiescenceGenerator.h"
#include "osl/search/quiescenceGenerator.tcc"
#include "osl/eval/experimental/testEval.h"
#include "osl/eval/progressEval.h"

namespace osl
{
  namespace search
  {
    template class QuiescenceGenerator<BLACK, PieceEval>;
    template class QuiescenceGenerator<WHITE, PieceEval>;

    template void QuiescenceGenerator<BLACK, PieceEval>::capture<PAWN, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<LANCE, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<KNIGHT, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<SILVER, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<GOLD, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<BISHOP, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<ROOK, true>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<WHITE, PieceEval>::capture<PAWN, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<LANCE, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<KNIGHT, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<SILVER, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<GOLD, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<BISHOP, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<ROOK, true>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<BLACK, PieceEval>::capture<PAWN, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<LANCE, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<KNIGHT, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<SILVER, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<GOLD, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<BISHOP, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, PieceEval>::capture<ROOK, false>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<WHITE, PieceEval>::capture<PAWN, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<LANCE, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<KNIGHT, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<SILVER, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<GOLD, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<BISHOP, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, PieceEval>::capture<ROOK, false>(const NumEffectState&, MoveVector&, Piece);
    template class QuiescenceGenerator<BLACK, osl::eval::ProgressEval>;
    template class QuiescenceGenerator<WHITE, osl::eval::ProgressEval>;

    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<PAWN, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<LANCE, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<KNIGHT, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<SILVER, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<GOLD, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<BISHOP, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<ROOK, true>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<PAWN, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<LANCE, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<KNIGHT, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<SILVER, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<GOLD, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<BISHOP, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<ROOK, true>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<PAWN, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<LANCE, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<KNIGHT, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<SILVER, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<GOLD, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<BISHOP, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::ProgressEval>::capture<ROOK, false>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<PAWN, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<LANCE, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<KNIGHT, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<SILVER, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<GOLD, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<BISHOP, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::ProgressEval>::capture<ROOK, false>(const NumEffectState&, MoveVector&, Piece);

#ifdef USE_TEST_EVAL
    template class QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>;
    template class QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>;

    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<PAWN, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<LANCE, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<KNIGHT, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<SILVER, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<GOLD, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<BISHOP, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<ROOK, true>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<PAWN, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<LANCE, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<KNIGHT, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<SILVER, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<GOLD, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<BISHOP, true>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<ROOK, true>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<PAWN, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<LANCE, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<KNIGHT, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<SILVER, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<GOLD, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<BISHOP, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<BLACK, osl::eval::experimental::TestEval>::capture<ROOK, false>(const NumEffectState&, MoveVector&, Piece);

    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<PAWN, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<LANCE, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<KNIGHT, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<SILVER, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<GOLD, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<BISHOP, false>(const NumEffectState&, MoveVector&, Piece);
    template void QuiescenceGenerator<WHITE, osl::eval::experimental::TestEval>::capture<ROOK, false>(const NumEffectState&, MoveVector&, Piece);
#endif
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
