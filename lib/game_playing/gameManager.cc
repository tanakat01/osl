/* gameManager.cc
 */
#include "osl/game_playing/gameManager.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/csaLogger.h"
#include "osl/record/psn.h"
#include <iostream>


/* ------------------------------------------------------------------------- */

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
    = players[state.state().getTurn()]->selectBestMove(state);
  seconds = csa_time.makeMyMove();
  return best_move;
}

osl::Sennichite osl::game_playing::
GameManager::pushMove(Move move, int seconds)
{
  logger.pushMove(move, seconds);
  const Sennichite result = state.pushMove(move);
  return result;
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
CuiClient::CuiClient(ComputerPlayer *black, ComputerPlayer *white,
		     GameState& s, CsaLogger& l,
		     std::istream& i)
  : GameManager(black, white, s, l), is(i)
{
}

osl::game_playing::
CuiClient::~CuiClient()
{
}

void osl::game_playing::
CuiClient::run()
{
  std::cerr << isComputer(BLACK) << " " << isComputer(WHITE) << "\n";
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

osl::game_playing::
GnuShogiClient::GnuShogiClient(ComputerPlayer *black, ComputerPlayer *white,
			       GameState& s, CsaLogger& l,
			       std::istream& is)
  : CuiClient(black, white, s, l, is)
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
  std::string line;
  std::getline(is, line);
  if (line == "%TORYO")		// TODO
  {
    std::cerr << "勝ちました" << std::endl;
    throw EndGame();
  }
  if (line == "undo")
  {
    state.popMove();
    logger.popMove();
    return;
  }
  if (line == "force")
  {
    setComputerPlayer(BLACK, false);
    setComputerPlayer(WHITE, false);
    logger.writeLine("%CHUDAN");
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
    const long op_think_time = csa_time.makeOpMove();
    std::cerr << line 
	      << "\nOp used:\t" << op_think_time << std::endl;
    const Move op_move=record::psn::strToMove(line, state.state());
    if (! state.state().isValidMove(op_move, true))
    {
      std::cerr << "Illegal move " << std::endl;
      return;
    }
    const Sennichite result = pushMove(op_move, op_think_time);
    if (result != NORMAL)
    {
      std::cout << "%SENNICHITE" << std::endl; // TODO
      logger.writeLine("%SENNICHITE");
      std::cerr << "千日手" << std::endl;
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
  if ((best_move.isPass())
      || (! state.state().isValidMove(best_move, true)))
  {
    std::cout << ((alt(state.state().getTurn()) == BLACK) ? "Black" : "White")
	      << " mates!\n";
    logger.writeLine("%TORYO");
    return;
  }

  std::cerr << "Chose:\t" << record::psn::show(best_move) << std::endl;
  const int ply = state.ply();
  std::cout << ply << ". ... " << record::psn::show(best_move)
	    << "  " << csa_time.getMyLeft() << std::endl << std::flush;

  const Sennichite result = pushMove(best_move, my_think_time);
  std::cerr << "Used:\t" << my_think_time << std::endl;
  std::cerr << "Time Left:\t" << csa_time.getMyLeft() << std::endl;

  if (result != NORMAL)
    throw EndGame();
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
