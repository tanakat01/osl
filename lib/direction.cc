#include <osl/direction.h>
namespace osl{

  const Offset DirectionTable::offsets[DIRECTION_SIZE]={
    DirectionTraits<static_cast<Direction>(0)>::blackOffset,
    DirectionTraits<static_cast<Direction>(1)>::blackOffset,
    DirectionTraits<static_cast<Direction>(2)>::blackOffset,
    DirectionTraits<static_cast<Direction>(3)>::blackOffset,
    DirectionTraits<static_cast<Direction>(4)>::blackOffset,
    DirectionTraits<static_cast<Direction>(5)>::blackOffset,
    DirectionTraits<static_cast<Direction>(6)>::blackOffset,
    DirectionTraits<static_cast<Direction>(7)>::blackOffset,
    DirectionTraits<static_cast<Direction>(8)>::blackOffset,
    DirectionTraits<static_cast<Direction>(9)>::blackOffset,
    DirectionTraits<static_cast<Direction>(10)>::blackOffset,
    DirectionTraits<static_cast<Direction>(11)>::blackOffset,
    DirectionTraits<static_cast<Direction>(12)>::blackOffset,
    DirectionTraits<static_cast<Direction>(13)>::blackOffset,
    DirectionTraits<static_cast<Direction>(14)>::blackOffset,
    DirectionTraits<static_cast<Direction>(15)>::blackOffset,
    DirectionTraits<static_cast<Direction>(16)>::blackOffset,
    DirectionTraits<static_cast<Direction>(17)>::blackOffset
  };

  DirectionTable directionTable;

  std::ostream& operator<<(std::ostream& os,const Direction d){
    static char* names[]={
      "UL","U","UR","L","R","DL","D","DR","UUL","UUR","LONG_UL",
      "LONG_U","LONG_UR","LONG_L","LONG_R","LONG_DL","LONG_D","LONG_DR"
    };
    return os << names[static_cast<int>(d)];
  }

}
