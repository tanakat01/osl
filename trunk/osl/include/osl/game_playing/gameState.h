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
      GameState();
      ~GameState();
  
      Sennichite pushMove(Move m);
      void popMove();

      const HashEffectState& state() const;
      int ply() const;

    };
  } // namespace game_playing
} // namespace osl


#endif /* _GAMESTATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
