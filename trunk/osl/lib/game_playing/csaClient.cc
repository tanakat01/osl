/* csaClient.cc
 */
#include "osl/container/moveStack.h"
#include "osl/game_playing/csaClient.h"
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/gnuShogiClient.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/csaLogger.h"
#include "osl/game_playing/csaStopwatch.h"
#include "osl/search/timeControl.h"
#include "osl/record/csa.h"
#include "osl/record/csaIOError.h"
#include "osl/sennichite.h"

#include <boost/shared_ptr.hpp>
#include <iostream>
#include <time.h>
#include <unistd.h>

struct osl::game_playing::CsaClient::NextMoveThread {
public:
  NextMoveThread(Move& nextMove, volatile bool *thread_finished,
		 ComputerPlayer *player,
		 GameState *state, Move predictedMove)
  : nextMove(nextMove), thread_finished(thread_finished),
    player(player), state(state->clone()),
    predictedMove(predictedMove) {
  }
  void operator() () {
    *thread_finished = false;
    state->pushMove(predictedMove);
    player->pushMove(predictedMove);
    nextMove = player->selectBestMove(*state.get(), 6000); // FIXME infinity
    state->popMove();
    player->popMove();
    *thread_finished = true;
  }
private:
  Move& nextMove;
  volatile bool *thread_finished;
  ComputerPlayer *player;
  boost::shared_ptr<GameState> state;
  Move predictedMove;
};

osl::game_playing::
CsaClient::CsaClient(ComputerPlayer *black, ComputerPlayer *white,
		     CsaLogger *l, std::istream& is, std::ostream& os,
		     bool use_opponent_time)
  : CuiClient(black, white, l, is, os),
    opponentBestMove(Move::INVALID()), nextMove(Move::INVALID()),
    thread_finished(true), useOpponentTime(use_opponent_time)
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
    finishSearchThread();
    throw EndGame();
  }
  
  if (line == "%TORYO")
  {
    finishSearchThread();
    logger->resign(state->state().getTurn());
    throw EndGame();
  }

  // TODO: %MATTA, %CHUDAN
  try
  {
    const Move op_move=record::csa::strToMove(line, state->state());
    const GameState::MoveType illegal_move = state->isIllegal(op_move);
    if (illegal_move)
    {
      logger->inputError(line.c_str());
      if (illegal_move == GameState::PAWN_DROP_FOUL)
	logger->writeComment("pawn drop foul");
      else if (illegal_move == GameState::UNSAFE_KING)
	logger->writeComment("unsafe king");
      else if (illegal_move == GameState::OTHER_INVALID)
	logger->writeComment("other illegal move");
      return;
    }
    const Sennichite result = pushMove(op_move, op_think_time);
    if (! result.isNormal())
    {
      os << "%SENNICHITE" << std::endl;
      logger->endByRepetition(result);
      throw EndGame();
    }
  }
  catch (record::csa::CsaIOError&)
  {
    std::cerr << "bad input: " << line << "\n";
    logger->inputError(line.c_str());
  }
  return;
}

void osl::game_playing::
CsaClient::processComputerMove(Move best_move, int my_think_time)
{
  if ((! best_move.isNormal())
      || (state->isIllegal(best_move)))
  {
    os << "%TORYO\n";
    logger->resign(state->state().getTurn());
    throw EndGame();
  }

  os << record::csa::show(best_move)
     << std::endl << std::flush;

  assert(isComputer(state->state().getTurn()));
  if (useOpponentTime)
  {
    opponentBestMove
      = player(state->state().getTurn())->opponentBestMove(*state.get());
  }
  assert(thread_finished);

  const Sennichite result = pushMove(best_move, my_think_time);
  if (! result.isNormal())
  {
    logger->endByRepetition(result);
    throw EndGame();
  }
}

void osl::game_playing::
CsaClient::preComputeNextMove()
{
  nextMove = Move::INVALID();
  if (!opponentBestMove.isInvalid())
  {
    assert(isComputer(alt(state->state().getTurn())));
    NextMoveThread nextThread(nextMove, &thread_finished,
			      player(alt(state->state().getTurn())),
			      state.get(), opponentBestMove);
    nextMoveThread.reset(new boost::thread(nextThread));
  }
}

void osl::game_playing::
CsaClient::finishSearchThread()
{
  if (!thread_finished)
  {
    // どちらの手番でもここに来ることがある
    player(BLACK)->stopSearchNow();
    player(WHITE)->stopSearchNow();
    nextMoveThread->join();
  }
}

const osl::Move osl::game_playing::
CsaClient::computeMove(int& consumed)
{
  if (state->moveHistory().lastMove() == opponentBestMove)
  {
    if (!thread_finished)
    {
      assert(!opponentBestMove.isInvalid());
      time_t start_time = time(0);
      time_t stop_time = start_time
	+ search::TimeControl::secondsForThisMove(time_keeper.timeLeft(state->state().getTurn()));
      while (true)
      {
	if (thread_finished)
	  break;

	time_t now = time(0);
	if (now >= stop_time)
	{
	  finishSearchThread();
	  break;
	}
	timespec rq = { 1, 0 }, rm;
	nanosleep(&rq, &rm);
      }
      consumed = time(0) - start_time;
      if (consumed == 0)
	consumed = 1;
    }
    else
      consumed = 1;
  }
  finishSearchThread();
  assert(thread_finished);
#ifdef DEBUG_SPECULATIVE_EXECUTION
  std::cerr << opponentBestMove
	    << " " << state->moveHistory().lastMove()
	    << " " << nextMove << std::endl;
#endif
  if (!opponentBestMove.isInvalid()
      && opponentBestMove == state->moveHistory().lastMove())
  {
#ifdef DEBUG_SPECULATIVE_EXECUTION
    std::cerr << "MATCHED" << std::endl;
#endif
    return nextMove;
  }
  else
    return GameManager::computeMove(consumed);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
