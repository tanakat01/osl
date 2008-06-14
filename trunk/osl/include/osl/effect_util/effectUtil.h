#ifndef _EFFECTUTIL_H
#define _EFFECTUTIL_H

#include "osl/state/numEffectState.h"
#include "osl/misc/carray.h"
#include "osl/container/pieceVector.h"

#include <iosfwd>
#include <cassert>

namespace osl
{
  namespace state
  {
    class SimpleState;
  }
  namespace container
  {
    class PieceVector;
  }

  namespace effect_util
  {
    using state::SimpleState;
  /**
   * EffectState を活用するためのメソッド
   * NumSimpleEffect などの公開インターフェースで
   * 使って書けるコード
   */
  struct EffectUtil
  {
    /**
     * effectTarget に利きのあるもっとも安い駒を探す
     * @return 該当する駒または，無ければ Piece::EMPTY() を返す
     * @param P 探す対象の駒の所有者
     * @param effectTarget on board であること
     */
    template <class EffectState>
    static Piece cheapestPiece(Player P, const EffectState&, 
			       Position effectTarget);
    static Ptype cheapestPtype(Player P, const NumEffectState&, 
			       Position effect_target);
    /**
     * pos に利きのある promote 可能な ptype を持つ駒を探す
     * pos が promote 可能なマスかどうかは検査しない
     * @return 該当する駒または，無ければ Piece::EMPTY() を返す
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
      const Position king_position=state.getKingPosition(P);
      // 詰将棋では自玉がないこともある．
      if (king_position.isPieceStand()) 
	return false;
      return state.hasEffectBy(alt(P), king_position);
    }
    /** 
     * Player P の王に利きのある敵の駒を調べる
     * @return 利きが無ければ Piece::EMPTY() を返す
     */
    template <class EffectState>
    static Piece kingAttackPiece(Player P, const EffectState& state)
    {
      const Position king_position = state.getKingPosition(P);
      // 詰将棋では自玉がないこともある．
      if (king_position.isPieceStand()) 
	return Piece::EMPTY();
      return state.hasEffectPiece(alt(P), king_position);
    }
    /** 
     * target にある利きを全て表示する
     */
    template <class EffectState>
    static void showEffect(const EffectState& state, Position target,
			   std::ostream&);

    /**
     * PtypeO が Position にいると仮定した時にの利きを列挙.
     * 盤面が実際と違うと長い利きが不正確になる
     * @param InterestEmpty 空白のマスに興味があるか
     */
    template <class State, class Function, bool InterestEmpty>
    static void forEachEffectOfPtypeO(const State& state, Position, PtypeO,
				      Function& f);
    template <Player P, class State, class Function, bool InterestEmpty>
    static void forEachEffectOfPtypeO(const State& state, Position, Ptype,
				      Function& f);
    /**
     * Move m を指した後の利き(open を除く)を全て列挙し Position を f に渡す.
     * 長い利きは自分が動く前の影に邪魔されて不正確に止まる
     * @param InterestEmpty 空白のマスに興味があるか
     */
    template <class State, class Function, bool InterestEmpty>
    static void forEachEffectOfMove(const State& state, Move m, Function& f);
    template <class State, class Function>
    static void forEachEffectPositionOfMove(const State& state, Move m, Function& f)
    {
      forEachEffectOfMove<State,Function,true>(state, m, f);
    }
    template <class State, class Function>
    static void forEachEffectPieceOfMove(const State& state, Move m, Function& f)
    {
      forEachEffectOfMove<State,Function,false>(state, m, f);
    }
    
    /**
     * Move m を指した後の，Player target の駒への利き(open を除く)を
     * 調べて(KING 以外で)最も価値の高い駒を返す．
     * 無ければ Piece::EMPTY() を返す．
     */
    static Piece mostValuableEffectOfMoveNotKing(Player target, 
						 const SimpleState& state, Move m);

    /**
     * Move m を指した後の，Player target の駒への利き(open を除く)を
     * 調べて(KING 以外で)最も価値の高い駒を二つ返す．
     * 無ければ Piece::EMPTY() を返す．
     */
    static void mostValuableEffectOfMoveNotKing(Player target, 
						const SimpleState& state, 
						Move m, CArray<Piece,2>& out);

    /**
     * 玉の素抜きなしに合法手でtargetに移動可能かを判定
     * @param king 玉 (玉で取る手は考えない)
     * @return 移動可能な駒があれば，安全な駒を一つ．なければ Piece::EMPTY()
     * @see osl::move_classifier::PawnDropCheckmate
     */
    template <Player P, class EffectState>
    static Piece safeCaptureNotByKing(const EffectState& state, Position target,
				    Piece king);
    template <class EffectState>
    static Piece safeCaptureNotByKing(Player P, const EffectState& state, 
				      Position target)
    {
      const Piece king = state.getKingPiece(P);
      if (P == BLACK)
	return safeCaptureNotByKing<BLACK,EffectState>(state, target, king);
      else
	return safeCaptureNotByKing<WHITE,EffectState>(state, target, king);
    }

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
    /**
     * target に利きのあるPieceをoutに格納する
     */
    template <class EffectState>
    static void findEffect(Player P, const EffectState& state, Position target,
			   container::PieceVector& out);
    /**
     * fromからmoveへのmoveがある場所へのOpen Attackになっているか.
     * @param P(template) - moveの主体であり，利きの主体であるプレイヤ.
     * @param state - 動かす前の状態
     * @param target - 調べたい盤上の場所
     * @param from - 移動前の駒
     * @param to - 移動後の駒
     */
    template<Player P>
    static bool isOpenAttackMove(const SimpleState& state, Position target, Position from, Position to);
    /**
     * あるmoveがある場所への利きを増やすかどうか.
     * @param P(template) - moveの主体であり，利きの主体であるプレイヤ.
     * @param state - 動かす前の状態
     * @param target - 調べたい盤上の場所
     * @param move - state上でのPによる合法手
     * 長い利きは自分が動く前の影に邪魔されて不正確に止まるが，
     * その場合は元々利きがあった場合なので良しとする．
     */
    template<Player P>
    static bool isAddEffectMove(const SimpleState& state, Position target,Move move);

    /**
     * state の position に ptypeo があった場合を仮定して，脅威をoutに集める
     */
    template <class EvalT>
    static void findThreat(const NumEffectState& state, Position position,
			   PtypeO ptypeo, PieceVector& out);

    class SelectMostValuable;
    template <class EvalT>
    class FindThreat;
    template <int N> class SelectMostValuableN;
    template <class EffectState> class SafeCapture;
  };

  } // namespace effect_util
  using effect_util::EffectUtil;
} // namespace osl

#endif /* _EFFECTUTIL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
