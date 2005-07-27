/* immediateCheckmate.h
 */
#ifndef _CHECKMATE_IMMEDIATE_CHECKMATE_H
#define _CHECKMATE_IMMEDIATE_CHECKMATE_H
#include "osl/state/numEffectState.h"
#include "osl/move.h"

namespace osl
{
  namespace checkmate
  {
    class ImmediateCheckmate
    {
    public:
      /**
       * 敵玉の8近傍の状態を表すcanMoveMaskを計算する.
       * Dirは相手の玉に対してDir方向で王手をかける位置
       * 0-7 : 敵玉以外の利きがなく，自分の利きがある空白
       *       (駒を打つ候補となりうる点)
       * 8-15 : 敵玉がDirに移動可能
       * 16-23 : 空白か味方の駒(利き次第では移動可能になる)
       * 24-31 : 敵玉以外の利きがなく，自分の利きが2つ以上ある空白，敵駒
       *       (駒を動かす候補となりうる点)
       */
      template<Player P>
      static unsigned int calcCanMoveMask(NumEffectState const& state,Position target);


      template<Player P,bool setBestMove>
      static bool hasCheckmateDrop(NumEffectState const& state,Position target,unsigned int mask,Move& bestMove);

      /**
       * 一手詰めがある局面かどうか判定.
       * 手番の側に王手がかかっている場合は除く
       * 長い利きによる王手は生成しない．
       * pinされている駒の利きがないために詰みになる例も扱わない．
       * @param P(template) - 攻撃側(手番側)のプレイヤー
       * @param state - 局面
       */
      template<Player P>
      static bool hasCheckmateDrop(NumEffectState const& state);

      /**
       * 一手詰めがある局面かどうか判定.
       * 手番の側に王手がかかっている場合は除く
       * 長い利きによる王手は生成しない．
       * pinされている駒の利きがないために詰みになる例も扱わない．
       * @param P(template) - 攻撃側(手番側)のプレイヤー
       * @param state - 局面
       * @param best_move - ある場合に詰めの手を返す
       */
      template<Player P>
      static bool hasCheckmateDrop(NumEffectState const& state,Move &bestMove);
      /**
       *
       */
      static bool hasCheckmateDrop(Player pl,NumEffectState const& state);
      static bool hasCheckmateDrop(Player pl,NumEffectState const& state,Move& bestMove);

      template<Player P,bool setBestMove>
      static bool slowHasCheckmateMoveDirPiece(NumEffectState const& state,Position target,unsigned int mask,Direction d,Position pos,Piece p,Ptype ptype,Move& bestMove);

      template<Player P,bool setBestMove>
      static bool hasCheckmateMoveDirPiece(NumEffectState const& state,Position target,unsigned int mask,Direction d,Position pos,Piece p,Move& bestMove);

      template<Player P,bool setBestMove>
      static bool hasCheckmateMoveDir(NumEffectState const& state,Position target,unsigned int mask,Direction d,Move& bestMove);

      template<Player P,bool setBestMove>
      static bool hasCheckmateMove(NumEffectState const& state,Position target,unsigned int mask,Move& bestMove);

      /**
       * 一手詰めがある局面かどうか判定(move).
       * 手番の側に王手がかかっている場合は除く
       * 長い利きによる王手は生成しない．
       * pinされている駒の利きがないために詰みになる例も扱わない．
       * @param P(template) - 攻撃側(手番側)のプレイヤー
       * @param state - 局面
       */
      template<Player P>
      static bool hasCheckmateMove(NumEffectState const& state);

      /**
       * 一手詰めがある局面かどうか判定(move).
       * 手番の側に王手がかかっている場合は除く
       * 長い利きによる王手は生成しない．
       * pinされている駒の利きがないために詰みになる例も扱わない．
       * @param P(template) - 攻撃側(手番側)のプレイヤー
       * @param state - 局面
       * @param best_move - ある場合に詰めの手を返す
       */
      template<Player P>
      static bool hasCheckmateMove(NumEffectState const& state,Move &bestMove);
      /**
       *
       */
      static bool hasCheckmateMove(Player pl,NumEffectState const& state);
      static bool hasCheckmateMove(Player pl,NumEffectState const& state,Move& bestMove);
    };
  }
}
#endif /* _CHECKMATE_IMMEDIATE_CHECKMATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

