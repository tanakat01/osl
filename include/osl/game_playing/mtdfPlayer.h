/* mtdfPlayer.h
 */
#ifndef _MTDFPLAYER_H
#define _MTDFPLAYER_H

#include "osl/game_playing/computerPlayer.h"
namespace osl
{
  namespace game_playing
  {

    class MtdfPlayer : public ComputerPlayer
    {
      int limit;
      int node_limit;
      int table_size;
    public:
      MtdfPlayer();
      ~MtdfPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&);
    };

  } // namespace game_playing
} // namespace osl

#endif /* _MTDFPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
