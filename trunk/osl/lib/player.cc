#include "player.h"
std::ostream& operator<<(std::ostream& os,Player player){
  if(player==BLACK)
    return os << "+";
  else
    return os << "-";
}
