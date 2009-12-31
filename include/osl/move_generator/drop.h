#ifndef _GENERATE_DROP_MOVES_H
#define _GENERATE_DROP_MOVES_H

#include "osl/state/numEffectState.h"
#include "osl/move_action/concept.h"
#include "osl/container/bitXmask.h"
#include <boost/static_assert.hpp>

namespace osl
{
  namespace move_generator
  {
    /**
     * 打つ手を生成
     */
    template<class Action>
    class Drop
    {
      BOOST_CLASS_REQUIRE(Action,osl::move_action,Concept);    
    public:
      template<Player P>
      static void generate(const NumEffectState& state,Action& action);
    };
  } // namespace move_generator
} // namespace osl

#endif /* _GENERATE_DROP_MOVES_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
