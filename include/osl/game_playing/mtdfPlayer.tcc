/* mtdfPlayer.tcc
 */
#ifndef GAMEPLAYING_MTDFPLAYER_TCC
#define GAMEPLAYING_MTDFPLAYER_TCC
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/search/timeControl.h"
#include "osl/container/moveStack.h"
#include "osl/misc/realTime.h"

template <class Searcher>
const osl::Move osl::game_playing::
MtdfPlayer::search(const GameState& state, Searcher& searcher, int seconds)
{
  const MoveStack& history = state.moveHistory();
  const int seconds_for_this_move = 
	search::TimeControl::secondsForThisMove(seconds);
  const Move best_move = 
    searcher.computeBestMoveIteratively(limit,
					history.lastMove(),
					deepening_step, initial_limit,
					node_limit,
					misc::RealTime(seconds_for_this_move));
  return best_move;
}

#endif /* GAMEPLAYING_MTDFPLAYER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
