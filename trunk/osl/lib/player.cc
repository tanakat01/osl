#include <osl/player.h>
namespace osl{

std::ostream& operator<<(std::ostream& os,Player player){
  if(player==BLACK)
    return os << "+";
  else
    return os << "-";
}

} // namespace osl
