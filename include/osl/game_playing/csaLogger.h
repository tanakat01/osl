/* csaLogger.h
 */
#ifndef GAME_PLAYING_CSALOGGER_H
#define GAME_PLAYING_CSALOGGER_H

#include <iosfwd>
namespace osl
{
  class Move;
  namespace state
  {
    class SimpleState;
  }
  namespace game_playing
  {
    class TimeKeeper;
    
    /**
     * ´ýÉè¤Îµ­Ï¿
     */
    class CsaLogger
    {
      std::ostream& output;
    public:
      explicit CsaLogger(std::ostream& os);
      ~CsaLogger();

      void init(const char *black, const char *white,
		const state::SimpleState& state);
      void pushMove(const Move& move, int seconds);
      void popMove();
      void showTimeLeft(const TimeKeeper&);
      void writeComment(const char *comment);
      void resign();
      void inputError(const char *);
      void breakGame();
      void endByRepetition();
    private:
      void writeLine(const char *line);
    };

  } // namespace game_playing
} // namespace osl

#endif /* GAME_PLAYING_CSALOGGER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
