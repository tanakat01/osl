/* searchPlayer.tcc
 */
#ifndef GAMEPLAYING_SEARCHPLAYER_TCC
#define GAMEPLAYING_SEARCHPLAYER_TCC
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/search/timeControl.h"
#include "osl/container/moveStack.h"
#include "osl/misc/realTime.h"

template <class Searcher>
const osl::Move osl::game_playing::
SearchPlayer::searchWithSecondsForThisMove(const GameState& state, Searcher& searcher, 
					 int seconds_for_this_move)
{
  const MoveStack& history = state.moveHistory();
  searcher.setHistory(history);
  const Move best_move = 
    searcher.computeBestMoveIteratively(limit, deepening_step, initial_limit,
					node_limit,
					misc::RealTime(seconds_for_this_move));
  return best_move;
}

template <class Searcher>
const osl::Move osl::game_playing::
SearchPlayer::searchWithTotalTimeLeft(const GameState& state, Searcher& searcher, int seconds)
{
  const int seconds_for_this_move = 
	search::TimeControl::secondsForThisMove(seconds);
  return searchWithSecondsForThisMove(state, searcher, seconds_for_this_move);
}

#endif /* GAMEPLAYING_SEARCHPLAYER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
