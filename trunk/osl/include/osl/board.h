#ifndef _BOARD_H
#define _BOARD_H
#include "player.h"
#include <algorithm>
#include <cassert>
#include <iosfwd>

namespace osl {

  enum Position{
    OFFBOARD=0,
    POSITION_MIN=0,
    POSITION_MAX=0x100,
    POSITION_SIZE=0x100
  };
  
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
    return (static_cast<int>(pos)&0xf);
  }
  inline int getY(const Position pos){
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
#if 0
    int p1=(static_cast<int>(pos)&0x80);
    int p2=p1|(p1>>4);
    int pos1=static_cast<int>(pos)-p2;
    return (pos1-(pos1>>4))&0xf;
#else
    int p1=static_cast<int>(pos);
    int p2=(p1&15)-(p1>>4);
    return (p2-(p2>>4))&15;
#endif
  }
  inline int getY(const Position pos){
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
    return (static_cast<int>(pos)%BOARD_WIDTH);
  }
  inline int getY(const Position pos){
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
    return static_cast<int>(pos)==0 ||
      isOnBoard(pos);
  }
  
  inline int reverseY(int y){
    return 10-y;
  }
  
  static inline Position onBoardMax(){ return newPosition(9,9);}
  static inline Position onBoardMin(){return newPosition(1,1);}
  
  static inline Position& operator++(Position& pos){
    pos=static_cast<Position>(static_cast<int>(pos)+1);
    return pos;
  }
  
  enum Offset{
    OFFSET_MIN=-0x100,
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
  inline Position operator-(const Position pos,const Offset offset){
    return static_cast<Position>(static_cast<int>(pos)-static_cast<int>(offset));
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
  
  template<Player P>
  inline bool canPromotePosition(const Position pos);
  
  template<>
  inline bool canPromotePosition<BLACK>(const Position pos){
    return static_cast<int>(pos) < static_cast<int>(newPosition(1,4));
    
  }
  template<>
  inline bool canPromotePosition<WHITE>(const Position pos){
    return static_cast<int>(pos) > static_cast<int>(newPosition(9,6));
    
  }
  
  
  std::ostream& operator<<(std::ostream&,const Position);
  std::ostream& operator<<(std::ostream&,const Offset);
  std::ostream& csaShow(std::ostream&,const Position);
  
  enum BitXmask{
    XMASK_NULL=0,
    XMASK_MAX=0x3fe
  };
  
  inline void clearAll(BitXmask& mask){
    mask=static_cast<BitXmask>(0);
  }
  
  inline void set(BitXmask& mask,const int x){
    mask=static_cast<BitXmask>(static_cast<int>(mask)|(1<<x));
  }
  
  inline unsigned int *addr(BitXmask& mask,Position pos){
    return (unsigned int *)(&mask);
  }
  
  inline void clear(BitXmask& mask,const int x){
    mask=static_cast<BitXmask>(static_cast<int>(mask)& ~(1<<x));
  }
  
  inline bool isSet(const BitXmask mask,const int x){
    return (static_cast<int>(mask)&(1<<x))!=0;
  }
  
  enum BitXmask1{
  };
  
  inline void clearAll(BitXmask1& mask){
    mask=static_cast<BitXmask1>(0);
  }
  
  inline void set(BitXmask1& mask,const int x){
    mask=static_cast<BitXmask1>(static_cast<int>(mask)|(1<<x));
  }
  
  inline unsigned int *addr(BitXmask1& mask,Position pos){
    return (unsigned int *)(&mask);
  }
  
  inline void clear(BitXmask1& mask,const int x){
    mask=static_cast<BitXmask1>(static_cast<int>(mask)& ~(1<<x));
  }
  
  inline bool isSet(const BitXmask1 mask,const int x){
    return (static_cast<int>(mask)&(1<<x))!=0;
  }
  
  template<typename Xmask>
  inline void setPos(Xmask& mask,const Position pos){
    set(mask,getX(pos));
  }
  
  
  template<typename Xmask>
  inline void clearPos(Xmask& mask,const Position pos){
    clear(mask,getX(pos));
  }
  
  std::ostream& operator<<(std::ostream&,const BitXmask);
  
  
  class WordXmask{
  private:
    int mask[10];
  public:
    int get(int index)const { 
      assert(0<= index && index<10);
      return mask[index]; 
    }
    void set(int index,int value){ 
      assert(0<= index && index<10);
      mask[index]=value;
    }
    unsigned int *addr(int index){ 
      assert(0<= index && index<10);
      return (unsigned int *)(&mask[index]);
    }
  };
  
  inline void clearAll(WordXmask& mask){
    for(int i=0;i<10;i++)
      mask.set(i,0);
  }
  
  inline void set(WordXmask& mask,const int x){
    mask.set(x,1);
  }
  
  inline unsigned int *addr(WordXmask& mask,Position pos){
    return mask.addr(getX(pos));
  }
  
  inline void clear(WordXmask& mask,const int x){
    mask.set(x,0);
  }
  
  inline bool isSet(const WordXmask &mask,const int x) {
    return mask.get(x)!=0;
  }
  
  class ByteXmask{
  private:
    char mask[10];
  public:
    char get(int index)const { 
      assert(0<= index && index<10);
      return mask[index]; 
    }
    void set(int index,char value){ 
      assert(0<= index && index<10);
      mask[index]=value;
    }
    unsigned int *addr(int index){ 
      assert(0<= index && index<10);
      return (unsigned int *)((unsigned int)(&mask[index])& ~3);
    }
  };
  
  inline void clearAll(ByteXmask& mask){
    for(int i=0;i<10;i++)
      mask.set(i,0);
  }
  
  inline void set(ByteXmask& mask,const int x){
    mask.set(x,1);
  }
  
  inline unsigned int *addr(ByteXmask& mask,Position pos){
    return mask.addr(getX(pos));
  }
  
  inline void clear(ByteXmask& mask,const int x){
    mask.set(x,0);
  }
  
  inline bool isSet(const ByteXmask &mask,const int x) {
    return mask.get(x)!=0;
  }
  
  class BoardTable{
  private:
    unsigned int setMask[POSITION_SIZE];
  public:
    BoardTable(){
      std::fill(setMask,&setMask[POSITION_SIZE],0);
      for(int x=9;x>0;x--)
	for(int y=1;y<=9;y++){
	  Position pos=newPosition(x,y);
	  setMask[pos]=1<<x;
	}
    }
    unsigned int getSetMask(Position pos) const{
      return setMask[pos];
    }
  };
  
  extern const BoardTable boardTable;
  
  template<>
  inline void setPos(BitXmask& mask,const Position pos){
    mask=static_cast<BitXmask>(static_cast<int>(mask)|boardTable.getSetMask(pos));
  }
  
  template<>
  inline void clearPos(BitXmask& mask,const Position pos){
    mask=static_cast<BitXmask>(static_cast<int>(mask)& ~boardTable.getSetMask(pos));
  }
  
  //static const int BOARD_SIZE=0x100;
}
#endif /* _BOARD_H */
