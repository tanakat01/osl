#ifndef _BOARD_H
#define _BOARD_H
#include "osl/config.h"
#include "osl/player.h"
#include "osl/position.h"
#include <algorithm>
#include <cassert>
#include <iosfwd>

namespace osl {

  const int BOARD_HEIGHT=16;
  /*        盤面のインデックス                                */
  /* X, Yも1-9の範囲で表す */
  /* Xは右から数える．Yは上から数える */
  /* なお持ち駒は0 */

  /*                                                     ()   */
  /* (A0)  ......................... (00) */
  /* (A1)  ......................... (01) */
  /* (A2) 92 82 72 62 52 42 32 22 12 (02) */
  /* (A3) 93 83 73 63 53 43 33 23 13 (03) */
  /* (A4) 94 84 74 64 54 44 34 24 14 (04) */
  /* (A5) 95 85 75 65 55 45 35 25 15 (05) */
  /* (A6) 96 86 76 66 56 46 36 26 16 (06) */
  /* (A7) 97 87 77 67 57 47 37 27 17 (07) */
  /* (A8) 98 88 78 68 58 48 38 28 18 (08) */
  /* (A9) 99 89 79 69 59 49 39 29 19 (09) */
  /* (AA) 9A 8A 7A 6A 5A 4A 3A 2A 1A (0A) */
  /* (AB) ...........................(0B) */
  /* (AC) ...........................(0C) */
  /* (AD) ...........................(0D) */
  /* (AE) ...........................(0E) */
  /* (AF) ...........................(0F) */

  inline Position newPosition(const int x,const int y){
    return static_cast<Position>((x*BOARD_HEIGHT)+y+1);
  }

  /**
   * 将棋としてのX座標を返す. Positionの内部表現に依存しない．
   */
  inline int getX(const Position pos){
    return static_cast<int>(pos)>>4;
  }
  /**
   * 将棋としてのY座標を返す. Positionの内部表現に依存しない．
   */
  inline int getY(const Position pos){
    return (static_cast<int>(pos)&0xf)-1;
  }
  
  template<typename Xmask>
  inline void setPos(Xmask& mask,const Position pos){
    set(mask,getX(pos));
  }
  
  template<typename Xmask>
  inline void clearPos(Xmask& mask,const Position pos){
    clear(mask,getX(pos));
  }

  inline bool isOnBoard(const Position pos){
    return (1<=getX(pos) && getX(pos) <=9 &&
	    1<=getY(pos) && getY(pos) <=9);
  }

  bool isValid(const Position pos);
  
  inline int reverseY(int y){
    return 10-y;
  }
  
  inline int reverseX(int x){
    return 10-x;
  }

  /** 
   * 後手の場合は盤面を引っくり返す
   * 速度は無視した実装 
   */
  inline Position positionForBlack(const Position pos,const Player pl){
    if(pl==BLACK) return pos;
    else return newPosition(reverseX(getX(pos)),reverseY(getY(pos)));
  }

  inline Position onBoardMax(){ return newPosition(9,9);}
  inline Position onBoardMin(){return newPosition(1,1);}
  
  /**
   * posがONBOARD_MINとONBOARD_MAXの間にある
   */
  inline bool isOnBoardRegion(const Position pos){
    return static_cast<unsigned int>(pos-onBoardMin()) <=
      static_cast<unsigned int>(onBoardMax()-onBoardMin());
  }

  inline Position& operator++(Position& pos){
    pos=static_cast<Position>(static_cast<int>(pos)+1);
    return pos;
  }
  
  enum Offset{
    OFFSET_MIN=-0x100,
    OFFSET_ZERO=0,
    OFFSET_MAX=0x100
  };
  
#define NEW_OFFSET(dx,dy) static_cast<Offset>((static_cast<int>(dx)*BOARD_HEIGHT)+static_cast<int>(dy))

  inline Offset newOffset(int dx,int dy){
    return NEW_OFFSET(dx,dy);
  }
  
  /** 
   * Offsetから一般に dxは求まらないので,
   * ここでの入力は12近傍のみとする
   */
  inline int getDx(Offset offset){
    switch(offset){
    case NEW_OFFSET(-1,-2): return -1;
    case NEW_OFFSET(1,-2): return 1;
    case NEW_OFFSET(-1,-1): return -1;
    case NEW_OFFSET(0,-1): return 0;
    case NEW_OFFSET(1,-1): return 1;
    case NEW_OFFSET(-1,0): return -1;
    case NEW_OFFSET(1,0): return 1;
    case NEW_OFFSET(-1,1): return -1;
    case NEW_OFFSET(0,1): return 0;
    case NEW_OFFSET(1,1): return 1;
    case NEW_OFFSET(-1,2): return -1;
    case NEW_OFFSET(1,2): return 1;
    default: assert(0);
    }
    return 0;
  }

  /** 
   * Offsetから一般に dyは求まらないので,
   * ここでの入力は12近傍のみとする
   */
  inline int getDy(Offset offset){
    switch(offset){
    case NEW_OFFSET(-1,-2): return -2;
    case NEW_OFFSET(1,-2): return -2;
    case NEW_OFFSET(-1,-1): return -1;
    case NEW_OFFSET(0,-1): return -1;
    case NEW_OFFSET(1,-1): return -1;
    case NEW_OFFSET(-1,0): return 0;
    case NEW_OFFSET(1,0): return 0;
    case NEW_OFFSET(-1,1): return 1;
    case NEW_OFFSET(0,1): return 1;
    case NEW_OFFSET(1,1): return 1;
    case NEW_OFFSET(-1,2): return 2;
    case NEW_OFFSET(1,2): return 2;
    default: assert(0);
    }
    return 0;
  }

