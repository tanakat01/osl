#ifndef _DIRECTION_H
#define _DIRECTION_H
#include "player.h"
#include "board.h"
#include "carray.h"
#include <iosfwd>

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
  
  static bool inline isShort(Direction d){
    return d<LONG_UL;
  }

  static bool inline isLong(Direction d){
    return d>=LONG_UL;
  }
  
  static inline Direction longToShort(Direction d){
    assert(isLong(d));
    return static_cast<Direction>(static_cast<int>(d)-LONG_UL);
  }
  
  /**
   * 引数に longDirを与えてはいけない
   */
  static inline Direction shortToLong(Direction d){
    assert(isShort(d));
    return static_cast<Direction>(static_cast<int>(d)+LONG_UL);
  }

#define DIR_TO_MASK(dir) (1<<static_cast<int>(dir))

  static inline int dirToMask(Direction dir){
    return DIR_TO_MASK(dir);
  }

  template<Direction Dir>
    struct DirectionTraitsGen;
  
  template<>
    struct DirectionTraitsGen<UL>{
      static const Offset blackOffset=newOffset(1,-1);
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
      static const Offset blackOffset=newOffset(-1,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=DL;
      static const Direction longDir=LONG_UR;
      static const Direction primDir=UR;
    };
  template<>
    struct DirectionTraitsGen<L>{
      static const Offset blackOffset=newOffset(1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=R;
      static const Direction longDir=LONG_L;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<R>{
      static const Offset blackOffset=newOffset(-1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=L;
      static const Direction longDir=LONG_R;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<DL>{
      static const Offset blackOffset=newOffset(1,1);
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
      static const Offset blackOffset=newOffset(-1,1);
      static const bool canPromoteTo=false;
      static const Direction altDir=UL;
      static const Direction longDir=LONG_DR;
      static const Direction primDir=UL;
    };
  template<>
    struct DirectionTraitsGen<UUL>{
      static const Offset blackOffset=newOffset(1,-2);
      static const bool canPromoteTo=true;
      // no meaning
      static const Direction altDir=UUL;
      static const Direction longDir=UUL;
      static const Direction primDir=UUL;
    };
  template<>
    struct DirectionTraitsGen<UUR>{
      static const Offset blackOffset=newOffset(-1,-2);
      static const bool canPromoteTo=true;
      // no meaning
      static const Direction altDir=UUR;
      static const Direction longDir=UUR;
      static const Direction primDir=UUR;
    };
  
  template<>
    struct DirectionTraitsGen<LONG_UL>{
      static const Offset blackOffset=newOffset(1,-1);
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
      static const Offset blackOffset=newOffset(-1,-1);
      static const bool canPromoteTo=true;
      static const Direction altDir=LONG_DL;
      static const Direction longDir=LONG_UR;
      static const Direction primDir=UR;
    };
  template<>
    struct DirectionTraitsGen<LONG_L>{
      static const Offset blackOffset=newOffset(1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_R;
      static const Direction longDir=LONG_L;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<LONG_R>{
      static const Offset blackOffset=newOffset(-1,0);
      static const bool canPromoteTo=false;
      static const Direction altDir=LONG_L;
      static const Direction longDir=LONG_R;
      static const Direction primDir=L;
    };
  template<>
    struct DirectionTraitsGen<LONG_DL>{
      static const Offset blackOffset=newOffset(1,1);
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
      static const Offset blackOffset=newOffset(-1,1);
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
  const Offset DirectionPlayerTraits<Dir,BLACK>::offset;
  template<Direction Dir> 
  const Direction DirectionPlayerTraits<Dir,BLACK>::directionByBlack;
  
  template<Direction Dir>
    struct DirectionPlayerTraits<Dir,WHITE>{
      static const Offset offset= static_cast<Offset>(-static_cast<int>(DirectionTraits<Dir>::blackOffset));
      static const Direction directionByBlack=DirectionTraitsGen<Dir>::altDir;
    };
  template<Direction Dir> 
  const Offset DirectionPlayerTraits<Dir,WHITE>::offset;
  template<Direction Dir> 
  const Direction DirectionPlayerTraits<Dir,WHITE>::directionByBlack;
  
  
  class DirectionTable
  {
    CArray<Direction,(8*BOARD_WIDTH+8)*2+1> directions;
    CArray<Offset, (8*BOARD_WIDTH+8)*2+1> shortOffsets;
    CArray<Offset, (8*BOARD_WIDTH+8)*2+1> shortOffsetsNotKnight;
    static const CArray<Offset, DIRECTION_SIZE> offsets;
    void setDirections(Offset offset,Direction dir);
    void init();
  public:
    /**
     * 黒にとってのoffsetを返す
     */
    Offset getOffsetForBlack(Direction dir){
      return offsets[static_cast<int>(dir)];
    }
    template<Player P>
    Offset getOffset(Direction dir){
      return static_cast<Offset>
	(static_cast<int>(getOffsetForBlack(dir))*playerToMul(P));
    }
    Offset getOffset(Player pl,Direction dir){
      if(pl==BLACK)
	return DirectionTable::template getOffset<BLACK>(dir);
      else
	return DirectionTable::template getOffset<WHITE>(dir);
    }

    /**
     * next position from pos for player P
     * 答えが isOnBoard とは限らない
     */
    Position nextPosition(Player P, Position pos, Direction dr)
    {
      assert(! isOffBoard(pos));
      const Offset offset = getOffset(P, dr);
      return pos + offset;
    }

    DirectionTable();
    /** @param P どちらのPlayerにとっての方向かを指定 */
    template <Player P>
    Direction getLongDirection(Offset offset) const
    {
      assert(-((8*BOARD_WIDTH)+8)<=offset && offset<=8*BOARD_WIDTH+8);
      const Offset blackOffset = makeBlackOffset<P>(offset);
      return directions[static_cast<int>(blackOffset)+8*BOARD_WIDTH+8];
    }
    /**
     * Longの利きの可能性のあるoffsetの場合は, 反復に使う offsetを
     * Shortの利きのoffsetの場合はそれ自身を返す
     * 利きの可能性のない場合は0を返す
     */
    Offset getShortOffset(Offset offset) const{
      assert(-((8*BOARD_WIDTH)+8)<=offset && offset<=8*BOARD_WIDTH+8);
      return shortOffsets[static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
    /**
     * Longの利きの可能性のあるoffsetの場合は, 反復に使う offsetを
     * Knight以外のShortの利きのoffsetの場合はそれ自身を返す
     * Knightの利き, 利きの可能性のない場合は0を返す
     */
    Offset getShortOffsetNotKnight(Offset offset) const{
      assert(-((8*BOARD_WIDTH)+8)<=offset && offset<=8*BOARD_WIDTH+8);
      return shortOffsetsNotKnight[static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
  };

  extern DirectionTable directionTable;
  
  std::ostream& operator<<(std::ostream& os,const Direction d);
}
#endif /* _DIRECTION_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
