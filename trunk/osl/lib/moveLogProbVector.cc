#include "osl/moveLogProbVector.h"
#include <algorithm>
#include <iostream>

namespace osl
{
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv){
    os<< "LogProbVector" << std::endl;
    for(MoveLogProbVector::const_iterator p=mv.begin(); p!=mv.end(); ++p)
    {
      os << *p << std::endl;
    }
    return os << std::endl;
  }

  struct LogProbLess
  {
    bool operator()(const MoveLogProb& l, const MoveLogProb& r) const
    {
      return l.getLogProb() < r.getLogProb();
    }
  };

  void MoveLogProbVector::sortByProbability()
  {
    std::sort(begin(), end(), LogProbLess());
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
