#include "osl/record/opening/openingBook.h"
#include "osl/record/csa.h"
#include "osl/search/quiescenceSearch.h"
#include "osl/search/quiescenceSearch.tcc"
#include "osl/eval/pieceEval.h"
#include "osl/stl/vector.h"

#include "osl/game_playing/alphaBetaPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/eval/progressEval.h"

using namespace osl::record::opening;

#include <boost/progress.hpp>
#include <boost/format.hpp>
#include <iostream>
#include <deque>
#include <numeric>
#include <cmath>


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
  return qs.search(state.getTurn(), ev, lastMove);
}

int qsearch2(osl::game_playing::AlphaBeta2Player& player, const osl::state::SimpleState& s)
{

  osl::game_playing::GameState state(s);
  osl::Move best_move = player.searchWithSecondsForThisMove(state, 10).move;

  // const std::string best_move_str = osl::record::csa::show(best_move);
  // sprintf(move, "%s", best_move_str.c_str());

  const osl::SimpleHashTable *table = player.table();
  const osl::HashKey& key = state.state().getHash();
  const osl::SimpleHashRecord *record = table->find(key);
  const int value = record ? record->lowerBound() : 0;
  return value;
}

double average(const std::deque<int>& src)
{
  const long total = std::accumulate(src.begin(), src.end(), 0L);
  return ((double) total)/src.size();
}

void showStatistics(const std::deque<int>& src)
{
  const size_t size = src.size();
  const double avg  = average(src);
  double total = 0.0;
  for (std::deque<int>::const_iterator each = src.begin();
       each != src.end(); ++each)
    total += pow(avg - *each, 2);
  const double dev = sqrt(total/(size-1));

  std::cout << boost::format(" total: %g\n") % size
            << boost::format(" avg:   %g\n") % avg 
            << boost::format(" dev:   %g\n") % dev;
}

int main(int argc, char **argv)
{
  if (argc != 2)
  {
    std::cerr << "Usage: " << argv[0] << " FILENAME" << std::endl;
    return 1;
  }

  osl::eval::ProgressEval::setUp();
  osl::game_playing::AlphaBeta2Player player;
  player.setNextIterationCoefficient(1.7);
  player.setTableLimit(3000000, 0);
  player.setVerbose(0);
  player.setDepthLimit(0, 0, 0);

  WeightedBook book(argv[1]);
  bool states[book.getTotalState()];
  memset(states, 0, sizeof(bool) * book.getTotalState());
  boost::progress_display progress(book.getTotalState());

  typedef std::pair<int, int> state_depth_t;
  osl::stl::vector<state_depth_t> stateToVisit;
  stateToVisit.push_back(state_depth_t(book.getStartState(), 0));

  typedef std::pair<int, int> eval_depth_t;
  std::deque<eval_depth_t> evals;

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
      //const int value = qsearch2(player, state);
      evals.push_back(eval_depth_t(value, depth));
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

  std::cout << "#states: " << evals.size() << "\n";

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

