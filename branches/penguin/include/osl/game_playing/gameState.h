/* gameState.h
 */
#ifndef _GAMESTATE_H
#define _GAMESTATE_H

#include "osl/state/hashEffectState.h"
#include "osl/sennichite.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace state
  {
    class SimpleState;
  }
  namespace container
  {
    class MoveStack;
  }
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

      Sennichite::Result pushMove(Move m);
      void popMove();

      const HashEffectState& state() const;
      const container::MoveStack& moveHistory() const;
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
