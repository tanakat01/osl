#ifndef _BOARD_H
#define _BOARD_H
#include "player.h"
#include "position.h"
#include <algorithm>
#include <cassert>
#include <iosfwd>

namespace osl {

#define BOARD_WIDTH 17
#if BOARD_WIDTH==16 
  /*        盤面のインデックス                                */
  /* X, Yも1-9の範囲で表す */
  /* Xは右から数える．Yは上から数える */
  /* なお持ち駒は0 */
#if 0
  /* (0)   ......................... (0A)(0B)(0C)(0D)(0E)(0F) */
  /* (10)   ........................ (1A)(1B)(1C)(1D)(1E)(1F) */
  /* (20) 21 22 23 24 25 26 27 28 29 (2A)(2B)(2C)(2D)(2E)(2F) */
  /*  ...                                                     */
  /* (90) 91 92 93 94 95 96 97 98 99 (9A)(9B)(9C)(9D)(9E)(9F) */
  /* (A0) A1 A2 A3 A4 A5 A6 A7 A8 A9 (AA)(AB)(AC)(AD)(AE)(AF) */
  /* (B0)   ........................ (BA)(BB)(BC)(BD)(BE)(BF) */
  /* (C0)  ....                      (CA) */
#else
  /* (0F)(0E)(0D)(0C)(0B)(0A)  ......................... (00) */
  /* (1F)(1E)(1D)(1C)(1B)(1A)  ......................... (10) */
  /* (2F)(2E)(2D)(2C)(2B)(2A) 29 28 27 26 25 24 23 22 21 (20) */
  /*  ...                                                     */
  /* (9F)(9E)(9D)(9C)(9B)(9A) 99 98 97 96 95 94 93 92 91 (90) */
  /* (AF)(AE)(AD)(AC)(AB)(AA) A9 A8 A7 A6 A5 A4 A3 A2 A1 (A0) */
  /* (BF)(BE)(BD)(BC)(BB)(BA)  ......................... (B0) */
  /* (CF)(CE)(CD)(CC)(CB)(CA)  ......................... (C0) */
#endif
  
#endif
#if BOARD_WIDTH==17 
  /*        盤面のインデックス                                   */

#if 0
  /* (0)   ......................... (0A)(0B)(0C)(0D)(0E)(0F)(10)*/
  /* (11)   ........................ (1B)(1C)(1D)(1E)(1F)(20)(21)*/
  /* (22) 23 24 25 26 27 28 29 2A 2B (2C)(2D)(2E)(2F)(30)(31)(32)*/
  /*  ...                                                        */
  /* (99) 9A 9B 9C 9D 9E 9F A0 A1 A2 (A3)(A4)(A5)(A6)(A7)(A8)(A9)*/
  /* (AA) AB AC AD AE AF B0 B1 B2 B3 (B4)(B5)(B6)(B7)(B8)(B9)(BA)*/
  /* (BB)  ........................                              */
  /* (CC)  ....                                              (DC)*/
#else
  /* (10)(0F)(0E)(0D)(0C)(0B)(0A)  ......................... (00) */
  /* (21)(20)(1F)(1E)(1D)(1C)(1B)  ......................... (11) */
  /* (32)(31)(30)(2F)(2E)(2D)(2C) 2B 2A 29 28 27 26 25 24 23 (22) */
  /*  ...                                                     */
  /* (A9)(A8)(A7)(A6)(A5)(A4)(A3) A2 A1 A0 9F 9E 9D 9C 9B 9A (99) */
  /* (BA)(B9)(B8)(B7)(B6)(B5)(B4) B3 B2 B1 B0 AF AE AD AC AB (AA) */
  /* (CB)(CA)(C9)(C8)(C7)(C6)(C5) C4 C3 C2 C1 C0 BF BE BD BC (BB) */
#endif
  
  /* X, Yも1-9の範囲で表す */
  /* なお持ち駒は0 */
#endif

