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
   */
  class AddEffectTable
  {
    CArray<NearMask,(8*BOARD_WIDTH+8)*2+1> nearMask[PTYPE_SIZE];
    CArray<NearMask,(8*BOARD_WIDTH+8)*2+1> nearMaskWithPromote[PTYPE_SIZE];
    CArray<NearMask,(8*BOARD_WIDTH+8)*2+1> nearMaskLong[PTYPE_SIZE];
    /** 実は 4 bit * 8 のテーブルにするのが自然だった */
    CArray2d<Offset,(8*BOARD_WIDTH+8)*2+1,8> offsetLong[PTYPE_SIZE];
    CArray<NearMask,(8*BOARD_WIDTH+8)*2+1> nearMaskPBISHOP;
    CArray2d<Offset,(8*BOARD_WIDTH+8)*2+1,8> offsetPBISHOP;
    CArray<NearMask,(8*BOARD_WIDTH+8)*2+1> nearMaskPROOK;
    CArray2d<Offset,(8*BOARD_WIDTH+8)*2+1,8> offsetPROOK;
    void setNearMaskLong(Ptype ptype,Offset offset);
  public:
    AddEffectTable();
    NearMask getNearMask(Ptype ptype,Offset offset) const{
      assert(isValid(ptype));
      return nearMask[ptype][static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
    NearMask getNearMaskWithPromote(Ptype ptype,Offset offset) const{
      assert(isValid(ptype));
      return nearMaskWithPromote[ptype][static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
    NearMask getNearMaskLong(Ptype ptype,Offset offset) const{
      assert(isValid(ptype));
      return nearMaskLong[ptype][static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
    Offset getOffsetLong(Ptype ptype,Offset offset,int n){
      assert(isValid(ptype) && 0<=n && n<8);
      return offsetLong[ptype](static_cast<int>(offset)+8*BOARD_WIDTH+8,n);
    }
    NearMask getNearMaskPBISHOP(Offset offset) const{
      return nearMaskPBISHOP[static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
    Offset getOffsetPBISHOP(Offset offset,int n){
      assert(0<=n && n<8);
      return offsetPBISHOP(static_cast<int>(offset)+8*BOARD_WIDTH+8,n);
    }
    NearMask getNearMaskPROOK(Offset offset) const{
      return nearMaskPROOK[static_cast<int>(offset)+8*BOARD_WIDTH+8];
    }
    Offset getOffsetPROOK(Offset offset,int n){
      assert(0<=n && n<8);
      return offsetPROOK(static_cast<int>(offset)+8*BOARD_WIDTH+8,n);
    }
  };

  extern AddEffectTable addEffectTable;

}
#endif /* _ADD_EFFECT_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
