/* probTable.tcc
 */
#ifndef _PROBTABLE_TCC
#define _PROBTABLE_TCC

#include "osl/category/probTable.h"
#include "osl/category/categoryTraits.h"

#include <algorithm>
#include <string>
#include <iostream>
#include <cstdio>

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
interpolate()
{
  for (size_t i=0; i<indexMax(); ++i)
  {
    if (prob[i] == 0)
    {
      // 0 だったらほとんど指さない
      prob[i] = CategoryTraits::maxProb();
    }
  }
}

template <size_t IndexMax>
void osl::category::ProbTable<IndexMax>::
init(const char *filename)
{
  std::cerr << "loading " << filename << "\n";
  min = CategoryTraits::maxProb();
  FILE *fp = fopen(filename, "r");
  if (! fp)
    goto error;

  for (size_t i=0; i<indexMax(); ++i)
  {
    int val;
    if (fscanf(fp, "%d", &val) < 1)
      goto error;
    if (val)
      min = std::min(min, val);
    prob[i] = val;
  }
  interpolate();
  for (size_t i=0; i<indexMax(); ++i)
  {
    if (prob[i] == 0)
      std::cerr << i << " th elem is 0 in " << filename << "\n";
  }
  goto close;
error:
  {
    std::cerr << "read failure in PieceValueTable::init"
	      << "\n" << filename << "\n";
  }
close:
  fclose(fp);
}

#endif /* _PROBTABLE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
