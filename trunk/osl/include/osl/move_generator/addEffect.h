#ifndef _MOVE_GENERATOR_ADD_EFFECT_H
#define _MOVE_GENERATOR_ADD_EFFECT_H
#include "osl/loki.h"
#include "osl/move_generator/drop.h"
#include "osl/move_generator/open.h"
#include "osl/addEffectTable.h"
#include <boost/static_assert.hpp>

namespace osl
{
  namespace move_generator
  {
    /**
     * AddEffect の部品
     */
    template<Player P,Ptype T,bool isAttackToKing=false>
    struct AddEffectShort
    {
      BOOST_STATIC_ASSERT((PtypeTraits<T>::isBasic));
      BOOST_STATIC_ASSERT((PtypeTraits<T>::canPromote));
      /**
       * 足の短い駒による利きの生成
       * @param P(template) - 攻撃側のプレイヤー
       * @param T(template) - Ptype T およびpromoteした駒による利きの生成
       * @param state - 盤面
       * @param target - 利きをつけられるマス
       * @param action - 手がある時のcallback関数
       * @param nearMask - targetの10近傍のマスク
       */
      template<class State,class Action>
      static void generate(const State& state,Position target,Action& action,NearMask nearMask);
    };
    
    template<Player P,Ptype T,bool isAttackToKing=false>
    struct AddEffectLong
    {
      BOOST_STATIC_ASSERT((PtypeTraits<T>::isBasic));
      /**
       * 長い利きを持つもの
       */
      template<class State,class Action>
      static void generate(const State& state,Position target,Action& action,NearMask nearMask);
    };
    

    /**
     * 利きがないstateで使えるAddEffect.
     * isAttackToKingがtrueの場合はKINGによる王手は自殺手なので生成しない
     * 自分の手が自殺手かどうかのチェックをするか？
     */
    template<Player P,bool isAttackToKing=false>
    class AddEffect
    {
      // BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
      // BOOST_STATIC_ASSERT(sizeof(typename State::simple_board_t));
    public:
      /**
       * promoteとは関係ないやつ
       */
      template<class State,class Action>
      static void generateKing(const State& state,Position target,Action& action,NearMask nearMask);
      template<class State,class Action>
      static void generateGold(const State& state,Position target,Action& action,NearMask nearMask);
      /**
       * 対象とするマスに利きを付ける手を生成する
       * @param P(template) - 手番のプレイヤー
       * @param state - 対象とする局面
       * @param target - 利きをつけたいマス
       * @param action - 手が存在した時に呼び出すコールバック関数
       */
      template<class State,class Action>
      static void generate(const State& state,Position target,Action& action);
    };

    template<bool isAttackToKing=false>
    struct GenerateAddEffect
    {
      /**
       * 対象とするマスに利きを付ける手を生成する
       * Note: Action がPlayerで型付けされていると，無駄がある
       */
      template<class State,class Action>
      static inline void generate(Player player, const State& state, Position target, Action& action)
      {
	typedef typename State::pawn_mask_state_t pawn_mask_state_t;
	// 無駄なinstance 生成を避けるためのキャスト
	const pawn_mask_state_t& pstate 
	  = static_cast<const pawn_mask_state_t&>(state);
	if(player==BLACK)
	  AddEffect<BLACK,isAttackToKing>::generate(pstate,target,action);
	else
	  AddEffect<WHITE,isAttackToKing>::generate(pstate,target,action);
      }
    };
  } // namespace move_generator
} // namespace osl
#endif /* _MOVE_GENERATOR_ADD_EFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
