/* csaClient.h
 */
#ifndef GAME_PLAYING_CSACLIENT_H
#define GAME_PLAYING_CSACLIENT_H
#include "osl/game_playing/cuiClient.h"
#include <boost/thread.hpp>

namespace osl
{
  namespace game_playing
  {
    class CsaClient : public CuiClient
    {
    public:
      CsaClient(ComputerPlayer *black, ComputerPlayer *white,
		CsaLogger *l,
		std::istream&, std::ostream&,
		bool use_opponent_time=false);
      ~CsaClient();
      const Move computeMove(int& consumed);
    private:
      void readAndProcessCommand();
      void processComputerMove(Move, int seconds);
      void preComputeNextMove();
      void finishSearchThread();
      Move opponentBestMove;
      Move nextMove;
      volatile bool thread_finished;
      bool useOpponentTime;
      struct NextMoveThread;
      boost::scoped_ptr<boost::thread> nextMoveThread;
      boost::scoped_ptr<ComputerPlayer> precompute_player;
    };
  } // namespace game_playing
} // namespace osl


#endif /* _CSACLIENT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
