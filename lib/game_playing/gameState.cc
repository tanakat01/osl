/* gameState.cc
 */
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/openingBookTracer.h"
#include "osl/repetitionCounter.h"
#include "osl/apply_move/doUndoMoveStack.h"
#include "osl/container/moveStack.h"
#include "osl/sennichite.h"

struct osl::game_playing::GameState::State
{
  typedef DoUndoMoveStack<HashEffectState> lock_stack_t;
  HashEffectState state;
  RepetitionCounter counter;
  lock_stack_t move_stack;
  std::stack<HashKey> hash_stack;
  MoveStack move_history;
  
  State(const SimpleState& initial_state) : state(initial_state)
  {
  }
};

osl::game_playing::
GameState::GameState(const SimpleState& initial_state) 
  : stack(new State(initial_state))
{
}

osl::game_playing::
GameState::~GameState()
{
}

const osl::Sennichite osl::game_playing::
GameState::pushMove(Move m)
{
  stack->move_history.push(m);
  stack->hash_stack.push(stack->state.getHash());
  const Sennichite result
    = stack->counter.isSennichite(stack->state, m);
  stack->counter.push(stack->state, m);
  stack->move_stack.push(stack->state, m);
  return result;
}

void osl::game_playing::
GameState::popMove()
{
  stack->move_history.pop();
  stack->hash_stack.pop();
  stack->counter.pop(stack->state.getTurn(), stack->state.getHash());
  stack->move_stack.pop();
}

const osl::HashEffectState& osl::game_playing::
GameState::state() const
{
  return stack->state; 
}

int osl::game_playing::
GameState::moves() const 
{ 
  return stack->move_history.size();
}

const osl::MoveStack& osl::game_playing::
GameState::moveHistory() const 
{ 
  return stack->move_history;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
