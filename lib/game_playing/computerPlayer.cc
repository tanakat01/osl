/* computerPlayer.cc
 */
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/openingBookTracer.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/container/moveVector.h"

osl::game_playing::
ComputerPlayer::~ComputerPlayer()
{
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
ResignPlayer::~ResignPlayer()
{
}

void osl::game_playing::
ResignPlayer::pushMove(Move)
{
}
void osl::game_playing::
ResignPlayer::popMove()
{
}
const osl::Move osl::game_playing::
ResignPlayer::selectBestMove(const GameState&, int)
{
  return Move::INVALID();
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
RandomPlayer::~RandomPlayer()
{
}

void osl::game_playing::
RandomPlayer::pushMove(Move)
{
}
void osl::game_playing::
RandomPlayer::popMove()
{
}
const osl::Move osl::game_playing::
RandomPlayer::selectBestMove(const GameState& state, int)
{
  MoveVector moves;
  move_generator::LegalMoves::generate(state.state(), moves);
  if (moves.empty())
    return Move::INVALID();
  return moves[random() % moves.size()];
}

/* ------------------------------------------------------------------------- */

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
