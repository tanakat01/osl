/* effect5x3.h
 */
#ifndef PROGRESS_EFFECT5X3_H
#define PROGRESS_EFFECT5X3_H

#include "osl/state/numEffectState.h"
#include "osl/centering5x3.h"
namespace osl
{
  namespace progress
  {
    /**
     * 玉の周囲5x3の領域に，利きがどの程度あるかを調べる.
     * 
     * TODO:
     * - 仕様の確定
     * -- 複数の利きが同じマスにある場合重ねて数えるかどうか
     * -- 持駒の数の扱い
     * - 差分計算
     * - プレイヤ毎の進行度
     */
    struct Effect5x3
    {
      static int makeProgress(Player defense, const NumEffectState&);
      static int makeProgress(const NumEffectState& state)
      {
	return makeProgress(BLACK, state) + makeProgress(WHITE, state);
      }
    };
  }
}

#endif /* PROGRESS_EFFECT5X3_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
