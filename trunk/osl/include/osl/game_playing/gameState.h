/* gameState.h
 */
#ifndef _GAMESTATE_H
#define _GAMESTATE_H

#include "osl/hashEffectState.h"

// TODO: Sennichiteだけ分離
#include "osl/repetitionCounter.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  class SimpleState;
  class MoveStack;
  namespace game_playing
  {
    /**
     * State と千日手状態などを一元管理
     */
    class GameState
    {
    private:
      struct State;
      boost::scoped_ptr<State> stack;
    public:
      explicit GameState(const SimpleState& initial_state);
      ~GameState();

      Sennichite pushMove(Move m);
      void popMove();

      const HashEffectState& state() const;
      const MoveStack& moveHistory() const;
      int moves() const;
      int ply() const { return moves() / 2 + 1; }
    };
  } // namespace game_playing
} // namespace osl

#endif /* _GAMESTATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
