#ifndef OSL_PTYPEOPOSITIONVECTOR_H
#define OSL_PTYPEOPOSITIONVECTOR_H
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
     */
    void sort();
  };
  } // namespace container
  using container::PtypeOPositionVector;
} // namespace osl
#endif // OSL_PTYPEOPOSITIONVECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; coding:utf-8
// ;;; End:
