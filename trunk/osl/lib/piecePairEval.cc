/* piecePairEval.cc
 */
#include "osl/piecePairEval.h"
#include <algorithm>
#include <fstream>

namespace osl
{
  const PiecePairEvalTable piecePairEvalTable;
}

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

void osl::PiecePairEvalTable::loadFromTextFile(const char *filename) const
{
  std::ifstream is(filename);
  for (unsigned int i=0; i<maxPairIndex; ++i)
  {
    is >> values[i];
  }
  if (! is)
  {
    std::cerr << "PiecePairEvalTable read error\n";
    abort();
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
