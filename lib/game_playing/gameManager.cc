/* gameManager.cc
 */
#include "osl/game_playing/gameManager.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/csaLogger.h"

osl::game_playing::
GameManager::GameManager(ComputerPlayer *black, ComputerPlayer *white,
			 GameState& s, CsaLogger& l)
  : state(s), logger(l), csa_time(1500)  /** default: 25 min  */
{
  players[playerToIndex(BLACK)] = black;
  players[playerToIndex(WHITE)] = white;
  computers[playerToIndex(BLACK)] = false;
  computers[playerToIndex(WHITE)] = false;
}

osl::game_playing::
GameManager::~GameManager()
{
}

const osl::Move osl::game_playing::
GameManager::computerMove(int& seconds)
{
  const Move best_move
    = player(state.state().getTurn())->selectBestMove(state);
  seconds = csa_time.makeMyMove();
  return best_move;
}

osl::Sennichite osl::game_playing::
GameManager::pushMove(Move move, int seconds)
{
  assert(state.state().isValidMove(move));
  logger.pushMove(move, seconds);
  const Sennichite result = state.pushMove(move);
  if (player(BLACK))
    player(BLACK)->pushMove(move);
  if (player(WHITE))
    player(WHITE)->pushMove(move);
  return result;
}

void osl::game_playing::
GameManager::popMove()
{
  logger.popMove();
  state.popMove();
  if (player(BLACK))
    player(BLACK)->popMove();
  if (player(WHITE))
    player(WHITE)->popMove();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
