#ifndef _EFFECT_PASS_H
#define _EFFECT_PASS_H
#include "osl/direction.h"
#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/board.h"
#include "osl/carray.h"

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
    CArray<EffectPass, PTYPEO_SIZE> masks;
  public:
    PtypeOToEffectPass(){
      init();
    }
  private:
    void init();
  public:
    EffectPass getEffectPass(PtypeO ptypeo) const{
      assert(isValidPtypeO(ptypeo));
      return masks[ptypeo-PTYPEO_MIN];
    }
  };
  extern const PtypeOToEffectPass PtypeO_To_Effect_Pass;
  
}
#endif // _EFFECT_PASS_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
