#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/search/quiescenceWindow.tcc"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/move_order/captureEstimation.h"
#include "osl/move_order/cheapPtype.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/eachPlayerProgressEval.h"
#include <algorithm>

namespace osl
{
  namespace search
  {
    template class QuiescenceSearch<eval::PieceEval>;
    template class QuiescenceSearch<eval::PiecePairPieceEval>;
    template class QuiescenceSearch<eval::ProgressEval>;
    template class QuiescenceSearch<eval::EachPlayerProgressEval>;

    template class QuiescenceWindow<NullWindow,eval::PieceEval>;
    template class QuiescenceWindow<NullWindow,eval::PiecePairPieceEval>;
    template class QuiescenceWindow<NullWindow,eval::ProgressEval>;
    template class QuiescenceWindow<NullWindow,eval::EachPlayerProgressEval>;
  }
}

void osl::search::SortCaptureMoves::sortByMovingPiece(MoveVector& moves)
{
  std::sort(moves.begin(), moves.end(), move_order::CheapPtype());
}

namespace osl
{
  namespace search
  {
    struct OrderSpecifiedPiece
    {
      Position from;
      explicit OrderSpecifiedPiece(Position f) : from(f)
      {
      }
      bool operator()(Move l, Move r) const
      {
	const Position from_l = l.from();
	if (from_l == from)
	  return true;
	const Position from_r = r.from();
	if (from_r == from)
	  return false;

	return move_order::CheapPtype()(l, r);
      }
    };
  } // anonymous namespace
} // namespace osl

void osl::search::SortCaptureMoves::
sortBySpecifiedPiece(MoveVector& moves, Position from)
{
  std::sort(moves.begin(), moves.end(), OrderSpecifiedPiece(from));
}

void osl::search::SortCaptureMoves::
sortByTakeBack(const NumEffectState& state, MoveVector& moves)
{
  std::sort(moves.begin(), moves.end(), 
	    move_order::CaptureEstimation(state));
}



// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
