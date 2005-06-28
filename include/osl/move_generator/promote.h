#ifndef _MOVE_GENERATOR_PROMOTE_H
#define _MOVE_GENERATOR_PROMOTE_H
#include "osl/player.h"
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
    template<Player P,class State,class Action,bool noCapture=true>
    class Promote
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);
      BOOST_STATIC_ASSERT(sizeof(typename State::simple_board_t));
    public:
      template<Ptype T>
      static void generateMovesPtype(const State& state, Action& action);
      static void generateMoves(const State& state, Action& action);
    };
  }
}
#endif /* _MOVE_GENERATOR_PROMOTE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
