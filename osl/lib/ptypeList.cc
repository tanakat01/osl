/* ptypeList.cc
 */
#include "osl/ptypeList.h"
#include <iostream>
void osl::ptl::NullPtype::show(std::ostream& os)
{
  os << "()";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