  inline Offset operator-(const Position pos0){
    return static_cast<Offset>(-static_cast<int>(pos0));
  }
  
  inline Offset operator-(const Position pos0,const Position pos1){
    return static_cast<Offset>(static_cast<int>(pos0)-static_cast<int>(pos1));
  }
  inline Position operator+(const Position pos,const Offset offset){
    return static_cast<Position>(static_cast<int>(pos)+static_cast<int>(offset));
  }
  inline Offset operator+(const Offset offset0,const Offset offset1){
    return static_cast<Offset>(static_cast<int>(offset0)+static_cast<int>(offset1));
  }
  inline Offset operator-(const Offset o1,const Offset o2){
    return static_cast<Offset>(static_cast<int>(o1)-static_cast<int>(o2));
  }
  inline Position operator-(const Position pos,const Offset offset){
    return static_cast<Position>(static_cast<int>(pos)-static_cast<int>(offset));
  }
  inline Offset operator*(const Offset offset0,const int mult){
    return static_cast<Offset>(static_cast<int>(offset0)*mult);
  }

  inline Position& operator+=(Position& pos,const Offset offset){
    pos=pos+offset;
    return pos;
  }
  
  inline Offset operator-(const Offset offset){
    return static_cast<Offset>(-static_cast<int>(offset));
  }
  inline Offset& operator+=(Offset& offset0,const Offset offset1){
    offset0=offset0+offset1;
    return offset0;
  }
  inline Position& operator-=(Position& pos,const Offset offset){
    pos=pos-offset;
    return pos;
  }
  inline Offset& operator-=(Offset& off1,const Offset off2){
    off1=static_cast<Offset>(static_cast<int>(off1)-static_cast<int>(off2));
    return off1;
  }
  inline Offset operator*(const Offset off1,const Offset off2){
    return static_cast<Offset>(static_cast<int>(off1)*static_cast<int>(off2));
  }
  

  /**
   * 差が uniqになるように
   * x*32+y同士の差を取る
   * ちょっとだけ溢れても良い
   */
  enum Offset32{
    OFFSET32_MIN= -(8*32+8),
    OFFSET32_MAX= (8*32+8),
  };
  const size_t OFFSET32_SIZE=(OFFSET32_MAX-OFFSET32_MIN+1);

  inline unsigned int offset32Index(Offset32 offset32)
  {
    return offset32 - OFFSET32_MIN;
  }
  inline Offset32 positionDiff(Position pos0, Position pos1){
    // 以下の条件ははずす
    // assert( isOnBoard(pos0) && isOnBoard(pos1) );
    // 差の値がまともなら良い
    assert( getX(pos0)-getX(pos1)>=-8 &&
	    getX(pos0)-getX(pos1)<=8 &&
	    getY(pos0)-getY(pos1)>=-8 &&
	    getY(pos0)-getY(pos1)<=8);
    int ret=pos0-pos1+(pos0&0xf0)-(pos1&0xf0);
    assert(OFFSET32_MIN<=ret && ret<=OFFSET32_MAX);
    return static_cast<Offset32>(ret);
  }
  inline Offset32 newOffset32(int dx,int dy){
    assert(-9<=dx && dx<=9 && -9<=dy && dy<=9);
    return static_cast<Offset32>(dx*32+dy);
  }
  inline int getDx(Offset32 offset32)
  {
    return offset32 / 32;
  }
  inline int getDy(Offset32 offset32)
  {
    return offset32 % 32;
  }

  /**
   * Player P からみた offset を黒番のものに変更する
   */
  template<Player P>
  inline Offset32 makeBlackOffset32(Offset32 offset32);
  template<>
  inline Offset32 makeBlackOffset32<BLACK>(Offset32 offset32){ 
    return offset32;
  }
  template<>
  inline Offset32 makeBlackOffset32<WHITE>(Offset32 offset32){ 
    return static_cast<Offset32>(-static_cast<int>(offset32));
  }


  template<Player P>
  inline bool canPromotePosition(const Position pos);
  
  template<>
  inline bool canPromotePosition<BLACK>(const Position pos){
    assert(isOnBoard(pos));
    return getY(pos)<=3;
    
  }
  template<>
  inline bool canPromotePosition<WHITE>(const Position pos){
    assert(isOnBoard(pos));
    return getY(pos)>=7;
    
  }

  inline bool canPromotePosition(Player player,Position pos){
    if(player==BLACK) return canPromotePosition<BLACK>(pos);
    else return canPromotePosition<WHITE>(pos);
  }

  /**
   * Player P からみた offset を黒番のものに変更する
   */
  template<Player P>
  inline Offset makeBlackOffset(Offset offset);
  template<>
  inline Offset makeBlackOffset<BLACK>(Offset offset){ 
    return offset;
  }
  template<>
  inline Offset makeBlackOffset<WHITE>(Offset offset){ 
    return static_cast<Offset>(-static_cast<int>(offset));
  }


  /**
   * まだ使っていない
   */
  template<Player P>
  inline int yForBlack(int y);

  template<>
  inline int yForBlack<BLACK>(int y){return y;}

  template<>
  inline int yForBlack<WHITE>(int y){return reverseY(y);}

  
  std::ostream& operator<<(std::ostream&, Offset);
  std::ostream& operator<<(std::ostream&, Position);
  
  //static const int BOARD_SIZE=0x100;
}
#endif /* _BOARD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
