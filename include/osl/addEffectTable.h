#ifndef _ADD_EFFECT_TABLE_H
#define _ADD_EFFECT_TABLE_H
#include "osl/ptype.h"
#include "osl/board.h"
#include "osl/carray.h"
#include "osl/carray2d.h"

namespace osl{
  /**
   * board baseとpiece baseの2種類が考えられる
   * 折衷案が良い？
   * 10近傍について canMoveTo 10 ビット, canPutTo 10 ビット とってみる
   * ptypeとoffsetに関して tableを作る
   */
  typedef unsigned int NearMask;
   
  /**
   * 利きをつける手を生成するためのテーブル．
   * 
   */
  class AddEffectTable
  {
    CArray<NearMask,OFFSET32_SIZE> nearMask[PTYPE_SIZE];
    CArray<NearMask,OFFSET32_SIZE> nearMaskWithPromote[PTYPE_SIZE];
    CArray<NearMask,OFFSET32_SIZE> nearMaskLong[PTYPE_SIZE];
    /** 実は 4 bit * 8 のテーブルにするのが自然だった */
    CArray2d<Offset,OFFSET32_SIZE,8> offsetLong[PTYPE_SIZE];
    CArray<NearMask,OFFSET32_SIZE> nearMaskPBISHOP;
    CArray2d<Offset,OFFSET32_SIZE,8> offsetPBISHOP;
    CArray<NearMask,OFFSET32_SIZE> nearMaskPROOK;
    CArray2d<Offset,OFFSET32_SIZE,8> offsetPROOK;
    void setNearMaskLong(Ptype ptype,int dx, int dy);
  public:
    AddEffectTable();
    /**
     * @param P(template) - 手番のプレイヤー
     * @param ptype - 動かそうとする駒の種類
     * @param from - 動かそうとする駒の位置
     * @param to - 利きをつけたいマス
     */
    template<Player P>
    NearMask getNearMask(Ptype ptype,Position from, Position to) const{
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return nearMask[ptype][static_cast<int>(offset32)-OFFSET32_MIN];
    }
    template<Player P>
    NearMask getNearMaskWithPromote(Ptype ptype,Position from, Position to) const{
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return nearMaskWithPromote[ptype][static_cast<int>(offset32)-OFFSET32_MIN];
    }
    template<Player P>
    NearMask getNearMaskLong(Ptype ptype,Position from, Position to) const{
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return nearMaskLong[ptype][static_cast<int>(offset32)-OFFSET32_MIN];
    }
    template<Player P>
    Offset getOffsetLong(Ptype ptype,Position from, Position to,int n){
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to) && 
	     0<=n && n<8);
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return offsetLong[ptype](static_cast<int>(offset32)-OFFSET32_MIN,n);
    }
    template<Player P>
    NearMask getNearMaskPBISHOP(Position from, Position to) const{
      assert(isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return nearMaskPBISHOP[static_cast<int>(offset32)-OFFSET32_MIN];
    }
    template<Player P>
    Offset getOffsetPBISHOP(Position from, Position to,int n){
      assert(isOnBoard(from) && isOnBoard(to) && 0<=n && n<8);
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return offsetPBISHOP(static_cast<int>(offset32)-OFFSET32_MIN,n);
    }
    template<Player P>
    NearMask getNearMaskPROOK(Position from, Position to) const{
      assert(isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return nearMaskPROOK[static_cast<int>(offset32)-OFFSET32_MIN];
    }
    template<Player P>
    Offset getOffsetPROOK(Position from, Position to,int n){
      assert(isOnBoard(from) && isOnBoard(to) && 0<=n && n<8);
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return offsetPROOK(static_cast<int>(offset32)-OFFSET32_MIN,n);
    }
  };

  extern AddEffectTable addEffectTable;

}
#endif /* _ADD_EFFECT_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
