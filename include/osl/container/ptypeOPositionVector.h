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
     * 塔及笠襖及凝今中賜卞岈太贅尹月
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
