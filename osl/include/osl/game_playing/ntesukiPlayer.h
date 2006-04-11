#ifndef GAME_PLAYING_NTESUKIPLAYER_H
#define GAME_PLAYING_NTESUKIPLAYER_H

#include "osl/game_playing/mtdfPlayer.h"

namespace osl
{
  namespace game_playing
  {
    /**
     * ntesuki calling mtdf player
     */
    class NtesukiPlayer : public ProgressMtdfPlayer
    {
    public:
      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
    };
    /**
     * ntesuki calling mtdf player
     */

    class NonNtesukiPlayer : public ProgressMtdfPlayer
    {
    public:
      const MoveWithComment searchWithSecondsForThisMove(const GameState&, int seconds);
    };

  } // namespace game_playing
} // namespace osl

#endif /* GAME_PLAYING_NTESUKIPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
