/* searchPlayer.tcc
 */
#ifndef GAMEPLAYING_SEARCHPLAYER_TCC
#define GAMEPLAYING_SEARCHPLAYER_TCC
#include "osl/category/bigramPosition.h"
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/container/moveStack.h"
#include "osl/misc/realTime.h"

template <class Searcher>
const osl::Move osl::game_playing::
SearchPlayer::searchWithSecondsForThisMove(const GameState& state, Searcher& searcher, 
					   int seconds_for_this_move)
{
  typedef typename Searcher::eval_t eval_t;
  if (! eval_t::initialized())
    throw std::runtime_error("evaluation function not initialized");
  
  const MoveStack& history = state.moveHistory();

  category::BigramHistory::setupTable(state.getInitialState(),
				      state.state(), history);
  searcher.setHistory(history);
#ifdef GLOBAL_BIGRAMKILLERMOVE
  searcher.setBigramKillerMove(*bigram_ptr);
#endif
  int deepening_step_for_this_move = deepening_step;
  if (seconds_for_this_move < 10)
    deepening_step_for_this_move = std::min(100, deepening_step);
  stop_flag = searcher.alarmSwitch();
  const Move best_move = 
    searcher.computeBestMoveIteratively(limit, deepening_step_for_this_move,
					initial_limit,
					node_limit,
					misc::RealTime(seconds_for_this_move));
  stop_flag = AlarmSwitch(0);
#ifdef GLOBAL_BIGRAMKILLERMOVE
  *bigram_ptr = searcher.bigramKillerMove();
#endif
  return best_move;
}

#endif /* GAMEPLAYING_SEARCHPLAYER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
