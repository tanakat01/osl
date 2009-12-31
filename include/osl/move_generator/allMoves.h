#ifndef _GENERATE_ALL_MOVES_H
#define _GENERATE_ALL_MOVES_H
#include "osl/state/numEffectState.h"
#include "osl/misc/loki.h"
#include "osl/move_action/concept.h"
#include <boost/static_assert.hpp>

namespace osl
{
  namespace container
  {    
    class MoveVector;
  }
  namespace move_generator
  {
    /**
     * Move::shouldPromote() でないすべての手を生成
     * @param Action move_action
     */
    template<class Action>
    class AllMoves
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    public:
      /**
       * @param P - 手番のプレイヤ
       * state - 手を生成する局面．王手がかかっていないことを想定
       * action - 手正成用のcallback
       */
      template<Player P>
      static void generateOnBoard(const NumEffectState& state, Action& action);

      /**
       * @param P - 手番のプレイヤ
       * state - 手を生成する局面．王手がかかっていないことを想定
       * action - 手正成用のcallback
       */
      template<Player P>
      static void generate(const NumEffectState& state, Action& action);

      static void generate(Player p, const NumEffectState& state, Action& action)
      {
	if(p==BLACK)
	  generate<BLACK>(state,action);
	else
	  generate<WHITE>(state,action);
      }
    };

  } // namespace move_generator

  struct GenerateAllMoves
  {
    static void generate(Player p, const NumEffectState& state, container::MoveVector&);
  };
} // namespace osl

#endif /* _GENERATE_ALL_MOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
