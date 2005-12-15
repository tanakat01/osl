#ifndef _PTYPE_LIST_TCC
#define _PTYPE_LIST_TCC

#include "osl/ptypeList.h"
#include <iostream>

template<osl::Ptype T,class U>
void osl::ptl::PtypeList<T,U>::show(std::ostream& os)
{
  os << "(" << value << " ";
  Tail::show(os);
  os << ")";
}

#endif /* _PTYPE_LIST_TCC */

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

