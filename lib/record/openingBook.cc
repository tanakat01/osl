#include "osl/trace.h"
OSL_TRACE;

#include "osl/record/openingBook.h"
#include "osl/record/record.h"
#include "osl/record/compactBoard.h"
#include "osl/applyMove.h"
#include <boost/random/mersenne_twister.hpp>
#include <boost/random/uniform_int.hpp>
#include <algorithm>
#include <iostream>

osl::record::opening::
WinCountBook::WinCountBook(const char *filename)
  : ifs(filename)
{
  nStates=readInt();
}

osl::record::opening::
WinCountBook::~WinCountBook()
{
}

int osl::record::opening::
WinCountBook::readInt()
{
  int ret=0;
  char cs[4];
  ifs.read(cs,4);
  for (int i=0;i<4;i++) {
    ret = (ret<<8)|(cs[i]&255);
  }
  return ret;
}

void osl::record::opening::
WinCountBook::seek(int offset)
{
  ifs.seekg(offset,std::ios::beg);
}

osl::vector<osl::record::opening::OBMove> osl::record::opening::
WinCountBook::getMoves(int stateIndex)
{
  assert(stateIndex >= 0);
  seek(4+16*stateIndex+8);
  int nMoves=readInt();
  int moveIndex=readInt();
  seek(4+16*nStates+8*moveIndex);
  vector<OBMove> moves;
  moves.reserve(nMoves);
  for(int i=0;i<nMoves;i++)
  {
    Move move=Move::makeDirect(readInt());
    int stateIndex=readInt();
    moves.push_back(OBMove(move,stateIndex));
  }
  return moves;
}

int osl::record::opening::
WinCountBook::getWinCount(int stateIndex)
{
  seek(4+16*stateIndex);
  return readInt();
}

int osl::record::opening::
WinCountBook::getLoseCount(int stateIndex)
{
  seek(4+16*stateIndex+4);
  return readInt();
}

osl::record::opening::
OpeningBookTracer::~OpeningBookTracer()
{
}

osl::record::opening::
WinCountTracer::WinCountTracer(WinCountBook& b, int r, bool v)
  : book(b), state_index(0), turn(BLACK), randomness(r), verbose(v)
{
  if (randomness < 0)
    randomness = 0;
}

void osl::record::opening::
WinCountTracer::update(Move move)
{
  state_stack.push(state_index);
  if (move.player() == turn)
  {
    changeTurn(turn);
    vector<OBMove> moves = book.getMoves(state_index);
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

void osl::record::opening::
WinCountTracer::popMove()
{
  state_index = state_stack.top();
  state_stack.pop();
}

osl::Move osl::record::opening::
WinCountTracer::
selectMove() const
{
  static boost::mt11213b generator(random());
  assert(randomness >= 0);

  int maxWin = -1, maxIndex = -1;
  vector<OBMove> moves = book.getMoves(state_index);
  
  for (size_t index=0; index<moves.size(); ++index)
  {
    Move move=moves[index].getMove();
    const int curIndex = moves[index].getStateIndex();
    const int winNum = book.getWinCount(curIndex) + (generator() % randomness);
    const int loseNum = book.getLoseCount(curIndex) + (generator() % randomness);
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

namespace osl
{
  namespace record
  {
    namespace opening
    {
      std::ostream& operator<<(std::ostream& os, const WMove& w)
      {
	osl::record::writeInt(os, osl::record::opening::OMove(w.getMove()));
	osl::record::writeInt(os, w.getStateIndex());
	osl::record::writeInt(os, w.getWeight());
	return os;
      }

      std::istream& operator>>(std::istream& is, WMove& w)
      {
	w.move = OMove(readInt(is)).operator Move();
	w.stateIndex = readInt(is);
	w.weight = readInt(is);
	return is;
      }
    }
  }
}


osl::record::opening::
WeightedBook::WeightedBook(const char *filename)
  : ifs(filename)
{
#ifndef NDEBUG
  int version = 
#endif
    readInt(ifs);
  assert(version == 1);
  nStates = osl::record::readInt(ifs);
  nMoves = osl::record::readInt(ifs);
  startState = osl::record::readInt(ifs);
}

osl::record::opening::
WeightedBook::~WeightedBook()
{
}

void osl::record::opening::
WeightedBook::seek(int offset)
{
  ifs.seekg(offset,std::ios::beg);
}

osl::vector<osl::record::opening::WMove> osl::record::opening::
WeightedBook::getMoves(int stateIndex)
{
  assert(stateIndex >= 0);
  seek(HEADER_SIZE + STATE_SIZE * stateIndex);
  int moveIndex=readInt(ifs);
  int nWMoves=readInt(ifs);
  seek(HEADER_SIZE + STATE_SIZE * nStates + MOVE_SIZE * moveIndex);
  vector<WMove> moves;
  moves.reserve(nWMoves);
  for(int i=0;i<nWMoves;i++)
  {
    Move move=Move::makeDirect(readInt(ifs));
    int stateIndex=readInt(ifs);
    int weight = readInt(ifs);
    moves.push_back(WMove(move,stateIndex,weight));
  }
  return moves;
}

osl::SimpleState osl::record::opening::
WeightedBook::getBoard(int stateIndex)
{
  seek(HEADER_SIZE + STATE_SIZE * nStates + MOVE_SIZE * nMoves
       + BOARD_SIZE * stateIndex);
  CompactBoard board;
  ifs >> board;
  return board.getState();
}

void osl::record::opening::
WeightedBook::validate()
{
  {
    osl::SimpleState state(osl::HIRATE);
    osl::SimpleState start = getBoard(startState);
    assert(state == start);
  }

  bool visited[nStates];
  for (int i = 0; i < nStates; i++)
  {
    visited[i] = false;
  }

  osl::vector<int> stateToCheck;
  stateToCheck.push_back(startState);
  visited[startState] = true;

  while (!stateToCheck.empty())
  {
    const int index = stateToCheck.back();
    stateToCheck.pop_back();
    osl::SimpleState state = getBoard(index);
    osl::vector<osl::record::opening::WMove> moves = getMoves(index);
    for (size_t i = 0; i < moves.size(); i++)
    {
      osl::SimpleState newState(state);
      osl::ApplyMoveOfTurn::doMove(newState, moves[i].getMove());
      const int nextIndex = moves[i].getStateIndex();
      if (nextIndex == 369)
	std::cout << newState << std::endl;

      osl::SimpleState stateInFile = getBoard(nextIndex);
      assert(newState == stateInFile);
      if (!visited[nextIndex])
      {
	stateToCheck.push_back(nextIndex);
	visited[nextIndex] = true;
      }
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
