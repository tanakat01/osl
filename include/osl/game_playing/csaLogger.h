/* csaLogger.h
 */
#ifndef _CSALOGGER_H
#define _CSALOGGER_H

#include <iosfwd>
namespace osl
{
  class Move;
  class SimpleState;
  namespace game_playing
  {
    /**
     * ´ýÉ÷¤Îµ­Ï¿
     */
    class CsaLogger
    {
      std::ostream& output;
    public:
      explicit CsaLogger(std::ostream& os);
      ~CsaLogger();

      void init(const char *black, const char *white,
		const SimpleState& state);
      void pushMove(const Move& move, int seconds);
      void popMove();
      void writeComment(const char *comment);
      void resign();
      void inputError();
      void breakGame();
      void endByRepetition();
    private:
      void writeLine(const char *line);
    };

  } // namespace game_playing
} // namespace osl

#endif /* _CSALOGGER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
