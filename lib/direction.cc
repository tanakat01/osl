#include <osl/direction.h>
namespace osl{
DirectionTable directionTable;

std::ostream& operator<<(std::ostream& os,Direction d){
  static char* names[]={
    "UL","U","UR","L","R","DL","D","DR","UUL","UUR","LONG_UL",
    "LONG_U","LONG_UR","LONG_L","LONG_R","LONG_DL","LONG_D","LONG_DR"
  };
  return os << names[static_cast<int>(d)];
}
}
