#ifndef _PTYPEOPOSITIONVECTOR_H
#define _PTYPEOPOSITIONVECTOR_H
#include "osl/piece.h"
#include "osl/misc/fixedCapacityVector.h"
#include <utility>
namespace osl
{
  namespace container
  {
  class PtypeOPositionVector
    : public FixedCapacityVector<std::pair<PtypeO,Position>,Piece::SIZE>
  {
  public:
    /**
     * 駒の価値の小さい順に並び替える
     * 成っているかに関わらず 歩香桂銀金角飛王
     */
    void sort();
  };
  } // namespace container
  using container::PtypeOPositionVector;
} // namespace osl
#endif // _PTYPEOPOSITIONVECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
