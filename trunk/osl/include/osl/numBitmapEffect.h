#ifndef _NUM_BITMAP_EFFECT_H
#define _NUM_BITMAP_EFFECT_H

#include "osl/effect.h"
#include "osl/effectPass.h"
#include <iostream>
#include <boost/static_assert.hpp>

namespace osl {
  // 効きをbitmapで表現する方法
  // 1: 効きを駒番号ベース(0-39)のビットマップ NumBitmapEffectTable
  //    + 64 bit 必要
  //    + 駒の種類を必要とする場合は有力? DirBimapEffectTable
  // 2: 効きを方向ベース
  //    + 方向12ビット + 遠効きは駒番号
  //    + 敵と味方の効きを分けると結局は64ビット?
  //    + 12 + 12 + 8 bit で押えることは可能
  // 効きをリストで表現する方法
  // 3: NumListEffectTable
  
  
  class NumBitmapEffect : public PieceMask{
  public:
    NumBitmapEffect(){
      clearAll();
    }
  };
  std::ostream& operator<<(std::ostream& os,const NumBitmapEffect& effectMask);

}
#endif // _NUM_BITMAP_EFFECT_H
