#ifndef _PIECE_H
#define _PIECE_H
#include "osl/bitOp.h"
#include "osl/board.h"
#include "osl/player.h"
#include "osl/ptype.h"

namespace osl{

#define NEW_PIECE(owner,ptype,num,position)\
  ((static_cast<int>(owner)<<20)|(static_cast<int>(ptype)<<16)|((num)<<8)|\
   static_cast<int>(position))

  /**
   * 駒はptypeo(-15 - 15), 番号(0-39), ポジション(0-0xff)からなる 
   * 上位16 bitでptypeo, 8bitで番号, 8bitでポジションとしてみる?/
   * どちらにしろ 16 bitでは収まらない
   */
  enum Piece{
    PIECE_EMPTY=NEW_PIECE(BLACK,PTYPE_EMPTY,0,OFFBOARD),
    PIECE_EDGE=NEW_PIECE(WHITE,PTYPE_EDGE,0,OFFBOARD),
#if 0
    PIECE_MAX=  0xffffffffu,
#else
    /** 32bit 確保するためのおまじない */
    PIECE_MIN= -0x7fffffff,
    /** 32bit 確保するためのおまじない */
    PIECE_MAX=  0x7fffffff,
#endif
  };

  inline Piece newPiece(Player owner,Ptype ptype,int num,Position position){
    return static_cast<Piece>(NEW_PIECE(owner,ptype,num,position));
  }

  inline Ptype getPtype(Piece piece){
    return static_cast<Ptype>((static_cast<int>(piece)>>16)&0xf);
  }

  inline PtypeO getPtypeO(Piece piece){
    return static_cast<PtypeO>(static_cast<int>(piece)>>16);
  }

  /**
   * pのgetPtypeOがptypeOと一致していたら0を
   * 一致していなかった負の値を返す
   */
  inline unsigned int isPtypeOMask(Piece p,PtypeO ptypeO){
    int ret= -((static_cast<int>(p)&0x00ff0000)^
	       ((static_cast<int>(ptypeO)<<16)&0x00ff0000));
    assert( (getPtypeO(p)==ptypeO && ret==0) ||
	    (getPtypeO(p)!=ptypeO && ret<0));
    return static_cast<unsigned int>(ret);
  }

  inline int getNum(Piece piece){
    return (static_cast<int>(piece)>>8)&0xff;
  }

  inline Position getPosition(Piece piece){
    return static_cast<Position>(static_cast<int>(piece)&0xff);
  }

  // must be offset rather than position
  inline Piece& operator+=(Piece& piece,Offset offset){
    piece=static_cast<Piece>(static_cast<int>(piece)+static_cast<int>(offset));
    return piece;
  }

  inline Piece setPosition(Piece piece,int position){
    return static_cast<Piece>((static_cast<int>(piece)&0xfffffe00)+position);
  }

  inline bool isOnBoard(Piece piece){
    return !isOffBoard(getPosition(piece));
  }

  /**
   * piece がプレイヤーPの持ち物でかつボード上にある駒の場合は true.
   * 敵の駒だったり，駒台の駒だったり，PIECE_EMPTY, PIECE_EDGEの場合は false
   * @param P(template) - プレイヤー
   * @param piece - 
   */
  template<Player P>
  bool isOnBoardByOwner(Piece piece);

  template<> inline
  bool isOnBoardByOwner<BLACK>(Piece piece){
    return static_cast<int>(static_cast<unsigned int>(piece)&0xfff000ff)>0;
  }

  template<> inline
  bool isOnBoardByOwner<WHITE>(Piece piece){
    return (static_cast<unsigned int>(piece)&0xfff000ff)>0xfff00000;
  }

  /**
   * isOnBoardByOwner の通常関数のバージョン.
   * 速いわけではないが，便宜のため．
   */
  inline bool isOnBoardByOwner(Player owner, Piece piece)
  {
    if (owner == BLACK)
      return isOnBoardByOwner<BLACK>(piece);
    else
      return isOnBoardByOwner<WHITE>(piece);
  }

  inline bool validNum(int num){
    return 0<=num && num<=39;
  }

