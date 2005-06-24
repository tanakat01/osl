#include "osl/move_classifier/blockLongEffect.h"

namespace osl
{
  // explicit template instantiation
  template struct move_classifier::BlockLongEffect<BLACK,ROOK>;
  template struct move_classifier::BlockLongEffect<WHITE,ROOK>;
  template struct move_classifier::BlockLongEffect<BLACK,BISHOP>;
  template struct move_classifier::BlockLongEffect<WHITE,BISHOP>;
  template struct move_classifier::BlockLongEffect<BLACK,LANCE>;
  template struct move_classifier::BlockLongEffect<WHITE,LANCE>;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
