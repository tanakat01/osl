/* probTable.tcc
 */
#ifndef _PROBTABLE_TCC
#define _PROBTABLE_TCC

#include "osl/category/probTable.h"
#include "osl/category/categoryTraits.h"

#include <algorithm>
#include <string>
#include <iostream>
#include <fstream>
#include <stdexcept>

template <size_t IndexMax>
osl::category::ProbTable<IndexMax>::
ProbTable(const char *oslHome, const char *name)
{
  std::string path(oslHome);
  path += "/nodist/data/category/";
  path += name;
  path += ".txt";
  init(path.c_str());
}

template <size_t IndexMax>
osl::category::ProbTable<IndexMax>::
ProbTable()
{
  std::fill(prob.begin(), prob.end(), CategoryTraits::maxProb());
}

template <size_t IndexMax>
void osl::category::ProbTable<IndexMax>::
init(const char *filename)
{
  std::cerr << "loading " << filename << "\n";
  int lastVal = CategoryTraits::maxProb();
  min = lastVal;
  std::ifstream is(filename);
  for (size_t i=0; i<indexMax(); ++i)
  {
    int val;
    is >> val;
    if (val)			// 0 だったら前の値を使用する方針で
    {
      lastVal = val;
      min = std::min(min, lastVal);
    }
    prob[i] = lastVal;
  }
  if (! is)
  {
    const char *msg = "read failure in PieceValueTable::init";
    std::cerr << msg << "\n" << filename << "\n";
    throw std::runtime_error(msg);
  }
}

#endif /* _PROBTABLE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
