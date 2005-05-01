/* bookPlayer.h
 */
#ifndef GAME_PLAYING_BOOKPLAYER_H
#define GAME_PLAYING_BOOKPLAYER_H

#include "osl/game_playing/computerPlayer.h"

namespace osl
{
  namespace game_playing
  {
    class OpeningBookTracer;
    /**
     * 定跡がある間は定跡を使うComputerPlayer
     */
    class BookPlayer : public ComputerPlayer
    {
      boost::scoped_ptr<OpeningBookTracer> book;
      boost::scoped_ptr<ComputerPlayer> searcher;
    public:
      /** 所有権移転: new したものを渡すこと */
      BookPlayer(OpeningBookTracer*, ComputerPlayer*);
      ~BookPlayer();
      ComputerPlayer* clone() const;

      void pushMove(Move m);
      void popMove();
      const Move selectBestMove(const GameState&, int seconds);
      const Move opponentBestMove(const GameState&);
      void stopSearchNow();

      void allowSpeculativeSearch(bool value);
    };

  } // namespace game_playing
} // namespace osl


#endif /* GAME_PLAYING_BOOKPLAYER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
