#ifndef _EFFECTUTIL_H
#define _EFFECTUTIL_H

#include "osl/piece.h"
#include "osl/position.h"
#include "osl/move.h"

#include <iosfwd>
#include <cassert>
namespace osl
{
  /**
   * EffectState を活用するためのメソッド
   * NumSimpleEffect などの公開インターフェースで
   * 使って書けるコード
   */
  struct EffectUtil
  {
    /**
     * effectTarget に利きのあるもっとも安い駒を探す
     * @return 該当する駒または，無ければ PIECE_EMPTY を返す
     * @param P 探す対象の駒の所有者
     * @param effectTarget on board であること
     */
    template <class EffectState>
    static Piece cheapestPiece(Player P, const EffectState&, 
			       Position effectTarget);
    /**
     * pos に利きのある promote 可能な ptype を持つ駒を探す
     * pos が promote 可能なマスかどうかは検査しない
     * @return 該当する駒または，無ければ PIECE_EMPTY を返す
     * @param P 探す対象の駒の所有者
     * @param effectTarget on board であること
     */
    template <class EffectState>
    static Piece promotablePiece(Player P, const EffectState&, 
				 Position effectTarget);


    /** 
     * Player P の王に敵から利きがあるかどうかを調べる
     */
    template <class EffectState>
    static bool isKingInCheck(Player P, const EffectState& state)
    {
      const Position kingPosition=state.getKingPosition(P);
      return state.hasEffectBy(alt(P), kingPosition);
    }
    /** 
     * target にある利きを全て表示する
     */
    template <class EffectState>
    static void showEffect(const EffectState& state, Position target,
			   std::ostream&);

    /**
     * Move m を指した後の利き(open を除く)を全て列挙し Position を f に渡す
     */
    template <class State, class Function>
    static void forEachEffectOfMove(const State& state, Move m, Function& f);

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
    struct SelectPromotable;
    struct ShowEffect;
  };

  
} // namespace osl

#endif /* _EFFECTUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
