#ifndef _PIECE_H
#define _PIECE_H
#include "bitOp.h"
#include "board.h"
#include "player.h"
#include "ptype.h"

namespace osl{
/* 駒はptypeo(-15 - 15), 番号(0-39), ポジション(0-0xff)からなる */
/* 上位16 bitでptypeo, 8bitで番号, 8bitでポジションとしてみる? */
/* どちらにしろ 16 bitでは収まらない */

#define NEW_PIECE(owner,ptype,num,position)\
  ((static_cast<int>(owner)<<20)|(static_cast<int>(ptype)<<16)|((num)<<8)|\
   static_cast<int>(position))

enum Piece{
  PIECE_MIN= -0x80000000,
  PIECE_MAX= 0x7fffffff,
  PIECE_EMPTY=NEW_PIECE(BLACK,PTYPE_EMPTY,0,OFFBOARD),
  PIECE_EDGE=NEW_PIECE(WHITE,PTYPE_EDGE,0,OFFBOARD)
};

static inline Piece newPiece(Player owner,Ptype ptype,int num,Position position){
  return static_cast<Piece>(NEW_PIECE(owner,ptype,num,position));
}
static inline Player getOwner(Piece piece){
  return static_cast<Player>(static_cast<int>(piece)>>20);
}

static inline Ptype getPtype(Piece piece){
  return static_cast<Ptype>((static_cast<int>(piece)>>16)&0xf);
}

static inline PtypeO getPtypeO(Piece piece){
  return static_cast<PtypeO>(static_cast<int>(piece)>>16);
}

static inline int getNum(Piece piece){
  return (static_cast<int>(piece)>>8)&0xff;
}

static inline Position getPosition(Piece piece){
  return static_cast<Position>(static_cast<int>(piece)&0xff);
}

// must be offset rather than position
inline Piece& operator+=(Piece& piece,Offset offset){
  piece=static_cast<Piece>(static_cast<int>(piece)+static_cast<int>(offset));
  return piece;
}

static inline Piece setPosition(Piece piece,int position){
  return static_cast<Piece>((static_cast<int>(piece)&0xfffffe00)+position);
}

static inline bool isOnBoard(Piece piece){
  return getPosition(piece)!=newPosition(0,0);
}

static inline bool validNum(int num){
  return 0<=num && num<=39;
}

/* PROMOTE不可なpieceに適用するとバグが出る */
static inline Piece promote(Piece piece){
  return static_cast<Piece>(static_cast<int>(piece)-0x80000);
}

/* PROMOTE不可なpieceに適用してもOK  */
static inline Piece unpromote(Piece piece){
  return (Piece)((int)piece|0x80000);
}

static inline Piece promoteWithMask(Piece piece,int promoteMask){
  return static_cast<Piece>(static_cast<int>(piece)-promoteMask);
}
static inline Piece unpromoteWithMask(Piece piece,int promoteMask){
  return static_cast<Piece>(static_cast<int>(piece)+promoteMask);
}

static inline Piece checkPromote(Piece piece,int promotep){
  return promoteWithMask(piece,promotep<<19);
}

static inline Piece checkUnpromote(Piece piece,int promotep){
  return unpromoteWithMask(piece,promotep<<19);
}

static inline bool isPromoted(Piece piece){
  return (static_cast<int>(piece)&(1<<19))==0;
}



#if 0
static const Piece PIECE_EMPTY=newPiece(BLACK,PTYPE_EMPTY,0,OFFBOARD);
static const Piece PIECE_EDGE=newPiece(WHITE,PTYPE_EDGE,0,OFFBOARD);
static inline bool isEmpty(Piece piece){
  return getPtype(piece)==PTYPE_EMPTY;
}

static inline bool isEdge(Piece piece){
  return getPtype(piece)==PTYPE_EDGE;
}
#else
static inline bool isEmpty(Piece piece){
  return piece==PIECE_EMPTY;
}

static inline bool isEdge(Piece piece){
  return piece==PIECE_EDGE;
}
#endif

static inline bool isPiece(Piece piece){
  return !isEmpty(piece) && !isEdge(piece);
}


// Player Pの駒が，board[]がpの点に移動できるか?
template<Player P>
bool canMoveOn(Piece p);

template<>
inline bool canMoveOn<BLACK>(Piece p){
  // std::cout << "canMoveOn<BLACK>" << static_cast<unsigned int>(PIECE_EDGE) 
  //	  << "," <<  (static_cast<unsigned int>(p)-1) << std::endl;
  return static_cast<unsigned int>(PIECE_EDGE)<(static_cast<unsigned int>(p)-1);
}

template<>
inline bool canMoveOn<WHITE>(Piece p){
  //std::cout << "canMoveOn<WHITE>" << static_cast<int>(PIECE_EMPTY) 
  //	  << "," <<  static_cast<int>(p) << std::endl;
  return static_cast<int>(PIECE_EMPTY)<=static_cast<int>(p);
}

std::ostream& operator<<(std::ostream& os,const Piece piece);
std::ostream& csaShow(std::ostream& os,const Piece piece);

static const int PIECE_SIZE=40;

static inline int numToIndex(int num){ return num>>5; }
static inline int numToOffset(int num){ return num&31; }
static inline int numToMask(int num){ return 1<<(num&31); }

class PieceMask{
 public:
  PieceMask(){
    clearAll();
  }
  inline bool isSet(int num) const{
    return (mask[numToIndex(num)]&numToMask(num))!=0;
  }
  inline void setNum(int num){
    mask[numToIndex(num)]|=numToMask(num);
  }
  inline void setNum0(int num){
    mask[0]|=(1<<num);
  }
  inline void setNum1(int num){
    mask[1]|=numToMask(num);
  }
  inline void xorNum(int num){
    mask[numToIndex(num)]^=numToMask(num);
  }
  inline void xorNum0(int num){
    mask[0]^=(1<<num);
  }
  inline void xorNum1(int num){
    mask[1]^=numToMask(num);
  }
  inline void clearNum(int num){
    mask[numToIndex(num)]&= ~numToMask(num);
  }
  inline void xorMask(int numIndex,int numMask){
    mask[numIndex]^= numMask;
  }
  inline void clearAll(){
    mask[0]=mask[1]=0;
  }
  inline void setAll(){
    mask[0]=0xffffffff; mask[1]=0xff;
  }
  inline unsigned int getMask(int index) const{
    return mask[index];
  }
  inline void setMask(int index,unsigned int val){
    mask[index]=val;
  }
  // private:
  unsigned int mask[2];
};
 bool operator==(const PieceMask &m1, const PieceMask &m2);



std::ostream& operator<<(std::ostream& os,const PieceMask pieceMask);

class NumTable{
 private:
  Ptype ptypes[PIECE_SIZE];
#if 0
  unsigned int masks[PIECE_SIZE];
#endif
  template<Ptype T>
    void initPtype(){
    for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++){
      ptypes[num]=T;
#if 0
      masks[num]=PtypeFuns<T>::indexMask;
#endif
    }
  }
 public:
  NumTable(){
    initPtype<PAWN>();
    initPtype<LANCE>();
    initPtype<KNIGHT>();
    initPtype<SILVER>();
    initPtype<GOLD>();
    initPtype<KING>();
    initPtype<BISHOP>();
    initPtype<RUKE>();
  }
  Ptype getPtype(int num) const{
    assert(validNum(num));
    return ptypes[num];
  }
#if 0
  unsigned int getMaskLow(int num) const{
    assert(validNum(num));
    return masks[num];
  }
#endif
};