  inline Position newPosition(const int x,const int y){
    return static_cast<Position>(((y+1)*BOARD_WIDTH)+x);
  }
  
#if BOARD_WIDTH==16 
  inline int getX(const Position pos){
    assert(!isOffBoard(pos));
    return (static_cast<int>(pos)&0xf);
  }
  inline int getY(const Position pos){
    assert(!isOffBoard(pos));
    return (static_cast<int>(pos)>>4)-1;
  }
  
  inline int slowGetX(const Position pos){
    return getX(pos);
  }
  inline int slowGetY(const Position pos){
    return getY(pos);
  }
#else /* BOARD_WIDTH==16 */
#if BOARD_WIDTH==17
  inline int getX(const Position pos){
    assert(!isOffBoard(pos));
    int p1=static_cast<int>(pos);
    int p2=(p1&15)-(p1>>4);
    return (p2-(p2>>4))&15;
  }
  inline int getY(const Position pos){
    assert(!isOffBoard(pos));
    return ((static_cast<int>(pos)-(static_cast<int>(pos)>>4))>>4)-1;
  }
  inline int slowGetX(const Position pos){
    return (static_cast<int>(pos)%BOARD_WIDTH);
  }
  inline int slowGetY(const Position pos){
    return (static_cast<int>(pos)/BOARD_WIDTH)-1;
  }
#else /* BOARD_WIDTH==17 */
  inline int getX(const Position pos){
    assert(!isOffBoard(pos));
    return (static_cast<int>(pos)%BOARD_WIDTH);
  }
  inline int getY(const Position pos){
    assert(!isOffBoard(pos));
    return (static_cast<int>(pos)/BOARD_WIDTH)-1;
  }
  inline int slowGetX(const Position pos){
    return getX(pos);
  }
  inline int slowGetY(const Position pos){
    return getY(pos);
  }
#endif
#endif
  
  inline bool isOnBoard(const Position pos){
    return (1<=slowGetX(pos) && slowGetX(pos) <=9 &&
	    1<=slowGetY(pos) && slowGetY(pos) <=9);
  }
  

  inline bool isValid(const Position pos){
    return isOffBoard(pos) ||
      isOnBoard(pos);
  }
  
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

  static inline Position onBoardMax(){ return newPosition(9,9);}
  static inline Position onBoardMin(){return newPosition(1,1);}
  
  /**
   * posがONBOARD_MINとONBOARD_MAXの間にある
   */
  inline bool isOnBoardRegion(const Position pos){
    return static_cast<unsigned int>(pos-onBoardMin()) <=
      static_cast<unsigned int>(onBoardMax()-onBoardMin());
  }

  static inline Position& operator++(Position& pos){
    pos=static_cast<Position>(static_cast<int>(pos)+1);
    return pos;
  }
  
  enum Offset{
    OFFSET_MIN=-0x100,
    OFFSET_ZERO=0,
    OFFSET_MAX=0x100
  };
  
#define newOffset(dx,dy) static_cast<Offset>((static_cast<int>(dy)*BOARD_WIDTH)+static_cast<int>(dx))
  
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
  
  inline int getX(Offset offset){
    return ((static_cast<int>(offset)+(8*BOARD_WIDTH+8))%17)-8;
  }

  inline int getY(Offset offset){
    return ((static_cast<int>(offset)+(8*BOARD_WIDTH+8))/17)-8;
  }

  template<Player P>
  inline bool canPromotePosition(const Position pos);
  
  template<>
  inline bool canPromotePosition<BLACK>(const Position pos){
    assert(!isOffBoard(pos));
    return static_cast<int>(pos) < static_cast<int>(newPosition(1,4));
    
  }
  template<>
  inline bool canPromotePosition<WHITE>(const Position pos){
    assert(!isOffBoard(pos));
    return static_cast<int>(pos) > static_cast<int>(newPosition(9,6));
    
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
  inline int yForBlack<WHITE>(int y){return 10-y;}

  
  std::ostream& operator<<(std::ostream&,const Offset);
  std::ostream& operator<<(std::ostream&,const Position);
  std::ostream& csaShow(std::ostream&,const Position);
  
  //static const int BOARD_SIZE=0x100;
}
#endif /* _BOARD_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
