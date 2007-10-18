#ifndef _MOVE_LOG_PROB_VECTOR_H
#define _MOVE_LOG_PROB_VECTOR_H
#include "osl/moveLogProb.h"

#include "osl/misc/fixedCapacityVector.h"
#include <iosfwd>

namespace osl
{
  namespace container
  {
  typedef FixedCapacityVector<MoveLogProb,Move::MaxUniqMoves> MoveLogProbVectorBase;

  class MoveLogProbVector : public MoveLogProbVectorBase
  {
    typedef MoveLogProbVectorBase base_t;
  public:
    void push_back(Move move,int prob) {
      base_t::push_back(MoveLogProb(move,prob));
    }
    void push_back(const MoveLogProb& move) {
      base_t::push_back(move);
    }
    template <class RangeIterator>
    void push_back(const RangeIterator& first, const RangeIterator& last)
    {
      MoveLogProbVectorBase::push_back(first, last);
    }
    /** ³ÎÎ¨¤¬¹â¤¤½ç¤Ësort */
    void sortByProbability();
    /** ³ÎÎ¨¤¬Äã¤¤½ç¤Ësort */
    void sortByProbabilityReverse();
    const MoveLogProb* find(Move) const;
  };
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv);
  bool operator==(const MoveLogProbVector& l, const MoveLogProbVector& r);

  } // namespace container
  using container::MoveLogProbVector;
} // namespace osl
#endif // _MOVE_LOG_PROB_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
