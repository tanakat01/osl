#ifndef _MOVE_GENERATOR_ADD_EFFECT8_H
#define _MOVE_GENERATOR_ADD_EFFECT8_H
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/state/numEffectState.h"
#include "osl/move_action/store.h"
#include "osl/misc/loki.h"

namespace osl
{
  namespace move_generator
  {
    /**
     * 敵の8近傍に利きを付ける．
     * 王手の手は重複を避けるために，なるべく生成しない
     * (意図せずに王手になるのは仕方がない)
     * @param P(template) - 手番の側のプレイヤー
     */
    template<Player P>
    class AddEffect8
    {
    public:
      /**
       * 敵の8近傍に利きを付ける手の生成．
       * 欲しい仕様は8近傍のどこかにこれまで利きのなかった駒の利きが追加されること．
       * \li 全体としてそのマスへの利きが減っても可．
       * (例)
       *   *  *  *      *  * +GI
       *  -OU * +GI  ->-OU *  *
       *   *  *  *      *  *  *
       * 21,23の利きは減っているが22の利きが発生している
       * \li 王手は除外する．
       * \li 王によって8近傍に利きをつける手も除外する．
       * \li 自殺手は生成してしまってもよい．
       * \li 盤外に利きを付けてしまうこともある．
       * open attackは同じ手を2回生成してしまうことがある．
       * effectUtilを使えばOK -> 未
       * open attackは王手を生成してしまうことがある．
       * TODO: pawn等は常に成る -> DONE
       * 2段目の香車は必ず成る -> DONE
       * 飛車角のdrop以外と飛車角のdrop 
       * 飛車角のdropは全部作らない
       * - 敵の利きのない一番近いところと二番目に近いところのみ作る -> DONE
       * -> 本当は自分のlongをふさがないものが欲しい -> 未
       * 勝つ可能性が高いときのみ追加利きもつける -> 未
       * 歩の前には歩以外は?? -> 未
       * 利きの数が(敵玉も含めて)even以上の時 -> 未
       * @param state - 対象とする局面
       * @param action - 手が存在した時に呼び出すコールバック関数
       */
      template<class Action>
      static void generate(const NumEffectState& state,Action& action);
      /**
       * 大駒のdrop以外
       */
      template<class Action>
      static void generateNotBigDrop(const NumEffectState& state,Action& action);
      /**
       * 大駒のdrop
       */
      template<class Action>
      static void generateBigDrop(const NumEffectState& state,Action& action);
    };

    struct GenerateAddEffect8
    {
      /**
       * 対象とするマスに利きを付ける手を生成する.
       * 内部でSafeFilter をかける．
       * Note: Action がPlayerで型付けされていると，無駄があるのでStore限定に
       */
      static void generate(Player player, const NumEffectState& state,
			   move_action::Store& store);
      static void generateBigDrop(Player player, const NumEffectState& state,
			   move_action::Store& store);
      static void generateNotBigDrop(Player player, const NumEffectState& state,
			   move_action::Store& store);
    };
  }
}
#endif /* _MOVE_GENERATOR_ADD_EFFECT8_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
