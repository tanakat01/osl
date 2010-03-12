/* searchPlayer.tcc
 */
#ifndef GAMEPLAYING_SEARCHPLAYER_TCC
#define GAMEPLAYING_SEARCHPLAYER_TCC
#include "osl/game_playing/searchPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/pvHistory.h"
#include "osl/search/searchState2.h"
#include "osl/eval/evalTraits.h"
#ifdef MORE_BIGRAM
#  include "osl/category/bigramPosition.h"
#endif
#include "osl/container/moveStack.h"

#ifdef USE_NTESUKI
#  include "osl/ntesuki/ntesukiSearcher.h"
#  include "osl/ntesuki/ntesukiMoveGenerator.h"
#endif

#include <boost/scoped_ptr.hpp>
#include <boost/foreach.hpp>

struct osl::game_playing::SearchPlayer::CheckmateSearcher
  : public osl::search::SearchState2::checkmate_t
{
  CheckmateSearcher() 
  {
  }
};

#ifdef USE_NTESUKI
struct
osl::game_playing::SearchPlayer::NtesukiThread
{
  explicit NtesukiThread(Move& next_move,
			 volatile bool *thread_finished,
			 volatile bool *stop_flag,
			 NumEffectState state);

  void operator()();

  Move& next_move;
  volatile bool *thread_finished;
  volatile bool *stop_flag;
  NumEffectState state;
};
#endif

template <class Searcher>
osl::game_playing::ComputerPlayer* osl::game_playing::
SearchPlayer::cloneIt(const Searcher& copy) const
{
  return new Searcher(copy);
}

template <class Searcher>
int osl::game_playing::
SearchPlayer::pawnValue()
{
  typedef typename Searcher::eval_t eval_t;
  return abs(eval_t::captureValue(newPtypeO(BLACK,PAWN)))/2;
}
template <class Searcher>
int osl::game_playing::
SearchPlayer::pawnValueOfTurn(Player turn)
{
  return pawnValue<Searcher>() * eval::delta(turn);
}

template <class Searcher>
const osl::search::MoveWithComment osl::game_playing::
SearchPlayer::search(const GameState& state, const search::TimeAssigned& msec)
{
  Searcher& searcher = dynamic_cast<Searcher&>(*this->searcher);
  searcher.setRootIgnoreMoves(root_ignore_moves, prediction_for_speculative_search);
  
  typedef typename Searcher::eval_t eval_t;
  if (! eval_t::initialized())
    throw std::runtime_error("evaluation function not initialized");
  
  const MoveStack& history = state.moveHistory();

#ifdef USE_NTESUKI
  volatile bool ntesuki_thread_finished;
  volatile bool stop_ntesuki;
  Move ntesuki_next_move = Move::INVALID();

  NtesukiThread thread(ntesuki_next_move, &ntesuki_thread_finished,
		       &stop_ntesuki, state.state());
  boost::thread ntesuki_thread(thread);
#endif
#ifdef MORE_BIGRAM
  category::BigramHistory::setupTable(state.getInitialState(),
				      state.state(), history);
#endif
  searcher.setHistory(history);
#ifdef GLOBAL_BIGRAMKILLERMOVE
  searcher.setBigramKillerMove(*bigram_ptr);
#endif
  searcher.enableMultiPV(config.multi_pv_width);
  BOOST_FOREACH(const boost::shared_ptr<search::SearchMonitor>& m,
		config.monitors)
    searcher.addMonitor(m);
  int deepening_step_for_this_move = config.deepening_step;
  if (! msec.standard.isInfinity())
  {
    if (msec.standard.toSeconds() < 10.0)
      deepening_step_for_this_move = std::min(100, config.deepening_step);
  }
  searcher.setNextIterationCoefficient(config.next_iteration_coefficient);
  searcher.setNodeCountHardLimit(config.node_count_hard_limit);

  MoveWithComment best_move;
  best_move.root = HashKey(state.state());
  if (plan_stop)
    return best_move;

  searching = true;
  best_move.move 
    = searcher.computeBestMoveIteratively(config.limit, 
					  deepening_step_for_this_move,
					  config.initial_limit,
					  config.node_limit,
					  msec,
					  &best_move);
  searching = false;
  
#ifdef GLOBAL_BIGRAMKILLERMOVE
  *bigram_ptr = searcher.bigramKillerMove();
#endif
#ifdef USE_NTESUKI
  if (ntesuki_thread_finished)
  {
    if (ntesuki_next_move.isNormal())
    {
      return ntesuki_next_move;
    }
    else
    {
      //ntesuki_finished
    }
  }
  else
  {
    //force_finish
    stop_ntesuki = true;
    ntesuki_thread.join();
  }
#endif
  saveSearchResult(state, best_move);
  return best_move;
}

template <class Searcher>
bool osl::game_playing::
SearchPlayer::isReasonableMoveBySearch(Searcher& searcher, Move move, int pawn_sacrifice)
{
  return searcher.isReasonableMove(move, pawn_sacrifice);
}

#endif /* GAMEPLAYING_SEARCHPLAYER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
