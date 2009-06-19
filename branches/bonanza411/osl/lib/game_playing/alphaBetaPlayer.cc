/* alphaBetaPlayer.cc
 */
#include "osl/game_playing/alphaBetaPlayer.h"
#include "osl/game_playing/searchPlayer.tcc"
#include "osl/search/alphaBeta2.h"
#include "osl/search/alphaBeta3.h"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/pieceEval.h"
#include <iostream>

#ifndef MINIMAL
osl::game_playing::
AlphaBeta2ProgressEvalPlayer::AlphaBeta2ProgressEvalPlayer()
{
}

osl::game_playing::
AlphaBeta2ProgressEvalPlayer::~AlphaBeta2ProgressEvalPlayer()
{
}

osl::game_playing::ComputerPlayer* osl::game_playing::
AlphaBeta2ProgressEvalPlayer::clone() const 
{
  return cloneIt(*this);
}

const osl::search::MoveWithComment osl::game_playing::
AlphaBeta2ProgressEvalPlayer::searchWithSecondsForThisMove(const GameState& gs, const search::TimeAssigned& org)
{
  const MilliSeconds::Interval consumed
    = setUpTable(gs, pawnValueOfTurn<AlphaBeta2ProgressEval>(gs.state().getTurn()));
  const search::TimeAssigned msec(org.standard - consumed, org.max - consumed);
  searcher.reset();
  try 
  {
    searcher.reset(new AlphaBeta2ProgressEval(gs.state(), *checkmate_ptr, table_ptr.get(),
					      *recorder_ptr));
  }
  catch (std::bad_alloc&)
  {
    std::cerr << "panic. allocation of AlphaBeta2 failed\n";
  }
  return SearchPlayer::search<AlphaBeta2ProgressEval>(gs, msec);
}

bool osl::game_playing::
AlphaBeta2ProgressEvalPlayer::isReasonableMove(const GameState& gs,
				   Move move, int pawn_sacrifice)
{
  setUpTable(gs, pawnValueOfTurn<AlphaBeta2ProgressEval>(gs.state().getTurn()));
  AlphaBeta2ProgressEval searcher(gs.state(), *checkmate_ptr, table_ptr.get(),
				  *recorder_ptr);  
  return SearchPlayer::isReasonableMoveBySearch(searcher, move, pawn_sacrifice);
}

osl::game_playing::
AlphaBeta2Bonanza411EvalPlayer::AlphaBeta2Bonanza411EvalPlayer()
{
}

osl::game_playing::
AlphaBeta2Bonanza411EvalPlayer::~AlphaBeta2Bonanza411EvalPlayer()
{
}

osl::game_playing::ComputerPlayer* osl::game_playing::
AlphaBeta2Bonanza411EvalPlayer::clone() const 
{
  return cloneIt(*this);
}

const osl::search::MoveWithComment osl::game_playing::
AlphaBeta2Bonanza411EvalPlayer::searchWithSecondsForThisMove(const GameState& gs, const search::TimeAssigned& org)
{
  const MilliSeconds::Interval consumed
    = setUpTable(gs, pawnValueOfTurn<AlphaBeta2Bonanza411Eval>(gs.state().getTurn()));
  const search::TimeAssigned msec(org.standard - consumed, org.max - consumed);
  searcher.reset();
  try 
  {
    searcher.reset(new AlphaBeta2Bonanza411Eval(gs.state(), *checkmate_ptr, table_ptr.get(),
					      *recorder_ptr));
  }
  catch (std::bad_alloc&)
  {
    std::cerr << "panic. allocation of AlphaBeta2 failed\n";
  }
  return SearchPlayer::search<AlphaBeta2Bonanza411Eval>(gs, msec);
}

