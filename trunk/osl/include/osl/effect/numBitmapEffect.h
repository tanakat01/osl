#ifndef _NUM_BITMAP_EFFECT_H
#define _NUM_BITMAP_EFFECT_H

#include "osl/container/pieceMask.h"

namespace osl 
{
  namespace effect
  {
  /**
   * 現在の定義 (2004/4/13以降)
   * - 0-39 : 0-39の利き
   * - 40-47 : 32-39の長い利き
   *
   * 以前の定義
   * - 0-31 : 0-31の直接効き
   * - 32-39 : 32-39の短い効き(obsolete および32-39の短い間接効き)
   * - 40-47 : 32-39の長い効き(obsoleteおよび32-39の長い間接効き)
   */
  class NumBitmapEffect : public PieceMask
  {
  public:
    NumBitmapEffect(){
      resetAll();
    }
  };
  } // namespace effect
} // namespace osl
#endif // _NUM_BITMAP_EFFECT_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
