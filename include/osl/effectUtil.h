#ifndef _EFFECTUTIL_H
#define _EFFECTUTIL_H

#include "osl/piece.h"
#include "osl/position.h"

#include "osl/pieceEval.h"
#include <cassert>
namespace osl
{
  /**
   * EffectState を活用するためのメソッド
   * NumSimpleEffect や NullBoardEffect などの公開インターフェースで
   * 使って書けるコード
   */
  struct EffectUtil
  {
    /**
     * pos に利きのあるもっとも安い駒を探す
     * @return 駒または，利きが無ければ PIECE_EMPTY を返す
     * @param P 探す対象の駒の所有者
     * @param pos on board であること
     */
    template <class EffectState>
    static Piece cheapestEffectPiece(Player P, const EffectState&, Position pos);
    /**
     * forEachEffect の Player のtemplate 引数を通常の引数にしたバージョン
     * @param P 探す対象の駒の所有者
     * @param pos に利きのある駒を探す
     */
    template <class EffectState, class Action>
    static void forEachEffect(Player P, const EffectState& state, Position pos, 
			      Action& a)
    {
      if (P == BLACK)
	state.template forEachEffect<BLACK>(pos,a);
      else
	state.template forEachEffect<WHITE>(pos,a);
    }
    struct SelectCheapest;
  };

  
} // namespace osl

#endif /* _EFFECTUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
