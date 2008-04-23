#include "osl/record/opening/openingBook.h"
#include "osl/record/csa.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/eval/pieceEval.h"
#include "osl/stl/vector.h"
#include "osl/misc/math.h"
#include "osl/search/fixedEval.h"

using namespace osl::record::opening;

#include <boost/progress.hpp>
#include <boost/format.hpp>
#include <iostream>
#include <deque>

int qsearch(const osl::state::SimpleState &s, const osl::Move& lastMove)
{
  typedef osl::search::QuiescenceSearch<osl::eval::PieceEval> qsearch_t;

  // TODO include/osl/search/fixedEval.h 

  osl::state::HashEffectState state(s);
  osl::search::SimpleHashTable table(100000, -16, false);
  osl::search::SearchStateCore::checkmate_t checkmate_searcher;
  osl::search::SearchStateCore core(state, checkmate_searcher);
  qsearch_t qs(core, table);
  osl::eval::PieceEval ev(state);
  const int eval = qs.search(state.getTurn(), ev, lastMove);
  // const osl::Player player = lastMove.player();
  // if (osl::search::FixedEval::isWinValue(player, eval))
  //   return -1;
  if (eval > 2000 || eval < -2000)
    return -1;
  return eval;
}

void showStatistics(const std::deque<int>& src)
{
  double sum, mean, var, dev, skew, kurt;
  osl::misc::computeStats(src.begin(), src.end(), sum, mean, var, dev, skew, kurt);

  std::cout << boost::format(" total: %g\n")  % src.size()
            << boost::format(" mean:  %g\n") % mean
            << boost::format(" dev:   %g\n")  % dev;
}

int main(int argc, char **argv)
{
  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " FILENAME" << std::endl;
    return 1;
  }

  WeightedBook book(argv[1]);
  bool states[book.getTotalState()];
  memset(states, 0, sizeof(bool) * book.getTotalState());
  boost::progress_display progress(book.getTotalState());

  typedef std::pair<int, int> state_depth_t;
  osl::stl::vector<state_depth_t> stateToVisit;
  stateToVisit.push_back(state_depth_t(book.getStartState(), 0));

  typedef std::pair<int, int> eval_depth_t;
  std::deque<eval_depth_t> evals;
  long finishing_games = 0;

  while (!stateToVisit.empty())
  {
    const state_depth_t state_depth = stateToVisit.back();
    const int stateIndex = state_depth.first;
    const int depth      = state_depth.second;
    stateToVisit.pop_back();
    states[stateIndex] = true;
    ++progress;

    const osl::state::SimpleState state = book.getBoard(stateIndex);
    const osl::stl::vector<WMove> moves = book.getMoves(stateIndex);
    if (moves.empty())
    {
      const int value = qsearch(state, osl::Move::PASS(alt(state.getTurn())));
      if (value>=0)
        evals.push_back(eval_depth_t(value, depth));
      else
        ++finishing_games;

      continue;
    }
    for (osl::stl::vector<WMove>::const_iterator each = moves.begin();
         each != moves.end(); ++each)
    {
      const int nextIndex = each->getStateIndex();
      if (! states[nextIndex])
	stateToVisit.push_back(state_depth_t(nextIndex, depth+1));
    } // each wmove
  } // while

  std::cout << "FU=128 points\n";
  std::cout << 
    boost::format("#states: %d (+ %d finishing games)\n") % evals.size() % finishing_games;
  {
    std::cout << "Eval\n";
    std::deque<int> tmp;
    for (std::deque<eval_depth_t>::const_iterator each = evals.begin();
         each != evals.end(); ++each)
      tmp.push_back(each->first);
    showStatistics(tmp);
  }
  {
    std::cout << "Depth\n";
    std::deque<int> tmp;
    for (std::deque<eval_depth_t>::const_iterator each = evals.begin();
         each != evals.end(); ++each)
      tmp.push_back(each->second);
    showStatistics(tmp);
  }
}

