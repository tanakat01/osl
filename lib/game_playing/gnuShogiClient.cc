/* gnuShogiClient.cc
 */
#include "osl/game_playing/gnuShogiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"
#include "osl/game_playing/csaStopwatch.h"
#include "osl/record/psn.h"
#include <iostream>

osl::game_playing::
GnuShogiClient::GnuShogiClient(ComputerPlayer *black, ComputerPlayer *white,
			       CsaLogger& l, std::istream& is, std::ostream& os)
  : CuiClient(black, white, l, is, os)
{
  setComputerPlayer(WHITE, true);
}

osl::game_playing::
GnuShogiClient::~GnuShogiClient()
{
}

void osl::game_playing::
GnuShogiClient::readAndProcessCommand()
{
  CsaStopwatch timer;
  std::string line;
  std::getline(is, line);
  const long op_think_time = timer.read();
  if (! is)
  {
    logger.inputError("(stream not available)");
    throw EndGame();
  }

  if (line == "undo")
  {
    logger.popMove();
    popMove();
    return;
  }
  if (line == "force")
  {
    setComputerPlayer(BLACK, false);
    setComputerPlayer(WHITE, false);
    logger.breakGame();
    return;
  }
  if ((line == "black"))
  {
    setComputerPlayer(BLACK, true);
    return;
  }
  if ((line == "white"))
  {
    setComputerPlayer(WHITE, true);
    return;
  }
  
  if (line.size() < 4)
    goto ignore;
  if (isdigit(line[0]) || line[1] == '*') // FIXME
  {
    const Move op_move=record::psn::strToMove(line, state->state());
    if (! state->state().isValidMove(op_move))
    {
      logger.inputError(line.c_str());
      return;
    }
    const Sennichite::Result result = pushMove(op_move, op_think_time);
    if (result != Sennichite::NORMAL)
    {
      os << "%SENNICHITE" << std::endl; // TODO
      logger.endByRepetition();
      throw EndGame();
    }
    return;
  }
ignore:
  std::cerr << "ignored line " << line << "\n";
  std::string comment = "ignored line " + line;
  logger.writeComment(comment.c_str());
}

void osl::game_playing::
GnuShogiClient::processComputerMove(Move best_move, int my_think_time)
{
  const Player turn = state->state().getTurn();
  if ((best_move.isPass())
      || (! state->state().isValidMove(best_move)))
  {
    os << ((alt(turn) == BLACK) ? "Black" : "White")
	      << " mates!\n";
    logger.resign();
    throw EndGame();
  }

  const int ply = state->ply();
  os << ply << ". ... " << record::psn::show(best_move)
     << "  " << time_keeper.timeLeft(turn) - my_think_time
     << std::endl << std::flush;

  const Sennichite::Result result = pushMove(best_move, my_think_time);
  if (result != Sennichite::NORMAL)
    throw EndGame();
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
