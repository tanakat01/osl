#include "osl/trace.h"
OSL_TRACE;

#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/move_order/captureEstimation.h"
#include "osl/move_order/cheapPtype.h"
#include "osl/compositEval.h"
#include <boost/scoped_ptr.hpp>
#include <algorithm>
#include <fstream>
#include <iostream>

namespace osl
{
  template class search::QuiescenceSearch<HashEffectState,PieceEval,DualCheckmateSearcher<HashEffectState> >;
  template class search::QuiescenceSearch<HashEffectState,CompositEval,DualCheckmateSearcher<HashEffectState> >;
#ifdef __APPLE__
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::PieceEval, osl::checkmate::DualCheckmateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)0>(int, int, osl::PieceEval, osl::Move);
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::PieceEval, osl::checkmate::DualCheckmateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)-1>(int, int, osl::PieceEval, osl::Move);
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::CompositEval, osl::checkmate::DualCheckmateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)0>(int, int, osl::CompositEval, osl::Move);
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::CompositEval, osl::checkmate::DualCheckmateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)-1>(int, int, osl::CompositEval, osl::Move);
#endif
}

namespace 
{
  boost::scoped_ptr<std::ofstream> os;
} // anonymous namespace

void osl::search::QSearchLog::
init(const char *filename)
{
  os.reset(new std::ofstream(filename));
}

void osl::search::QSearchLog::
close()
{
  os.reset();
}

void osl::search::QSearchLog::
pushMove(int depth, Move move)
{
  if (os)
    *os << std::string(1+std::max(0,QSearchTraits::MaxDepth-depth), '*') << move << "\n";
}

void osl::search::QSearchLog::
node(int depth, int alpha, int beta, int result)
{
  if (os)
    *os << std::string(1+std::max(0,QSearchTraits::MaxDepth-depth), '*')
	<< alpha << " " << beta << " => " << result << "\n";
};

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
	const Position from_l = getFrom(l);
	if (from_l == from)
	  return true;
	const Position from_r = getFrom(r);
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
