#include "osl/trace.h"
OSL_TRACE;

#include "osl/player.h"
#include <iostream>

bool osl::isValid(Player player)
{
  return player==BLACK || player==WHITE; 
}

std::ostream& osl::operator<<(std::ostream& os,Player player)
{
  if(player==BLACK)
    return os << "+";
  else
    return os << "-";
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
