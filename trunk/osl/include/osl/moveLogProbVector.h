#ifndef _MOVE_LOG_PROB_VECTOR_H
#define _MOVE_LOG_PROB_VECTOR_H
#include "osl/moveLogProb.h"

#include "osl/fixedCapacityVector.h"
#include <algorithm>
#include <iosfwd>

namespace osl
{
  typedef FixedCapacityVector<MoveLogProb,MoveMax> MoveLogProbVectorBase;
  struct LogProbLess
  {
    bool operator()(const MoveLogProb& l, const MoveLogProb& r) const
    {
      return l.getLogProb() < r.getLogProb();
    }
  };

  class MoveLogProbVector : public MoveLogProbVectorBase
  {
    typedef MoveLogProbVectorBase base_t;
  public:
    void add(Move move,int prob) {
      base_t::add(MoveLogProb(move,prob));
    }
    void add(const MoveLogProb& move) {
      base_t::add(move);
    }
    void sortByProbability()
    {
      // std::stable_sort(begin(), end(), LogProbLess());
      // need safty check: 
      std::sort(begin(), end(), LogProbLess());
    }
  };
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv);

} 
#endif // _MOVE_LOG_PROB_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
