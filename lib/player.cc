#include <osl/player.h>
#include <iostream>

namespace osl{

std::ostream& operator<<(std::ostream& os,Player player){
  if(player==BLACK)
    return os << "+";
  else
    return os << "-";
}

} // namespace osl
