/* piecePairEval.cc
 */
#include "osl/piecePairEval.h"
#include <boost/static_assert.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>

namespace osl
{
  const PiecePairEvalTable piecePairEvalTable;

  BOOST_STATIC_ASSERT(PiecePairEvalTable::maxPtypeOIndex == 32);
  // roundup が 2^n かつ 2 以上であることの確認
  BOOST_STATIC_ASSERT((PiecePairEval::ROUND_UP & (PiecePairEval::ROUND_UP-1))
		      == 0);
  BOOST_STATIC_ASSERT(PiecePairEval::ROUND_UP >= 2);
}

osl::PiecePairEvalTable::PiecePairEvalTable()
{
  values.clear();
}

osl::PiecePairEvalTable::~PiecePairEvalTable()
{
}

void osl::PiecePairEvalTable::writeInBinaryFile(const char *filename) const
{
  std::ofstream os(filename);
  os.write(reinterpret_cast<const char*>(values.begin()), sizeof(values));
}

bool osl::PiecePairEvalTable::
loadFromBinaryFile(const char *filename) const
{
  std::cerr << "PiecePairEvalTable loading  " << filename << "\n";
  std::ifstream is(filename);
  is.read(reinterpret_cast<char*>(values.begin()), sizeof(values));
  if (! is)
    return false;

  return true;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
