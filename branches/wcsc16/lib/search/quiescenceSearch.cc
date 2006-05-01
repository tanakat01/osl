#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/search/quiescenceWindow.tcc"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/move_order/captureEstimation.h"
#include "osl/move_order/cheapPtype.h"
#include "osl/eval/progressEval.h"
#ifdef USE_EACH_PLAYER_PROGRESS_PLAYER
#  include "osl/eval/eachPlayerAttackDefense.h"
#endif
#include <algorithm>

namespace osl
{
  template class search::QuiescenceSearch<eval::PieceEval>;
  template class search::QuiescenceSearch<eval::ProgressEval>;
#ifdef USE_EACH_PLAYER_PROGRESS_PLAYER
  template class search::QuiescenceSearch<eval::EachPlayerAttackDefense>;
#endif

  template int search::QuiescenceSearch<eval::PieceEval>::searchProbCut<BLACK>(int, int, eval::PieceEval const&, Move);
  template int search::QuiescenceSearch<eval::PieceEval>::searchProbCut<WHITE>(int, int, eval::PieceEval const&, Move);
  template int search::QuiescenceSearch<eval::ProgressEval>::searchProbCut<BLACK>(int, int, eval::ProgressEval const&, Move);
  template int search::QuiescenceSearch<eval::ProgressEval>::searchProbCut<WHITE>(int, int, eval::ProgressEval const&, Move);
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
