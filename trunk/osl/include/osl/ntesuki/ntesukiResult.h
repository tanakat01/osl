#ifndef _NTESUKI_NTESUKIRESULT_H
#define _NTESUKI_NTESUKIRESULT_H
#include <cassert>
#include <iosfwd>

namespace osl{
  namespace ntesuki{
    /**
     * 
     */
    enum NtesukiResult
    {
      NTESUKI_YES = 0,
      NTESUKI_NO = 1,
      NTESUKI_UNKNOWN_MIN = 2,
      NTESUKI_UNKNOWN_MAX = 1000,
      NTESUKI_MAX = 1000
    };

    static NtesukiResult newNtesukiUnkown (int depth)
    {
      assert(depth >= 0);
      assert(depth <= (NTESUKI_UNKNOWN_MAX - NTESUKI_UNKNOWN_MIN));

      return static_cast<NtesukiResult>(depth + NTESUKI_UNKNOWN_MIN);
    }

    static bool isUnknown (NtesukiResult nr)
    {
      assert(nr <= NTESUKI_MAX);
      //return nr >= NTESUKI_UNKNOWN_MIN && nr <= NTESUKI_UNKNOWN_MAX;
      /*
       * 下のように書けば，比較が一回で済む
       */
      return static_cast<unsigned int>(nr - NTESUKI_UNKNOWN_MIN)
	<= static_cast<unsigned int>(NTESUKI_UNKNOWN_MAX - NTESUKI_UNKNOWN_MIN);
    }

    static int getDepth (NtesukiResult nr)
    {
      assert(isUnknown(nr));
      return nr - NTESUKI_UNKNOWN_MIN;
    }

    std::ostream& operator<<(std::ostream& os, NtesukiResult nr);
  }
}
#endif /* _NTESUKI_NTESUKIRESULT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

