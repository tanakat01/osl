/* piecePairEval.cc
 */
#include "osl/piecePairEval.h"
#include <algorithm>
#include <fstream>

osl::PiecePairEvalTable::PiecePairEvalTable()
{
  std::fill(values, values+maxPairIndex, 0);
}

#if 0
osl::PiecePairEvalTable::PiecePairEvalTable(const char *filename)
{
}
#endif

osl::PiecePairEvalTable::~PiecePairEvalTable()
{
}

void osl::PiecePairEvalTable::writeInTextFile(const char *filename) const
{
  std::ofstream os(filename);
  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    os << values[i] << ' ';
    if (i % 82 == 0)
      os << '\n';
  }
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
