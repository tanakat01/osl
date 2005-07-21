/* fixedDepthSearcher.h
 */
#ifndef _CHECKMATE_FIXED_DEPTH_SERCHER_H
#define _CHECKMATE_FIXED_DEPTH_SERCHER_H
#include "osl/checkmate/proofDisproof.h"
#include "osl/move.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace checkmate{
    /**
     * 深さ固定で，その深さまで depth first searchで読む詰将棋.
     * 深さ0で詰み状態かどうか(攻め手の手番の場合)，王手をかける手がないかを判定可能
     * 深さ1で通常の一手詰みを判定(攻め手の手番の場合)
     * 使うのは深さ3位まで?
     * 攻撃側の自殺手はmove generationはしてしまう(safeFilterはかけない）．一手先でチェック
     * NumEffectState専用
     */
    class FixedDepthSearcher
    {
    private:
      int count;
      NumEffectState& state;
    public:
      explicit FixedDepthSearcher(NumEffectState& s)
	:count(0),state(s)
      {
      }
      void addCount()
      {
	count++; 
      }
      int getCount() const
      {
	return count; 
      }
      void setCount(int c)
      {
	count=c;
      }
      /**
       * stateがPから詰む局面かを返す.
       * stateの手番はPと一致しているという前提
       */
      template <Player P>
      ProofDisproof hasCheckmateMove(int depth,Move& best_move);
      /**
       * stateがPによって詰んでいる局面かを返す
       * 今のところ打ち歩詰めには対応していない
       * 王手がかかっていない時には呼ばない
       * stateの手番はalt(P)と一致しているという前提
       * stateはPによって王手がかかっているという前提
       * @param lastMove 打ち歩詰めの判定に必要
       */
      template <Player P>
      ProofDisproof hasEscapeMove(Move lastMove,int depth);

    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMATE_FIXED_DEPTH_SERCHER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
