/* csaClient.cc
 */
#include "osl/game_playing/csaClient.h"

#include "osl/game_playing/gnuShogiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"
#include "osl/record/csa.h"
#include <iostream>

osl::game_playing::
CsaClient::CsaClient(ComputerPlayer *black, ComputerPlayer *white,
		     GameState& s, CsaLogger& l,
		     std::istream& is, std::ostream& os)
  : CuiClient(black, white, s, l, is, os)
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
  
  if (line == "%TORYO")		// TODO
  {
    throw EndGame();
  }
  
  if (line == "undo")
  {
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
  
  const long op_think_time = csa_time.makeOpMove();
  const Move op_move=record::csa::strToMove(line, state.state());
  if (! state.state().isValidMove(op_move, false))
  {
    return;
  }
  const Sennichite result = pushMove(op_move, op_think_time);
  if (result != NORMAL)
  {
    os << "%SENNICHITE" << std::endl;
    logger.endByRepetition();
    throw EndGame();
  }
  return;
}

void osl::game_playing::
CsaClient::processComputerMove(Move best_move, int my_think_time)
{
  if ((best_move.isPass())
      || (! state.state().isValidMove(best_move)))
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
