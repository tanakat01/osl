/* offset32.cc
 */
#include "osl/offset32.h"

bool osl::
Offset32::isValid() const
{
  return Offset32::MIN <=offset32 && offset32 <= Offset32::MAX;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
