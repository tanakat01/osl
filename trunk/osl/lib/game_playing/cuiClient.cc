/* cuiClient.cc
 */
#include "osl/game_playing/cuiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"

osl::game_playing::
CuiClient::CuiClient(ComputerPlayer *black, ComputerPlayer *white,
		     GameState& s, CsaLogger& l,
		     std::istream& i, std::ostream& o)
  : GameManager(black, white, s, l), is(i), os(o)
{
}

osl::game_playing::
CuiClient::~CuiClient()
{
}

void osl::game_playing::
CuiClient::run()
{
  try
  {
    while (1)
    {
      while (! isComputer(state.state().getTurn()))
      {
	readAndProcessCommand();
      }
      int seconds;
      const Move best_move = computerMove(seconds);
      processComputerMove(best_move, seconds);
    }
  }
  catch (EndGame&)
  {
    logger.writeComment("game end");
  }
  return;
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
