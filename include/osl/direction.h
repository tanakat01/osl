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
      static const Direction altDir=DR;
      static const Direction longDir=LONG_UL;
      static const Direction primDir=UL;
    };
  
  template<>
    struct DirectionTraitsGen<U>{
      static const Offset blackOffset=newOffset(0,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=D;
      static const Direction longDir=LONG_U;
      static const Direction primDir=U;
    };
  
  template<>
    struct DirectionTraitsGen<UR>{
      static const Offset blackOffset=newOffset(1,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=DL;
      static const Direction longDir=LONG_UR;
      static const Direction primDir=UR;
    };
  template<>
    struct DirectionTraitsGen<L>{
      static const Offset blackOffset=newOffset(-1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=R;
      static const Direction longDir=LONG_L;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<R>{
      static const Offset blackOffset=newOffset(1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=L;
      static const Direction longDir=LONG_R;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<DL>{
      static const Offset blackOffset=newOffset(-1,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=UR;
      static const Direction longDir=LONG_DL;
      static const Direction primDir=UR;
    };
  template<>
    struct DirectionTraitsGen<D>{
      static const Offset blackOffset=newOffset(0,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=U;
      static const Direction longDir=LONG_D;
      static const Direction primDir=U;
    };
  template<>
    struct DirectionTraitsGen<DR>{
      static const Offset blackOffset=newOffset(1,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=UL;
      static const Direction longDir=LONG_DR;
      static const Direction primDir=UL;
    };
  template<>
    struct DirectionTraitsGen<UUL>{
      static const Offset blackOffset=newOffset(-1,-2);
      static const bool canPromoteTo=true;
      // no meaning
      static const Direction altDir=UUL;
      static const Direction longDir=UUL;
      static const Direction primDir=UUL;
    };
  template<>
    struct DirectionTraitsGen<UUR>{
      static const Offset blackOffset=newOffset(1,-2);
      static const bool canPromoteTo=true;
      // no meaning
      static const Direction altDir=UUR;
      static const Direction longDir=UUR;
      static const Direction primDir=UUR;
    };
  
  template<>
    struct DirectionTraitsGen<LONG_UL>{
      static const Offset blackOffset=newOffset(-1,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=LONG_DR;
      static const Direction longDir=LONG_UL;
      static const Direction primDir=UL;
    };
  
  template<>
    struct DirectionTraitsGen<LONG_U>{
      static const Offset blackOffset=newOffset(0,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=LONG_D;
      static const Direction longDir=LONG_U;
      static const Direction primDir=U;
    };
  
  template<>
    struct DirectionTraitsGen<LONG_UR>{
      static const Offset blackOffset=newOffset(1,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=LONG_DL;
      static const Direction longDir=LONG_UR;
      static const Direction primDir=UR;
    };
  template<>
    struct DirectionTraitsGen<LONG_L>{
      static const Offset blackOffset=newOffset(-1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_R;
      static const Direction longDir=LONG_L;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<LONG_R>{
      static const Offset blackOffset=newOffset(1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_L;
      static const Direction longDir=LONG_R;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<LONG_DL>{
      static const Offset blackOffset=newOffset(-1,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_UR;
      static const Direction longDir=LONG_DL;
      static const Direction primDir=UR;
    };
  template<>
    struct DirectionTraitsGen<LONG_D>{
      static const Offset blackOffset=newOffset(0,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_U;
      static const Direction longDir=LONG_D;
      static const Direction primDir=U;
    };
  template<>
    struct DirectionTraitsGen<LONG_DR>{
      static const Offset blackOffset=newOffset(1,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_UL;
      static const Direction longDir=LONG_DR;
      static const Direction primDir=UL;
    };
  template<Direction Dir>
    struct DirectionTraits{
      // これらを関数にすると押し込められる
      static const int mask=1<<static_cast<int>(Dir);
      static const bool isLong=(static_cast<int>(Dir) >= LONG_UL);
      static const Offset blackOffset=DirectionTraitsGen<Dir>::blackOffset;
      static const bool canPromoteTo=DirectionTraitsGen<Dir>::canPromoteTo;
      static const Direction longDir=DirectionTraitsGen<Dir>::longDir;
    };
  
  template<Direction Dir,Player P>
    struct DirectionPlayerTraits;
  
  template<Direction Dir>
    struct DirectionPlayerTraits<Dir,BLACK>{
      static const Offset offset=DirectionTraits<Dir>::blackOffset;
      static const Direction directionByBlack=Dir;
    };
  
  template<Direction Dir>
    struct DirectionPlayerTraits<Dir,WHITE>{
      static const Offset offset= static_cast<Offset>(-static_cast<int>(DirectionTraits<Dir>::blackOffset));
      static const Direction directionByBlack=DirectionTraitsGen<Dir>::altDir;
    };
  
  
  class DirectionTable{
  public:
    Direction directions[(8*BOARD_WIDTH+8)*2+1];
    static const Offset offsets[DIRECTION_SIZE];
    void setDirection(Offset offset,Direction dir){
      assert(-((8*BOARD_WIDTH)+8)<=offset && offset<=8*BOARD_WIDTH+8);
      directions[static_cast<int>(offset)+8*BOARD_WIDTH+8]=dir;
    }
    void setDirections(Offset offset,Direction dir){
      Offset offset1=offset;
      for(int i=1;i<=8;i++){
	setDirection(offset1,dir);
	offset1+=offset;
      }
    }
    void init(){
      std::fill(&directions[0],&directions[(8*BOARD_WIDTH+8)*2+1],static_cast<Direction>(0));
      setDirections(DirectionTraitsGen<LONG_UL>::blackOffset,LONG_UL);
      setDirections(DirectionTraitsGen<LONG_U>::blackOffset,LONG_U);
      setDirections(DirectionTraitsGen<LONG_UR>::blackOffset,LONG_UR);
      setDirections(DirectionTraitsGen<LONG_L>::blackOffset,LONG_L);
      setDirections(DirectionTraitsGen<LONG_R>::blackOffset,LONG_R);
      setDirections(DirectionTraitsGen<LONG_DL>::blackOffset,LONG_DL);
      setDirections(DirectionTraitsGen<LONG_D>::blackOffset,LONG_D);
      setDirections(DirectionTraitsGen<LONG_DR>::blackOffset,LONG_DR);
    }
    static Offset getOffset(Direction dir){
      return offsets[static_cast<int>(dir)];
    }
    DirectionTable(){
      init();
    }
    Direction getDirection(Offset offset) const{
      assert(-((8*BOARD_WIDTH)+8)<=offset && offset<=8*BOARD_WIDTH+8);
      return directions[static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
  };
  
  extern DirectionTable directionTable;
  
  std::ostream& operator<<(std::ostream& os,const Direction d);
}
#endif /* _DIRECTION_H */
