#ifndef _PIECE_H
#define _PIECE_H
#include "osl/bitOp.h"
#include "osl/board.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/loki.h"

namespace osl
{
  /**
   * 駒.
   * 駒はptypeo(-15 - 15), 番号(0-39), ポジション(0-0xff)からなる 
   * 上位16 bitでptypeo, 8bitで番号, 8bitでポジションとしてみる?/
   * どちらにしろ 16 bitでは収まらない
   */
  class Piece
  {
    int piece;

    Piece(int p) : piece(p)
    {
    }
  public:
    static const Piece makeDirect(int value) { return Piece(value); }
    int intValue() const { return piece; }
    static const Piece EMPTY()  { return Piece(BLACK,PTYPE_EMPTY,0,Position::STAND()); }
    static const Piece EDGE() { return Piece(WHITE,PTYPE_EDGE,0,Position::STAND()); }
    
    Piece(Player owner, Ptype ptype, int num, Position position)
      : piece((static_cast<int>(owner)<<20)
	      |(static_cast<int>(ptype)<<16)
	      |((num)<<8)| position.uintValue())
    {
    }
    Piece() : piece(EMPTY().piece)
    {
    }
    Ptype ptype() const {
      return static_cast<Ptype>((piece>>16)&0xf);
    }
    PtypeO ptypeO() const {
      return static_cast<PtypeO>(piece>>16);
    }

    int number() const {
      return (piece>>8)&0xff;
    }

    const Position position() const {
      return Position::makeDirect(piece&0xff);
    }

    Piece& operator+=(Offset offset) {
      piece += offset.intValue();
      return *this;
    }

    void setPosition(Position position) {
      piece = (piece&0xfffffe00)+position.uintValue();
    }
  private:
    bool isOnBoardByOwner(Int2Type<BLACK>) const {
      return static_cast<int>(static_cast<unsigned int>(piece)&0xfff000ff)>0;
    }
    bool isOnBoardByOwner(Int2Type<WHITE>) const {
      return (static_cast<unsigned int>(piece)&0xfff000ff)>0xfff00000;
    }
  public:
    /**
     * piece がプレイヤーPの持ち物でかつボード上にある駒の場合は true.
     * 敵の駒だったり，駒台の駒だったり，Piece::EMPTY(), PIECE_EDGEの場合は false
     * @param P(template) - プレイヤー
     * @param piece - 
     */
    template<Player P>
    bool isOnBoardByOwner() const { return isOnBoardByOwner(Int2Type<P>()); }
    /**
     * isOnBoardByOwner の通常関数のバージョン.
     * 速いわけではないが，便宜のため．
     */
    bool isOnBoardByOwner(Player owner) const
    {
      if (owner == BLACK)
	return isOnBoardByOwner<BLACK>();
      else
	return isOnBoardByOwner<WHITE>();
    }

    /* PROMOTE不可なpieceに適用不可 */
    const Piece promote() const {
      assert(canPromote(ptype()));
      return Piece(piece-0x80000);
    }

    /* PROMOTE不可なpieceに適用可  */
    const Piece unpromote() const {
      return Piece((int)piece|0x80000);
    }

    /**
     * 取られたpieceを作成. unpromoteして，Positionは0に
     * 相手の持ちものにする
     */
    const Piece captured() const {
      // return (Piece)((((int)piece|0x80000)&0xffffff00)^0xfff00000);
      // をoptimizeする
      return Piece((piece&0xfff7ff00)^0xfff80000);
    }

    const Piece promoteWithMask(int promote_mask) const {
      assert(! (isPromoted() && promote_mask));
      return Piece(piece - promote_mask);
    }
    const Piece unpromoteWithMask(int promote_mask) const {
      assert(isPromoted() || (promote_mask == 0));
      return Piece(piece + promote_mask);
    }

    const Piece checkPromote(bool promotep) const {
      return promoteWithMask(promotep<<19);
    }
    const Piece checkUnpromote(bool promotep) const {
      return unpromoteWithMask(promotep<<19);
    }

    /**
     * promoteした駒かどうかをチェックする
     */
    bool isPromoted() const { return osl::isPromoted(ptype()); }

    /**
     * promote可能な種類の駒がpromoteしているかどうかをチェックする
     * @param piece - チェックする駒(金, 王以外)
     */
    bool isPromotedNotKingGold() const {
      assert(ptype()!=KING && ptype()!=GOLD);
      return (piece&(1<<19))==0;
    }

    bool operator==(const Piece& o) const { return piece == o.piece; }
    bool operator!=(const Piece& o) const { return ! (*this == o); }
    bool isEmpty() const { return *this == EMPTY(); }
    bool isEdge() const { return *this == EDGE(); }

    bool isPiece() const { return !isEmpty() && !isEdge(); }

    Player owner() const {
      assert(isPiece());
      return static_cast<Player>(piece>>20);
    }
  private:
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
    bool canMoveOn(Int2Type<BLACK>) const {
      return (static_cast<unsigned int>(EDGE().piece)
	      < (static_cast<unsigned int>(piece)-1));
    }
    /**
     * PlayerがWHITEの時は，
     * PIECE_EMPTY 0x00000000
     * BLACK_PIECE 0x000Xxxxx X>=2
     * だけTRUEになるようにする
     */
    bool canMoveOn(Int2Type<WHITE>) const {
      return EMPTY().piece <= piece;
    }
  public:
    /** Player Pの駒が，thisの上に移動できるか?
     * @return thisが相手の駒かEMPTYならtrue
     * @param P 手番
     */
    template<Player P>
    bool canMoveOn() { return canMoveOn(Int2Type<P>()); }

    bool isOnBoard() const {
      assert(position().isValid());
      return ! position().isPieceStand();
    }
    /**
     * pのgetPtypeOがptypeOと一致していたら0を
     * 一致していなかった負の値を返す
     */
    unsigned int ptypeOMask(PtypeO ptypeO) const {
      const int ret= -((piece&0x00ff0000)^
		       ((static_cast<int>(ptypeO)<<16)&0x00ff0000));
      assert( (this->ptypeO()==ptypeO && ret==0) ||
	      (this->ptypeO()!=ptypeO && ret<0));
      return static_cast<unsigned int>(ret);
    }
  };

  inline bool operator<(Piece l, Piece r)
  {
    return l.intValue() < r.intValue();
  }

  std::ostream& operator<<(std::ostream& os,const Piece piece);

  const int PIECE_SIZE=40;

  class PieceTable
  {
  private:
    CArray<Ptype, PIECE_SIZE> ptypes;
    template<Ptype T>
    void initPtype();
  public:
    PieceTable();
    Ptype getPtypeOf(int num) const{
      assert(validNumber(num));
      return ptypes[num];
    }
    static bool validNumber(int num) {
      return 0<=num && num<=39;
    }
  };

  extern const PieceTable Piece_Table;
}

#endif /* _PIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