bool osl::game_playing::
AlphaBeta2Bonanza411EvalPlayer::isReasonableMove(const GameState& gs,
				   Move move, int pawn_sacrifice)
{
  setUpTable(gs, pawnValueOfTurn<AlphaBeta2Bonanza411Eval>(gs.state().getTurn()));
  AlphaBeta2Bonanza411Eval searcher(gs.state(), *checkmate_ptr, table_ptr.get(),
				  *recorder_ptr);  
  return SearchPlayer::isReasonableMoveBySearch(searcher, move, pawn_sacrifice);
}
#endif

/* ------------------------------------------------------------------------- */

osl::game_playing::
AlphaBeta2TestEvalPlayer::AlphaBeta2TestEvalPlayer()
{
}

osl::game_playing::
AlphaBeta2TestEvalPlayer::~AlphaBeta2TestEvalPlayer()
{
}

osl::game_playing::ComputerPlayer* osl::game_playing::
AlphaBeta2TestEvalPlayer::clone() const 
{
  return cloneIt(*this);
}

const osl::search::MoveWithComment osl::game_playing::
AlphaBeta2TestEvalPlayer::searchWithSecondsForThisMove(const GameState& gs, const search::TimeAssigned& org)
{
  const MilliSeconds::Interval consumed = setUpTable(gs, pawnValueOfTurn<AlphaBeta2TestEval>(gs.state().getTurn()));
  const search::TimeAssigned msec(org.standard - consumed, org.max - consumed);
  searcher.reset();
  try 
  {
    searcher.reset(new AlphaBeta2TestEval(gs.state(), *checkmate_ptr, table_ptr.get(),
					  *recorder_ptr));
  }
  catch (std::bad_alloc&)
  {
    std::cerr << "panic. allocation of AlphaBeta2 failed\n";
  }
  return SearchPlayer::search<AlphaBeta2TestEval>(gs, msec);
}

bool osl::game_playing::
AlphaBeta2TestEvalPlayer::isReasonableMove(const GameState& gs,
				   Move move, int pawn_sacrifice)
{
  setUpTable(gs, pawnValueOfTurn<AlphaBeta2TestEval>(gs.state().getTurn()));
  AlphaBeta2TestEval searcher(gs.state(), *checkmate_ptr, table_ptr.get(),
				  *recorder_ptr);  
  return SearchPlayer::isReasonableMoveBySearch(searcher, move, pawn_sacrifice);
}

/* ------------------------------------------------------------------------- */

#ifndef MINIMAL
osl::game_playing::
AlphaBeta3TestEvalPlayer::AlphaBeta3TestEvalPlayer()
{
}

osl::game_playing::
AlphaBeta3TestEvalPlayer::~AlphaBeta3TestEvalPlayer()
{
}

osl::game_playing::ComputerPlayer* osl::game_playing::
AlphaBeta3TestEvalPlayer::clone() const 
{
  return cloneIt(*this);
}

const osl::search::MoveWithComment osl::game_playing::
AlphaBeta3TestEvalPlayer::searchWithSecondsForThisMove(const GameState& gs, const search::TimeAssigned& org)
{
  const MilliSeconds::Interval consumed = setUpTable(gs, pawnValueOfTurn<AlphaBeta3>(gs.state().getTurn()));
  const search::TimeAssigned msec(org.standard - consumed, org.max - consumed);
  searcher.reset();
  try 
  {
    searcher.reset(new AlphaBeta3(gs.state(), *checkmate_ptr, table_ptr.get(),
				  *recorder_ptr));
  }
  catch (std::bad_alloc&)
  {
    std::cerr << "panic. allocation of AlphaBeta3 failed\n";
  }
  return SearchPlayer::search<AlphaBeta3>(gs, msec);
}

bool osl::game_playing::
AlphaBeta3TestEvalPlayer::isReasonableMove(const GameState& gs,
				   Move move, int pawn_sacrifice)
{
  setUpTable(gs, pawnValueOfTurn<AlphaBeta3>(gs.state().getTurn()));
  AlphaBeta3 searcher(gs.state(), *checkmate_ptr, table_ptr.get(),
				  *recorder_ptr);  
  return SearchPlayer::isReasonableMoveBySearch(searcher, move, pawn_sacrifice);
}
#endif
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
