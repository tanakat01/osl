#ifndef _DIRECTION_H
#define _DIRECTION_H
#include <iostream>
#include "player.h"
#include "board.h"
namespace osl{
enum Direction{
  UL=0,
  U=1,
  UR=2,
  L=3,
  R=4,
  DL=5,
  D=6,
  DR=7,
  UUL=8,
  UUR=9,
  LONG_UL=10,
  LONG_U=11,
  LONG_UR=12,
  LONG_L=13,
  LONG_R=14,
  LONG_DL=15,
  LONG_D=16,
  LONG_DR=17,
  DIRECTION_MIN=0,
  SHORT_DIRECTION_MAX=9,
  SHORT_DIRECTION_SIZE=10,
  DIRECTION_MAX=17,
  DIRECTION_SIZE=18
};

static bool inline isLongDirection(Direction d){
  return d>=LONG_UL;
}

static inline Direction longDirToShortDir(Direction d){
  if(isLongDirection(d)) return static_cast<Direction>(static_cast<int>(d)-LONG_UL);
  else return d;
}

template<Direction Dir>
struct DirectionTraitsGen;

template<>
struct DirectionTraitsGen<UL>{
  static const Offset blackOffset=newOffset(-1,-1);
  static const bool canPromoteTo=true;
};

template<>
struct DirectionTraitsGen<U>{
  static const Offset blackOffset=newOffset(0,-1);
  static const bool canPromoteTo=true;
};

template<>
struct DirectionTraitsGen<UR>{
  static const Offset blackOffset=newOffset(1,-1);
  static const bool canPromoteTo=true;
};
template<>
struct DirectionTraitsGen<L>{
  static const Offset blackOffset=newOffset(-1,0);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<R>{
  static const Offset blackOffset=newOffset(1,0);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<DL>{
  static const Offset blackOffset=newOffset(-1,1);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<D>{
  static const Offset blackOffset=newOffset(0,1);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<DR>{
  static const Offset blackOffset=newOffset(1,1);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<UUL>{
  static const Offset blackOffset=newOffset(-1,-2);
  static const bool canPromoteTo=true;
};
template<>
struct DirectionTraitsGen<UUR>{
  static const Offset blackOffset=newOffset(1,-2);
  static const bool canPromoteTo=true;
};

template<>
struct DirectionTraitsGen<LONG_UL>{
  static const Offset blackOffset=newOffset(-1,-1);
  static const bool canPromoteTo=true;
};

template<>
struct DirectionTraitsGen<LONG_U>{
  static const Offset blackOffset=newOffset(0,-1);
  static const bool canPromoteTo=true;
};

template<>
struct DirectionTraitsGen<LONG_UR>{
  static const Offset blackOffset=newOffset(1,-1);
  static const bool canPromoteTo=true;
};
template<>
struct DirectionTraitsGen<LONG_L>{
  static const Offset blackOffset=newOffset(-1,0);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<LONG_R>{
  static const Offset blackOffset=newOffset(1,0);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<LONG_DL>{
  static const Offset blackOffset=newOffset(-1,1);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<LONG_D>{
  static const Offset blackOffset=newOffset(0,1);
  static const bool canPromoteTo=false;
};
template<>
struct DirectionTraitsGen<LONG_DR>{
  static const Offset blackOffset=newOffset(1,1);
  static const bool canPromoteTo=false;
};
template<Direction Dir>
struct DirectionTraits{
  // これらを関数にすると押し込められる
  static const int mask=1<<static_cast<int>(Dir);
  static const bool isLong=(static_cast<int>(Dir) >= LONG_UL);
  static const Offset blackOffset=DirectionTraitsGen<Dir>::blackOffset;
  static const bool canPromoteTo=DirectionTraitsGen<Dir>::canPromoteTo;
};

template<Direction Dir,Player P>
struct DirectionPlayerTraits;

template<Direction Dir>
struct DirectionPlayerTraits<Dir,BLACK>{
  static const Offset offset=DirectionTraits<Dir>::blackOffset;
};

template<Direction Dir>
struct DirectionPlayerTraits<Dir,WHITE>{
  static const Offset offset= static_cast<Offset>(-static_cast<int>(DirectionTraits<Dir>::blackOffset));
};


class DirectionTable{
 private:
  static const int offsets[DIRECTION_SIZE]={
    DirectionTraits<static_cast<Direction>(0)>::blackOffset,
  };
 public:
  DirectionTable(){
    init();
  }
  void init(){
    offsets[0]=;
    offsets[1]=DirectionTraits<static_cast<Direction>(1)>::blackOffset;
    offsets[2]=DirectionTraits<static_cast<Direction>(2)>::blackOffset;
    offsets[3]=DirectionTraits<static_cast<Direction>(3)>::blackOffset;
    offsets[4]=DirectionTraits<static_cast<Direction>(4)>::blackOffset;
    offsets[5]=DirectionTraits<static_cast<Direction>(5)>::blackOffset;
    offsets[6]=DirectionTraits<static_cast<Direction>(6)>::blackOffset;
    offsets[7]=DirectionTraits<static_cast<Direction>(7)>::blackOffset;
    offsets[8]=DirectionTraits<static_cast<Direction>(8)>::blackOffset;
    offsets[9]=DirectionTraits<static_cast<Direction>(9)>::blackOffset;
    offsets[10]=DirectionTraits<static_cast<Direction>(10)>::blackOffset;
    offsets[11]=DirectionTraits<static_cast<Direction>(11)>::blackOffset;
    offsets[12]=DirectionTraits<static_cast<Direction>(12)>::blackOffset;
    offsets[13]=DirectionTraits<static_cast<Direction>(13)>::blackOffset;
    offsets[14]=DirectionTraits<static_cast<Direction>(14)>::blackOffset;
    offsets[15]=DirectionTraits<static_cast<Direction>(15)>::blackOffset;
    offsets[16]=DirectionTraits<static_cast<Direction>(16)>::blackOffset;
    offsets[17]=DirectionTraits<static_cast<Direction>(17)>::blackOffset;
  }
  int getOffset(Direction dir)const{
    return offsets[static_cast<int>(dir)];
  }
};

extern DirectionTable directionTable;
std::ostream& operator<<(std::ostream& os,Direction d);
}
#endif /* _DIRECTION_H */
