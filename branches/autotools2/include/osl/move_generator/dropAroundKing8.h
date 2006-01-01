#ifndef _GENERATE_DROP_AROUND_KING8_H
#define _GENERATE_DROP_AROUND_KING8_H
#include "osl/move_generator/pieceOnBoard.h"
#include "osl/move_generator/pieceOnBoard.tcc"
#include "osl/move_generator/drop.h"
#include "osl/move_generator/drop.tcc"
#include "osl/move_action/toAroundKing8Filter.h"

namespace osl
{
  namespace move_generator
  {
    template <Player P>
    struct DropAroundKing8
    {

      template <class Action>
      static void generate(const SimpleState& state, Action& action)
      {
	typedef move_action::ToAroundKing8Filter<P, SimpleState, Action> action_t;
	//
	action_t action_filtered(state, action);
	Drop<SimpleState, action_t>::template generateMoves <P>(state, action_filtered);
      }
    };
  }
} // namespace osl

#endif /* _GENERATE_DROP_AROUND_KING8_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
