#ifndef _MOVE_LOG_PROB_VECTOR_H
#define _MOVE_LOG_PROB_VECTOR_H
#include "osl/moveLogProb.h"
#include "osl/fixedCapacityVector.h"
#include <iosfwd>
namespace osl
{
  class MoveLogProbVector : public FixedCapacityVector<MoveLogProb,MoveMax>
  {
    typedef FixedCapacityVector<MoveLogProb,MoveMax> base_t;
  public:
    void add(Move move,int prob) {
      base_t::add(MoveLogProb(move,prob));
    }
    void add(const MoveLogProb& move) {
      base_t::add(move);
    }
  };
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv);

} 
#endif // _MOVE_LOG_PROB_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
