#include "osl/search/searchMoveVector.h"
#include "osl/search/searchMove.h"
#include <algorithm>
#include <iostream>

std::ostream& osl::search::operator<<(std::ostream& os,
				      SearchMoveVector const& mv)
{
  os<< "SearchMoveVector" << std::endl;
  for (SearchMoveVector::const_iterator p=mv.begin(); p!=mv.end(); ++p)
  {
    os << (*p)->moveLogProb() << " " << (*p)->record << std::endl;
  }
  return os << std::endl;
}

namespace osl
{
  namespace search
  {
    template <bool isLess>
    struct LogProbCompare
    {
      bool operator()(const SearchMove *l, const SearchMove *r) const
      {
	if (isLess)
	  return l->getLogProb() < r->getLogProb();
	else
	  return l->getLogProb() > r->getLogProb();
      }
    };
  }
}

void osl::search::
SearchMoveVector::sortByProbability()
{
  std::sort(begin(), end(), LogProbCompare<true>());
}
void osl::search::
SearchMoveVector::sortByProbabilityReverse()
{
  std::sort(begin(), end(), LogProbCompare<false>());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
