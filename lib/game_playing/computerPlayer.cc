/* computerPlayer.cc
 */
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/openingBookTracer.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/container/moveVector.h"
#include "osl/misc/random.h"

osl::game_playing::
ComputerPlayer::~ComputerPlayer()
{
}

bool osl::game_playing::
ComputerPlayer::isReasonableMove(const GameState&, Move, int)
{
  return true;
}

const osl::Move osl::game_playing::
ComputerPlayer::opponentBestMove(const GameState&)
{
  return Move::INVALID();
}

void osl::game_playing::
ComputerPlayer::allowSpeculativeSearch(bool value)
{
  speculative_search_allowed = value;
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

void osl::game_playing::
ResignPlayer::stopSearchNow()
{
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
  return moves[time_seeded_random() % moves.size()];
}

void osl::game_playing::
RandomPlayer::stopSearchNow()
{
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
