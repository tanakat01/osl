/* winCountTracer.cc
 */
#include "osl/game_playing/winCountTracer.h"
#include "osl/game_playing/openingBookTracer.h"
#include "osl/record/openingBook.h"
#include "osl/stl/vector.h"
#include "osl/random.h"
#include <iostream>

osl::game_playing::
WinCountTracer::WinCountTracer(WinCountBook& b, int r, bool v)
  : book(b), state_index(0), turn(BLACK), randomness(r), verbose(v)
{
  if (randomness < 0)
    randomness = 0;
}

void osl::game_playing::
WinCountTracer::update(Move move)
{
  state_stack.push(state_index);
  if (move.player() == turn)
  {
    changeTurn(turn);
    vector<record::opening::OBMove> moves = book.getMoves(state_index);
    for (size_t i=0; i<moves.size(); i++)
    {
      if(moves[i].getMove() == move)
      {
	state_index=moves[i].getStateIndex();
	return;
      }
    }
  }
  state_index = -1;
}

void osl::game_playing::
WinCountTracer::popMove()
{
  state_index = state_stack.top();
  state_stack.pop();
}

osl::Move osl::game_playing::
WinCountTracer::selectMove() const
{
  assert(randomness >= 0);

  int maxWin = -1, maxIndex = -1;
  vector<record::opening::OBMove> moves = book.getMoves(state_index);
  
  for (size_t index=0; index<moves.size(); ++index)
  {
    Move move=moves[index].getMove();
    const int curIndex = moves[index].getStateIndex();
    const int winNum = book.getWinCount(curIndex) + (random() % randomness);
    const int loseNum = book.getLoseCount(curIndex) + (random() % randomness);
    if (verbose)
      std::cerr << move << "," << winNum << "/" << loseNum << std::endl;
    if (turn == BLACK) 
    {
      if (winNum >= maxWin + randomness)
      {
	maxWin=winNum;
	maxIndex=index;
      }
    }
    else 
    {
      if (loseNum >= maxWin + randomness)
      {
	maxWin=winNum;
	maxIndex=index; 
      }
    }
  }
  if (verbose)
    std::cerr << std::endl;

  if (maxIndex >= 0)
    return moves[maxIndex].getMove();
  return Move::PASS();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
