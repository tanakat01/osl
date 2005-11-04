/* pool_allocator.cc
 */
#include "osl/stl/pool_allocator.h"
#include <stdexcept>
#include <iostream>

#ifdef USE_GPL_POOL_ALLOCATOR
const int osl::stl::gpl_pool_allocator_used=1;
#else
const int osl::stl::gpl_pool_allocator_used=0;
#endif

osl::stl::
ConsistencyCheck::ConsistencyCheck(int value)
{
  if (value != gpl_pool_allocator_used)
  {
    const char *error = "compile option error! USE_GPL_POOL_ALLOCATOR inconsistency";
    std::cerr << error << "\n";
    throw std::logic_error(error);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
