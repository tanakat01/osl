#include "osl/record/openingBook.h"
#include <boost/random/mersenne_twister.hpp>
#include <boost/random/uniform_int.hpp>
#include <algorithm>
#include <iostream>

osl::record::
OpeningBook::OpeningBook(const char *filename)
  : ifs(filename)
{
  nStates=readInt();
}

osl::record::
OpeningBook::~OpeningBook()
{
}

int osl::record::
OpeningBook::readInt()
{
  int ret=0;
  char cs[4];
  ifs.read(cs,4);
  for (int i=0;i<4;i++) {
    ret = (ret<<8)|(cs[i]&255);
  }
  return ret;
}

void osl::record::
OpeningBook::seek(int offset)
{
  ifs.seekg(offset,std::ios::beg);
}

osl::vector<osl::record::OBMove> osl::record::
OpeningBook::getMoves(int stateIndex)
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
    Move move=static_cast<Move>(readInt());
    int stateIndex=readInt();
    moves.push_back(OBMove(move,stateIndex));
  }
  return moves;
}

int osl::record::
OpeningBook::getWinCount(int stateIndex)
{
  seek(4+16*stateIndex);
  return readInt();
}

int osl::record::
OpeningBook::getLoseCount(int stateIndex)
{
  seek(4+16*stateIndex+4);
  return readInt();
}

osl::record::
OpeningBookTracer::OpeningBookTracer(OpeningBook& b)
  : book(b), stateIndex(0)
{
}

void osl::record::
OpeningBookTracer::update(Move move)
{
  vector<OBMove> moves = book.getMoves(stateIndex);
  for (size_t i=0; i<moves.size(); i++)
  {
    if(moves[i].getMove() == move)
    {
      stateIndex=moves[i].getStateIndex();
      return;
    }
  }
  stateIndex = -1;
}

osl::Move osl::record::
OpeningBookTracer::
selectMove(Player turn, bool verbose, int randomness) const
{
  static boost::mt11213b generator(random());
  assert(randomness >= 0);
  if (randomness < 0)
    randomness = 0;
  boost::uniform_int<boost::mt11213b> random(generator, 0, randomness);

  int maxWin = -1, maxIndex = -1;
  vector<OBMove> moves = book.getMoves(stateIndex);
  
  for (size_t index=0; index<moves.size(); ++index)
  {
    Move move=moves[index].getMove();
    const int curIndex = moves[index].getStateIndex();
    const int winNum = book.getWinCount(curIndex) + random();
    const int loseNum = book.getLoseCount(curIndex) + random();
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
  return MOVE_INVALID;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
