/* computerPlayer.h
 */
#ifndef GAME_PLAYING_COMPUTERPLAYER_H
#define GAME_PLAYING_COMPUTERPLAYER_H

#include "osl/move.h"
#include <boost/scoped_ptr.hpp>
namespace osl
{
  namespace game_playing
  {
    class GameState;
    class ComputerPlayer
    {
    public:
      virtual ~ComputerPlayer();
      virtual void pushMove(Move m)=0;
      virtual void popMove()=0;
      /**
       * @param seconds 残り持ち時間
       */
      virtual const Move selectBestMove(const GameState&, int seconds)=0;
    };

    /**
     * 常に投了する
     */
    class ResignPlayer : public ComputerPlayer
    {
    public:
      ~ResignPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&, int);
    };

    /**
     * 合法手をランダムに指す
     */
    class RandomPlayer : public ComputerPlayer
    {
    public:
      ~RandomPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&, int);
    };

  } // namespace game_playing
} // namespace osl

#endif /* GAME_PLAYING_COMPUTERPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
