#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/compositEval.h"
#include <boost/scoped_ptr.hpp>
#include <fstream>
#include <iostream>

namespace osl
{
  template class search::QuiescenceSearch<HashEffectState,PieceEval,DualCheckMateSearcher<HashEffectState> >;
  template class search::QuiescenceSearch<HashEffectState,CompositEval,DualCheckMateSearcher<HashEffectState> >;
#ifdef __APPLE__
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::PieceEval, osl::checkmate::DualCheckMateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)0>(int, int, int, osl::PieceEval, osl::Move);
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::PieceEval, osl::checkmate::DualCheckMateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)-1>(int, int, int, osl::PieceEval, osl::Move);
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::CompositEval, osl::checkmate::DualCheckMateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)0>(int, int, int, osl::CompositEval, osl::Move);
  template int osl::search::QuiescenceSearch<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::CompositEval, osl::checkmate::DualCheckMateSearcher<osl::HashState<osl::NumSimpleEffect<osl::PawnMaskState> >, osl::checkmate::DominanceTable, osl::checkmate::LibertyEstimator, osl::checkmate::PieceCost> >::search<(osl::Player)-1>(int, int, int, osl::CompositEval, osl::Move);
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
  std::sort(moves.begin(), moves.end(), MovePtypeLessThan());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
