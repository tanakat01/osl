/* checkMoveVector.h
 */
#ifndef OSL_CHECKMOVEVECTOR_H
#define OSL_CHECKMOVEVECTOR_H
#include "osl/move.h"
#include "osl/misc/fixedCapacityVector.h"

namespace osl
{
  namespace checkmate
  {
    enum { CheckOrEscapeMaxUniqMoves = Move::MaxUniqMoves/4 }; // 150
    struct CheckMoveVector : public FixedCapacityVector<Move,CheckOrEscapeMaxUniqMoves> 
    {
    };
  }
}

#endif /* OSL_CHECKMOVEVECTOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
