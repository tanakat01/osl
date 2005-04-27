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
      const Player my_turn;
    public:
      ComputerPlayer(Player turn) : my_turn(turn)
      {
      }
      /** 彼が指すべき手番 */
      Player myTurn() const { return my_turn; }
      virtual ~ComputerPlayer();
      virtual void pushMove(Move m)=0;
      virtual void popMove()=0;
      virtual void stopSearchNow()=0;
      virtual bool isReasonableMove(const GameState&,
				    Move move, int pawn_sacrifice);
      /**
       * @param seconds 残り持ち時間
       */
      virtual const Move selectBestMove(const GameState&, int seconds)=0;
      virtual const Move opponentBestMove(const GameState&)=0;
    };

    /**
     * 常に投了する
     */
    class ResignPlayer : public ComputerPlayer
    {
    public:
      ResignPlayer(Player turn) : ComputerPlayer(turn)
      {
      }
      ~ResignPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&, int);
      const Move opponentBestMove(const GameState&);
      void stopSearchNow();
    };

    /**
     * 合法手をランダムに指す
     */
    class RandomPlayer : public ComputerPlayer
    {
    public:
      RandomPlayer(Player turn) : ComputerPlayer(turn)
      {
      }
      ~RandomPlayer();
      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&, int);
      const Move opponentBestMove(const GameState&);
      void stopSearchNow();
    };

  } // namespace game_playing
} // namespace osl

#endif /* GAME_PLAYING_COMPUTERPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
