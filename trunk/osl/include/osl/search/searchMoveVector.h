#ifndef SEARCHMOVE_VECTOR_H
#define SEARCHMOVE_VECTOR_H

#include "osl/move.h"
#include "osl/misc/fixedCapacityVector.h"
#include <iosfwd>

namespace osl
{
  namespace search
  {
    class SearchMove;
    typedef FixedCapacityVector<const SearchMove*,Move::MaxUniqMoves> 
    SearchMoveVectorBase;

    class SearchMoveVector : public SearchMoveVectorBase
    {
      typedef SearchMoveVectorBase base_t;
    public:
      void push_back(const SearchMove* move) {
	base_t::push_back(move);
      }
      /**
       * 点数の良い順にsort 
       * @param threshold 閾値前回の点数が記録されていない手の参考にする
       */
      template <Player P>
      void sortByValue(int threshold);
      /** 確率が高い順にsort */
      void sortByProbability();
      /** 確率が低い順にsort */
      void sortByProbabilityReverse();
    };
    std::ostream& operator<<(std::ostream& os,const SearchMoveVector& mv);

  } // namespace search
} // namespace osl
#endif // SEARCHMOVE_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
