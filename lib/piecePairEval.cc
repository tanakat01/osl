/* piecePairEval.cc
 */
#include "osl/piecePairEval.h"
#include <algorithm>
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

bool osl::PiecePairEvalTable::loadFromTextFile(const char *filename) const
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
  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
