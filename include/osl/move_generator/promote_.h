#ifndef _MOVE_GENERATOR_PROMOTE_H
#define _MOVE_GENERATOR_PROMOTE_H
#include "osl/state/numEffectState.h"
#include "osl/move_action/concept.h"
namespace osl
{
  namespace move_generator
  {
    /**
     * 成る手を生成.
     * 生成される手はunique
     * 自殺手のチェックはしないので，後で修正する?
     * @param  noCapture - trueの時は駒を取る手は生成しない(取る手は別に生成される可能性が高いので)
     */
    template<Player P,class Action,bool noCapture=true>
    class Promote
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
    public:
      template<Ptype T>
      static void generateMovesPtype(const NumEffectState& state, Action& action);
      static void generateMoves(const NumEffectState& state, Action& action);
    };


    /**
     * Player で特殊化した Action でinstantiate すると無駄なので注意．
     */
    template<bool NoCapture>
    struct GeneratePromote
    {
      template<class Action>
      static void generate(Player p, const NumEffectState& state, Action& action)
      {
	if (p == BLACK)
	  Promote<BLACK,Action,NoCapture>::generateMoves(state, action);
	else
	  Promote<WHITE,Action,NoCapture>::generateMoves(state, action);
      }
    };
  }
}
#endif /* _MOVE_GENERATOR_PROMOTE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
