/* gameManager.cc
 */
#include "osl/game_playing/gameManager.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/csaLogger.h"
#include "osl/record/csaRecord.h"
#include <iostream>

osl::game_playing::
GameManager::GameManager(ComputerPlayer *black, ComputerPlayer *white,
			 CsaLogger& l)
  : state(new GameState(SimpleState(HIRATE))), 
    logger(l), csa_time(1500)  /** default: 25 min  */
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

void osl::game_playing::
GameManager::load(const char *csa_filename, bool verbose)
{
  if (state->moves())
  {
    std::cerr << "GameManager: game already started, load failure\n";
    return;
  }
  if (verbose)
    std::cerr << "loading " << verbose << "\n";
  CsaFile csa_file(csa_filename);
  state.reset(new GameState(csa_file.getInitialState()));
  const vector<Move> moves = csa_file.getRecord().getMoves();
  for (size_t i=0; i<moves.size(); ++i)
  {
    if (verbose)
      std::cerr << record::csa::show(moves[i]) << "\n";
    if ((! state->state().isValidMove(moves[i]))
	|| (pushMove(moves[i],0) != NORMAL))
    {
      std::cerr << "invalid move " << i << " " << moves[i] << "\n";
      break;
    }
  }
}

const osl::Move osl::game_playing::
GameManager::computerMove(int& consumed)
{
  const Player turn = state->state().getTurn();
  const int time_left = time_keeper.timeLeft(turn);
  const Move best_move
    = player(turn)->selectBestMove(*state, time_left);
  consumed = csa_time.makeMyMove();
  return best_move;
}

osl::Sennichite osl::game_playing::
GameManager::pushMove(Move move, int seconds)
{
  assert(state->state().isValidMove(move));
  time_keeper.pushMove(move.player(), seconds);
  logger.pushMove(move, seconds);
  logger.showTimeLeft(time_keeper);
  const Sennichite result = state->pushMove(move);
  if (player(BLACK))
    player(BLACK)->pushMove(move);
  if (player(WHITE))
    player(WHITE)->pushMove(move);
  return result;
}

void osl::game_playing::
GameManager::popMove()
{
  time_keeper.popMove();
  logger.popMove();
  logger.showTimeLeft(time_keeper);
  state->popMove();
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
