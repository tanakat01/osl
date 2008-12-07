/* ratio.cc
 */
#include "osl/stat/ratio.h"
#include <iostream>

osl::stat::Ratio::~Ratio()
{
  if (show_on_destructor
#ifdef SHOW_RATIO
      || (name && ave.numElements())
#endif
    )
  {
    std::cerr << name << " " << ratio() 
	      << " " << static_cast<int>(ave.numElements() * ratio())
	      << " / " << ave.numElements() << "\n";
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
