/* csaClient.cc
 */
#include "osl/game_playing/csaClient.h"
#include "osl/game_playing/gnuShogiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"
#include "osl/game_playing/csaStopwatch.h"
#include "osl/record/csa.h"
#include "osl/record/csaIOError.h"
#include <iostream>

osl::game_playing::
CsaClient::CsaClient(ComputerPlayer *black, ComputerPlayer *white,
		     CsaLogger& l, std::istream& is, std::ostream& os)
  : CuiClient(black, white, l, is, os)
{
  setComputerPlayer(WHITE, true);
}

osl::game_playing::
CsaClient::~CsaClient()
{
}

void osl::game_playing::
CsaClient::readAndProcessCommand()
{
  CsaStopwatch timer;
  std::string line;
  std::getline(is, line);
  const long op_think_time = timer.read();
  if (! is)
  {
    throw EndGame();
  }
  
  if (line == "%TORYO")
  {
    logger.resign();
    throw EndGame();
  }

  // TODO: %MATTA, %CHUDAN
  try
  {
    const Move op_move=record::csa::strToMove(line, state->state());
    if (! state->state().isValidMove(op_move, false))
    {
      // TODO: ≤¶ºÍ¡«»¥§≠•¡•ß•√•Ø
      logger.inputError(line.c_str());
      return;
    }
    const Sennichite::Result result = pushMove(op_move, op_think_time);
    if (result != Sennichite::NORMAL)
    {
      os << "%SENNICHITE" << std::endl;
      logger.endByRepetition();
      throw EndGame();
    }
  }
  catch (record::csa::CsaIOError&)
  {
    std::cerr << "bad input: " << line << "\n";
    logger.inputError(line.c_str());
  }
  return;
}

void osl::game_playing::
CsaClient::processComputerMove(Move best_move, int my_think_time)
{
  if ((best_move.isPass())
      || (! state->state().isValidMove(best_move)))
  {
    os << "%TORYO\n";
    logger.resign();
    throw EndGame();
  }

  os << record::csa::show(best_move)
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
