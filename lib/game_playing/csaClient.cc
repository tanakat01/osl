/* csaClient.cc
 */
#include "osl/game_playing/csaClient.h"

#include "osl/game_playing/gnuShogiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"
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
  std::string line;
  std::getline(is, line);
  if (! is)
  {
    throw EndGame();
  }
  
  if (line == "%TORYO")
  {
    throw EndGame();
  }

  // TODO: %MATTA, %CHUDAN
  const long op_think_time = csa_time.makeOpMove();
  try
  {
    const Move op_move=record::csa::strToMove(line, state->state());
    if (! state->state().isValidMove(op_move, false))
    {
      // TODO: ≤¶ºÍ¡«»¥§≠•¡•ß•√•Ø
      return;
    }
    const Sennichite result = pushMove(op_move, op_think_time);
    if (result != NORMAL)
    {
      os << "%SENNICHITE" << std::endl;
      logger.endByRepetition();
      throw EndGame();
    }
  }
  catch (record::csa::CsaIOError&)
  {
    std::cerr << "bad input: " << line << "\n";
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
  const Sennichite result = pushMove(best_move, my_think_time);
  if (result != NORMAL)
    throw EndGame();
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
