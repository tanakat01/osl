#include "osl/trace.h"
OSL_TRACE;

#include "osl/direction.h"
#include <iostream>

bool osl::isValid(Direction d){
  return DIRECTION_MIN<=d && d<=DIRECTION_MAX;
}

namespace osl
{
  std::ostream& operator<<(std::ostream& os,const Direction d){
    static char* names[]={
      "UL","U","UR","L","R","DL","D","DR","UUL","UUR","LONG_UL",
      "LONG_U","LONG_UR","LONG_L","LONG_R","LONG_DL","LONG_D","LONG_DR"
    };
    return os << names[static_cast<int>(d)];
  }

  template<Direction Dir>
  void DirectionTable::setDirections(){
    Offset offset=Offset(DirectionTraits<Dir>::blackDx,
			    DirectionTraits<Dir>::blackDy);
    for(int i=1;i<=8;i++){
      int dx=i*DirectionTraits<Dir>::blackDx;
      int dy=i*DirectionTraits<Dir>::blackDy;
      Offset32 offset32=Offset32(dx,dy);
      directions[offset32.index()]=Dir;
      shortOffsets[offset32.index()]=offset;
      shortOffsetsNotKnight[offset32.index()]=offset;
    }
  }
  template<Direction Dir>
  void DirectionTable::setKnightDirections(){
    int dx=DirectionTraits<Dir>::blackDx;
    int dy=DirectionTraits<Dir>::blackDy;
    Offset32 offset32=Offset32(dx,dy);
    Offset offset=Offset(dx,dy);
    shortOffsets[offset32.index()]=offset;
    shortOffsets[(-offset32).index()]= -offset;
  }
  void DirectionTable::init(){
    directions.fill();
    shortOffsetsNotKnight.fill();

    setDirections<LONG_UL>();
    setDirections<LONG_U>();
    setDirections<LONG_UR>();
    setDirections<LONG_L>();
    setDirections<LONG_R>();
    setDirections<LONG_DL>();
    setDirections<LONG_D>();
    setDirections<LONG_DR>();
    setKnightDirections<UUL>();
    setKnightDirections<UUR>();
  }

  DirectionTable::DirectionTable(){
#ifndef NDEBUG
    std::cerr << "DirectionTable" << OSL_WORDSIZE << "\n";
#endif
    init();
    assert(! getOffset(BLACK, UL).zero());
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
