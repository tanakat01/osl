#include "osl/trace.h"
OSL_TRACE;

/* ratio.cc
 */
#include "osl/stat/ratio.h"
#include <iostream>

osl::stat::Ratio::~Ratio()
{
#ifdef SHOW_RATIO
  if (name && ave.numElements())
  {
    std::cerr << name << " " << ratio() 
	      << " " << static_cast<int>(ave.numElements() * ratio())
	      << " / " << ave.numElements() << "\n";
  }
#endif
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
