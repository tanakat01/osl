/* cuiClient.cc
 */
#include "osl/game_playing/cuiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"

osl::game_playing::
CuiClient::CuiClient(ComputerPlayer *black, ComputerPlayer *white,
		     CsaLogger *l, std::istream& i, std::ostream& o)
  : GameManager(black, white, l), is(i), os(o)
{
}

osl::game_playing::
CuiClient::~CuiClient()
{
}

void osl::game_playing::
CuiClient::run(const char *black, const char *white)
{
  logger->init(black, white, state->state());
  run();
}

void osl::game_playing::
CuiClient::run()
{
  try
  {
    logger->writeComment("game start");
    while (1)
    {
      while (! isComputer(state->state().getTurn()))
      {
	readAndProcessCommand();
      }
      int seconds;
      const Move best_move = computeMove(seconds);
      processComputerMove(best_move, seconds);
    }
  }
  catch (EndGame&)
  {
    logger->writeComment("game end");
  }
  return;
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
