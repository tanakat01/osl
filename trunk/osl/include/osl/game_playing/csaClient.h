/* csaClient.h
 */
#ifndef GAME_PLAYING_CSACLIENT_H
#define GAME_PLAYING_CSACLIENT_H
#include "osl/game_playing/cuiClient.h"

namespace osl
{
  namespace game_playing
  {
    class CsaClient : public CuiClient
    {
      bool show_move_with_comment;
    public:
      CsaClient(ComputerPlayer *black, ComputerPlayer *white,
		CsaLogger *l,
		std::istream&, std::ostream&);
      ~CsaClient();
      void setShowMoveWithComment(bool value=true);
    private:
      void readAndProcessCommand();
      void processComputerMove(const MoveWithComment&, int seconds);
    };
  } // namespace game_playing
} // namespace osl


#endif /* _CSACLIENT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