  /* PROMOTE不可なpieceに適用するとバグが出る */
  inline Piece promote(Piece piece){
    return static_cast<Piece>(static_cast<int>(piece)-0x80000);
  }

  /* PROMOTE不可なpieceに適用してもOK  */
  inline Piece unpromote(Piece piece){
    return (Piece)((int)piece|0x80000);
  }

  /**
   * 取られたpieceは unpromoteして，Positionは0に
   * 相手の持ちものになる
   */
  inline Piece captured(Piece piece){
    // return (Piece)((((int)piece|0x80000)&0xffffff00)^0xfff00000);
    // をoptimizeする
    return static_cast<Piece>((static_cast<int>(piece)&0xfff7ff00)^0xfff80000);
  }

  inline Piece unCaptured(Piece piece,Position to,Ptype ptype){
    piece+=to-OFFBOARD;
    return static_cast<Piece>((static_cast<int>(piece)^0xfff00000)&((static_cast<int>(ptype)<<(19-3))|0xfff7ffff));
  }


  inline Piece promoteWithMask(Piece piece,int promoteMask){
    return static_cast<Piece>(static_cast<int>(piece)-promoteMask);
  }
  inline Piece unpromoteWithMask(Piece piece,int promoteMask){
    return static_cast<Piece>(static_cast<int>(piece)+promoteMask);
  }

  inline Piece checkPromote(Piece piece,int promotep){
    return promoteWithMask(piece,promotep<<19);
  }

  inline Piece checkUnpromote(Piece piece,int promotep){
    return unpromoteWithMask(piece,promotep<<19);
  }

  /**
   * promote可能な種類の駒がpromoteしているかどうかをチェックする
   * @param piece - チェックする駒(金, 王以外)
   */
  inline bool isPromoted(Piece piece){
    assert(getPtype(piece)!=KING && getPtype(piece)!=GOLD);
    return (static_cast<int>(piece)&(1<<19))==0;
  }



  inline bool isEmpty(Piece piece){
    return piece==PIECE_EMPTY;
  }

  inline bool isEdge(Piece piece){
    return piece==PIECE_EDGE;
  }

  /**
   * 速度は求めない
   */
  inline bool isPiece(Piece piece){
    return !isEmpty(piece) && !isEdge(piece);
  }

  inline Player getOwner(Piece piece){
    assert(isPiece(piece));
    return static_cast<Player>(static_cast<int>(piece)>>20);
  }

  /** Player Pの駒が，board[]がpの点に移動できるか? 
   * 相手の駒かEMPTYなら良い
   */
  template<Player P>
  bool canMoveOn(Piece p);

  /**
   * PIECE_EMPTY 0x00000000
   * BLACK_PIECE 0x000Xxxxx X>=2
   * PIECE_EDGE  0xfff00000
   * WHITE_PIECE 0xfffXxxxx X>=2
   * PlayerがBLACKの時は，
   * PIECE_EMPTY 0x00000000
   * WHITE_PIECE 0xfffXxxxx X>=2
   * だけTRUEになるようにする
   */
  template<>
  inline bool canMoveOn<BLACK>(Piece p){
    return static_cast<unsigned int>(PIECE_EDGE)<(static_cast<unsigned int>(p)-1);
  }

  /**
   * PlayerがBLACKの時は，
   * PIECE_EMPTY 0x00000000
   * BLACK_PIECE 0x000Xxxxx X>=2
   * だけTRUEになるようにする
   */
  template<>
  inline bool canMoveOn<WHITE>(Piece p){
    return static_cast<int>(PIECE_EMPTY)<=static_cast<int>(p);
  }

  std::ostream& operator<<(std::ostream& os,const Piece piece);

  const int PIECE_SIZE=40;

  class NumTable{
  private:
    CArray<Ptype, PIECE_SIZE> ptypes;
    template<Ptype T>
    void initPtype();
  public:
    NumTable();
    Ptype getPtype(int num) const{
      assert(validNum(num));
      return ptypes[num];
    }
  };

  extern const NumTable numTable;

  // Note: NumToPtypeTable and NumToMaskLowTable
  // were moved into piece.cc because they are in #if 0 ... #endif

  extern const CArray<unsigned int, 16> ptypeToNum;
}

#endif /* _PIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
