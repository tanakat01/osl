/* ratingEnv.h
 */
#ifndef _RATINGENV_H
#define _RATINGENV_H

#include "osl/container/moveStack.h"
#include "osl/container/position8.h"

namespace osl
{
  namespace rating
  {
    struct RatingEnv
    {
      MoveStack history;
      Position8 sendoffs;
    };
  }
  using rating::RatingEnv;
}

#endif /* _RATINGENV_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
