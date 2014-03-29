/* csaStopwatch.h
 */
#ifndef GAME_PLAYING_CSASTOPWATCH_H
#define GAME_PLAYING_CSASTOPWATCH_H
#include "osl/misc/milliSeconds.h"

namespace osl
{
  namespace game_playing
  {
    class CsaStopwatch
    {
      MilliSeconds start;
    public:
      CsaStopwatch() : start(MilliSeconds::now())
      {
      }
      int read() {
	double elapsed = start.elapsedSeconds();
	int ret = (int)floor(elapsed);
	return std::max(1, ret);
      }
    };
  } // namespace game_playing
} // namespace osl


#endif /* GAME_PLAYING_CSASTOPWATCH_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
