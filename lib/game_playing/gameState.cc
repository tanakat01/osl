/* gameState.cc
 */
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/openingBookTracer.h"
#include "osl/repetitionCounter.h"
#include "osl/doUndoMoveStack.h"

struct osl::game_playing::GameState::State
{
  typedef DoUndoMoveStack<HashEffectState> lock_stack_t;
  HashEffectState state;
  RepetitionCounter counter;
  lock_stack_t move_stack;
  std::stack<HashKey> hash_stack;
  int moves;
  
  State() : state(SimpleState(HIRATE)), moves(0)
  {
  }
};

osl::game_playing::
GameState::GameState() 
  : stack(new State())
{
}

osl::game_playing::
GameState::~GameState()
{
}

osl::Sennichite osl::game_playing::
GameState::pushMove(Move m)
{
  ++(stack->moves);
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
  --(stack->moves);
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
GameState::ply() const 
{ 
  return stack->moves / 2 + 1; 
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
