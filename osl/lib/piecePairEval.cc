/* piecePairEval.cc
 */
#include "osl/piecePairEval.h"
#include <algorithm>
#include <cmath>
#define USE_STDIO
#ifdef USE_STDIO
#  include <cstdio>
#else
#  include <fstream>
#endif

namespace osl
{
  const PiecePairEvalTable piecePairEvalTable;
}

osl::PiecePairEvalTable::PiecePairEvalTable()
{
  std::fill(values, values+maxPairIndex, 0);
}

osl::PiecePairEvalTable::~PiecePairEvalTable()
{
}

void osl::PiecePairEvalTable::writeInTextFile(const char *filename) const
{
#ifdef USE_STDIO
  assert(maxPairIndex % 2 == 0);
  FILE *fp = fopen(filename,"w");
  for (unsigned int i=0; i<maxPairIndex; i+=2)
  {
    fprintf(fp, "%d %d ", values[i], values[i+1]);
    
    if ((i+1) % 82 == 81)
      fprintf(fp, "\n");
  }
  fclose(fp);
#else
  std::ofstream os(filename);
  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    os << values[i] << ' ';
    if (i % 82 == 81)
      os << '\n';
  }
#endif
}

bool osl::PiecePairEvalTable::
loadFromTextFile(const char *filename, 
		 int sameOwnerPairBonus, int sameOwnerPairBonusOffBoard, 
		 int differentOwnerAdjustment, int differentOwnerAdjustmentOffBoard
  ) const
{
  int absMax = 0;
  double average = 0;
  int nonZeroEntries = 0;

  std::cerr << "PiecePairEvalTable loading  " << filename << "\n";
#ifdef USE_STDIO
  FILE *fp = fopen(filename,"r");
  if (! fp)
    return false;
  assert(maxPairIndex % 4 == 0);
  for (unsigned int i=0; i<maxPairIndex; i+=8)
  {
    if (fscanf(fp, "%d %d %d %d %d %d %d %d",
	       &values[i], &values[i+1], &values[i+2], &values[i+3],
	       &values[i+4], &values[i+5], &values[i+6], &values[i+7])
	!= 8)
      return false;
  }
  fclose(fp);
#else
  std::ifstream is(filename);
  if (! is)
    return false;
  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    is >> values[i];
  }
  if (! is)
  {
    std::cerr << "PiecePairEvalTable read error\n";
    return false;
  }
#endif

  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    if (values[i])
    {
      int sign = (values[i] >= 0) ? 1 : -1;
      values[i] = sign*std::max(/*1*/0, static_cast<int>(log(abs(values[i])))); 
    }
    // スケーリングのための統計情報 avarage は必要ないが参考に
    // piecePairStat に移すべき
    const int absVal = abs(values[i]);
    if (absMax < absVal)
      absMax = absVal;
    const double diff = values[i] - average;
    average += diff/(i+1);
    if (values[i])
    {
      ++nonZeroEntries;
    }
  }

  std::cerr << "absolute max " << absMax << "\n";
  std::cerr << "     average " << average << "\n";
  std::cerr << "   non-zeros " << nonZeroEntries 
	    << " / " << maxPairIndex << " = " << (double)nonZeroEntries/maxPairIndex << "\n";
  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    if (values[i] % 2)
    {
      if (values[i] > 0)
	values[i] += 1;
      else
	values[i] -= 1;
    }
  }
  if ((! sameOwnerPairBonus)
      && (! sameOwnerPairBonusOffBoard)
      && (! differentOwnerAdjustment)
      && (! differentOwnerAdjustmentOffBoard))
    return true;

  std::cerr << "adjusting weights by " << sameOwnerPairBonus 
	    << " " << sameOwnerPairBonusOffBoard
	    << " " << differentOwnerAdjustment
	    << " " << differentOwnerAdjustmentOffBoard
	    << "\n";
  for (int x=1; x<=9; ++x)
  {
    for (int y=1; y<=9; ++y)
    {
      const Position pos1 = newPosition(x,y);
      for (int x2=x; x2<=9; ++x2)
      {
	for (int y2=y; y2<=9; ++y2)
	{
	  const Position pos2 = newPosition(x2,y2);
	  for (int p1=PPAWN; p1<=PTYPE_MAX; ++p1)
	  {
	    Ptype ptype1=static_cast<Ptype>(p1);
	    for (int p2=PPAWN; p2<=PTYPE_MAX; ++p2)
	    {
	      Ptype ptype2=static_cast<Ptype>(p2);
	      const unsigned int b1 = PiecePairEvalTable::indexOf(BLACK,pos1,ptype1);
	      const unsigned int b2 = PiecePairEvalTable::indexOf(BLACK,pos2,ptype2);
	      values[indexOf(b1,b2)] += sameOwnerPairBonus;
	      values[indexOf(b2,b1)] += sameOwnerPairBonus;
	      
	      const unsigned int w1 = PiecePairEvalTable::indexOf(WHITE,pos1,ptype1);
	      const unsigned int w2 = PiecePairEvalTable::indexOf(WHITE,pos2,ptype2);
	      values[indexOf(w1,w2)] += -sameOwnerPairBonus;
	      values[indexOf(w2,w1)] += -sameOwnerPairBonus;

	      if (values[indexOf(b1,w2)] > 0)
	      {
		values[indexOf(b1,w2)] += differentOwnerAdjustment;
		values[indexOf(w2,b1)] += differentOwnerAdjustment;
	      }
	      else if (values[indexOf(b1,w2)] , 0)
	      {
		values[indexOf(b1,w2)] -= differentOwnerAdjustment;
		values[indexOf(w2,b1)] -= differentOwnerAdjustment;
	      }
	    } // p2
	  } // p1
	} // y2
      } // x2
      for (int p1=PPAWN; p1<=PTYPE_MAX; ++p1)
      {
	Ptype ptype1=static_cast<Ptype>(p1);
	for (int p2=PPAWN; p2<=PTYPE_MAX; ++p2)
	{
	  Ptype ptype2=static_cast<Ptype>(p2);
	  const unsigned int b1 = PiecePairEvalTable::indexOf(BLACK,pos1,ptype1);
	  const unsigned int b2 = PiecePairEvalTable::indexOf(BLACK,OFFBOARD,ptype2);
	  values[indexOf(b1,b2)] += sameOwnerPairBonusOffBoard;
	  values[indexOf(b2,b1)] += sameOwnerPairBonusOffBoard;

	  const unsigned int w1 = PiecePairEvalTable::indexOf(WHITE,pos1,ptype1);
	  const unsigned int w2 = PiecePairEvalTable::indexOf(WHITE,OFFBOARD,ptype2);
	  values[indexOf(w1,w2)] += -sameOwnerPairBonusOffBoard;
	  values[indexOf(w2,w1)] += -sameOwnerPairBonusOffBoard;

	  if (values[indexOf(b1,w2)] > 0)
	  {
	    values[indexOf(b1,w2)] += differentOwnerAdjustmentOffBoard;
	    values[indexOf(w2,b1)] += differentOwnerAdjustmentOffBoard;
	  }
	  else if (values[indexOf(b1,w2)] , 0)
	  {
	    values[indexOf(b1,w2)] -= differentOwnerAdjustmentOffBoard;
	    values[indexOf(w2,b1)] -= differentOwnerAdjustmentOffBoard;
	  }
	} // p2
      } // p1
      
    } // y1
  } // x1
  
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
