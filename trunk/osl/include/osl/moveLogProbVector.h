#ifndef _MOVE_LOG_PROB_VECTOR_H
#define _MOVE_LOG_PROB_VECTOR_H
#include "osl/moveLogProb.h"

#define SORTED_MOVELOGPROBVECTOR
#ifdef SORTED_MOVELOGPROBVECTOR
#  include <set>
#else
#  include "osl/fixedCapacityVector.h"
#endif
#include <iosfwd>

namespace osl
{
#ifdef SORTED_MOVELOGPROBVECTOR
  struct LogProbLess
  {
    bool operator()(const MoveLogProb& l, const MoveLogProb& r) const
    {
      return l.getLogProb() < r.getLogProb();
    }
  };
  typedef std::multiset<MoveLogProb, LogProbLess> MoveLogProbVectorBase;
#else
  typedef FixedCapacityVector<MoveLogProb,MoveMax> MoveLogProbVectorBase;
#endif
  class MoveLogProbVector : public MoveLogProbVectorBase
  {
    typedef MoveLogProbVectorBase base_t;
  public:
    void add(Move move,int prob) {
#ifdef SORTED_MOVELOGPROBVECTOR
      base_t::insert(MoveLogProb(move,prob));
#else
      base_t::add(MoveLogProb(move,prob));
#endif
    }
    void add(const MoveLogProb& move) {
#ifdef SORTED_MOVELOGPROBVECTOR
      base_t::insert(move);
#else
      base_t::add(move);
#endif
    }
  };
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv);

} 
#endif // _MOVE_LOG_PROB_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
