/* directionTable.cc
 */
#include "osl/boardTable.h"
#include "osl/directionTraits.h"

template <osl::Direction Dir>
void osl::BoardTable::setDirections(){
  const int blackDx=DirectionTraits<Dir>::blackDx;
  const int blackDy=DirectionTraits<Dir>::blackDy;
  Offset offset=Offset(blackDx,blackDy);
  space_counts[Offset32(0,0).index()]=0;
  for(int i=1;i<=10;i++){
    int dx=i*blackDx;
    int dy=i*blackDy;
    Offset32 offset32=Offset32(dx,dy);
    directions[offset32.index()]=Dir;
    space_counts[offset32.index()]=i-1;
    short_offsets[offset32.index()]=offset;
    short_offsets_not_knight[offset32.index()]=offset;
  }
}
template <osl::Direction Dir>
void osl::BoardTable::setKnightDirections(){
  int dx=DirectionTraits<Dir>::blackDx;
  int dy=DirectionTraits<Dir>::blackDy;
  Offset32 offset32=Offset32(dx,dy);
  Offset offset=Offset(dx,dy);
  short_offsets[offset32.index()]=offset;
  short_offsets[(-offset32).index()]= -offset;
}

void osl::BoardTable::init(){
  directions.fill();
  short_offsets_not_knight.fill();
  space_counts.fill(-1);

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

osl::BoardTable::BoardTable(){
  init();
  assert(! getOffset(BLACK, UL).zero());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
