#include "osl/direction.h"
#include <iostream>

namespace osl{

  const CArray<Offset,DIRECTION_SIZE> DirectionTable::offsets = { {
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
  } };

  DirectionTable directionTable;

  std::ostream& operator<<(std::ostream& os,const Direction d){
    static char* names[]={
      "UL","U","UR","L","R","DL","D","DR","UUL","UUR","LONG_UL",
      "LONG_U","LONG_UR","LONG_L","LONG_R","LONG_DL","LONG_D","LONG_DR"
    };
    return os << names[static_cast<int>(d)];
  }
}

void osl::DirectionTable::setDirections(Offset offset,Direction dir){
  Offset offset1=offset;
  for(int i=1;i<=8;i++){
    assert(-((8*BOARD_WIDTH)+8)<=offset1 && offset1<=8*BOARD_WIDTH+8);
    directions[static_cast<int>(offset1)+8*BOARD_WIDTH+8]=dir;
    shortOffsets[static_cast<int>(offset1)+8*BOARD_WIDTH+8]=offset;
    shortOffsetsNotKnight[static_cast<int>(offset1)+8*BOARD_WIDTH+8]=offset;
    offset1+=offset;
  }
}
void osl::DirectionTable::init(){
#if 0
    std::fill(directions.begin(),directions.end(),static_cast<Direction>(0));
    std::fill(shortOffsetsNotKnight.begin(),shortOffsetsNotKnight.end(),OFFSET_ZERO);
#endif
    directions.clear();
    shortOffsetsNotKnight.clear();

    setDirections(DirectionTraitsGen<LONG_UL>::blackOffset,LONG_UL);
    setDirections(DirectionTraitsGen<LONG_U>::blackOffset,LONG_U);
    setDirections(DirectionTraitsGen<LONG_UR>::blackOffset,LONG_UR);
    setDirections(DirectionTraitsGen<LONG_L>::blackOffset,LONG_L);
    setDirections(DirectionTraitsGen<LONG_R>::blackOffset,LONG_R);
    setDirections(DirectionTraitsGen<LONG_DL>::blackOffset,LONG_DL);
    setDirections(DirectionTraitsGen<LONG_D>::blackOffset,LONG_D);
    setDirections(DirectionTraitsGen<LONG_DR>::blackOffset,LONG_DR);
    {
      Offset offset=DirectionTraitsGen<UUL>::blackOffset;
      shortOffsets[static_cast<int>(offset)+8*BOARD_WIDTH+8]=offset;
      shortOffsets[static_cast<int>(-offset)+8*BOARD_WIDTH+8]= -offset;
    }
    {
      Offset offset=DirectionTraitsGen<UUR>::blackOffset;
      shortOffsets[static_cast<int>(offset)+8*BOARD_WIDTH+8]=offset;
      shortOffsets[static_cast<int>(-offset)+8*BOARD_WIDTH+8]= -offset;
    }
}
osl::DirectionTable::DirectionTable(){
    init();
}

