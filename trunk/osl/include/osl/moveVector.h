#ifndef _MOVE_VECTOR_H
#define _MOVE_VECTOR_H
#include "osl/move.h"
#include "osl/fixedCapacityVector.h"
#include <iosfwd>
namespace osl
{
  class MoveVector : public FixedCapacityVector<Move,MoveMax>
  {
  };
  std::ostream& operator<<(std::ostream& os,MoveVector const& mv);
} 
#endif // _MOVE_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
