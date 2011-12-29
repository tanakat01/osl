/* usiState.cc
 */
#include "osl/game_playing/usiState.h"
#include <boost/foreach.hpp>
osl::game_playing::
UsiState::UsiState() : initial_state(HIRATE), aborted(false) 
{
}

osl::game_playing::
UsiState::~UsiState()
{
}

bool osl::game_playing::
UsiState::isSuccessorOf(const UsiState& parent)
{
  return ! aborted && ! parent.aborted
    && initial_state == parent.initial_state
    && moves.size() == parent.moves.size()+1
    && std::equal(parent.moves.begin(), parent.moves.end(), moves.begin());
}

const osl::NumEffectState osl::game_playing::
UsiState::currentState() const
{
  NumEffectState state(initial_state);
  BOOST_FOREACH(Move m, moves)
    state.makeMove(m);
  return state;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
