#ifndef _EFFECT_PASS_H
#define _EFFECT_PASS_H
#include "direction.h"
#include "ptype.h"
#include "piece.h"
#include "board.h"

namespace osl{
  // 黒の効き
  // ビット 0-7は各方向のパスが抜けるかどうか?
  // ビット 8-15は各方向のパスを1つのばすかどうか
  // 白の効き
  // ビット 16-23は各方向(黒から見た)のパスが抜けるかどうか?
  // ビット 24-31は各方向(黒から見た)のパスを1つのばすかどうか
  enum EffectPass{
    EFFECT_PASS__MIN=0,
    EFFECT_PASS_EMPTY=0x00ff00ff,
    EFFECT_PASS__MAX=0xffffffff
  };
  
  class PtypeOToEffectPass{
  protected:
    EffectPass masks[PTYPEO_SIZE];
  public:
    PtypeOToEffectPass(){
      init();
    }
    void init();
    EffectPass getEffectPass(PtypeO ptypeo) const{
      assert(PTYPEO_MIN<=ptypeo && ptypeo<=PTYPEO_MAX);
      return masks[ptypeo-PTYPEO_MIN];
    }
  };
  extern PtypeOToEffectPass ptypeOToEffectPass;
  
}
#endif // _EFFECT_PASS_H
