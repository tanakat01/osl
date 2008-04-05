/* searchPlayer.tcc
 */
#ifndef GAMEPLAYING_SEARCHPLAYER_TCC
#define GAMEPLAYING_SEARCHPLAYER_TCC
#include "osl/game_playing/searchPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/eval/evalTraits.h"
#ifdef MORE_BIGRAM
#  include "osl/category/bigramPosition.h"
#endif
#include "osl/container/moveStack.h"
#include "osl/misc/realTime.h"

#ifdef USE_NTESUKI
#  include "osl/ntesuki/ntesukiSearcher.h"
#  include "osl/ntesuki/ntesukiMoveGenerator.h"
#endif

#include <boost/scoped_ptr.hpp>

struct osl::game_playing::SearchPlayer::CheckmateSearcher
  : public osl::checkmate::DualCheckmateSearcher<>
{
  explicit CheckmateSearcher(size_t node_limit) 
    : DualCheckmateSearcher<>(node_limit)
  {
  }
};

struct osl::game_playing::SearchPlayer::KeyOfMove
{
  HashKey root;
  Move best_move;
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
const osl::game_playing::MoveWithComment osl::game_playing::
SearchPlayer::search(const GameState& state, int seconds_for_this_move)
{
  Searcher& searcher = dynamic_cast<Searcher&>(*this->searcher);
  searcher.setRootIgnoreMoves(root_ignore_moves);
  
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
  int deepening_step_for_this_move = config.deepening_step;
  if (seconds_for_this_move > 0)
  {
    if (seconds_for_this_move < 10)
      deepening_step_for_this_move = std::min(100, config.deepening_step);
  }
  searcher.setNextIterationCoefficient(config.next_iteration_coefficient);

  MoveWithComment best_move;
  if (plan_stop)
    return best_move;

  stop_flag = searcher.alarmSwitch();
  best_move.move 
    = searcher.computeBestMoveIteratively(config.limit, 
					  deepening_step_for_this_move,
					  config.initial_limit,
					  config.node_limit,
					  misc::RealTime(seconds_for_this_move));

  fillMoveComment(best_move, state, table(), pawnValue<Searcher>());
  stop_flag = AlarmSwitch(0);
#ifdef GLOBAL_BIGRAMKILLERMOVE
  *bigram_ptr = searcher.bigramKillerMove();
#endif
  key_of_move->root = state.state().getHash();
  key_of_move->best_move = best_move.move;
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
  if (copy_history_table)
    history_table = searcher.historyTable();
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
