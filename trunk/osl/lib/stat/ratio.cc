/* ratio.cc
 */
#include "osl/stat/ratio.h"
#include <iostream>

osl::stat::Ratio::~Ratio()
{
  if (name && ave.numElements())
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