extern const NumTable numTable;
#if 0
class NumToPtypeTable{
 private:
  Ptype contents[PIECE_SIZE];
  template<Ptype T>
    void initPtype(){
    for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++)
      contents[num]=T;
  }
 public:
  NumToPtypeTable(){
    initPtype<PAWN>();
    initPtype<LANCE>();
    initPtype<KNIGHT>();
    initPtype<SILVER>();
    initPtype<GOLD>();
    initPtype<KING>();
    initPtype<BISHOP>();
    initPtype<RUKE>();
  }
  const Ptype& operator[](int num) const{
    assert(validNum(num));
    return const_cast<Ptype&>(contents[num]);
  }
};
extern const NumToPtypeTable numToPtype;

class NumToMaskLowTable{
 private:
  unsigned int contents[PIECE_SIZE];
  template<Ptype T>
    void initPtype(){
    for(int num=PtypeTraits<T>::indexMin;num<PtypeTraits<T>::indexLimit;num++)
      contents[num]=PtypeFuns<T>::indexMask;
  }
 public:
  NumToMaskLowTable(){
    initPtype<PAWN>();
    initPtype<LANCE>();
    initPtype<KNIGHT>();
    initPtype<SILVER>();
    initPtype<GOLD>();
    initPtype<KING>();
    initPtype<BISHOP>();
    initPtype<RUKE>();
  }
  const unsigned int& operator[](int num) const{
    assert(validNum(num));
    return const_cast<unsigned int&>(contents[num]);
  }
};
extern const NumToMaskLowTable numToMaskLow;
#endif


extern const unsigned int ptypeToNum[16];
}

#endif /* _PIECE_H */
