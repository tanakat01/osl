#ifndef _NTESUKI_NTESUKIRESULT_H
#define _NTESUKI_NTESUKIRESULT_H
#include <cassert>
#include <iosfwd>

namespace osl{
  namespace ntesuki{
    /**
     * n 手すきを探索した結果を保存しておくための型.
     * - NTESUKI_YES は n手すきがあることがわかっている場合．
     * - NTESUKI_NO n手すきがないことがわかっている場合．
     * - それ以外は NTESUKI_UNKNOWN(d) で，ここから深さ d の
     *   探索を行った結果，n手すきの有無を判別できなかった場合
     */
    enum NtesukiResult
    {
      NTESUKI_YES = 0,
      NTESUKI_NO = 1,
      NTESUKI_UNKNOWN_MIN = 2,
      NTESUKI_UNKNOWN_MAX = 1000,
      NTESUKI_MAX = 1000
    };

    /**
     * 深さ depth を受けとり，NTESUKI_UNKNOWN(depth) を返す
     * @param depth - 深さ
     * @return - NTESUKI_UNKNOWN(depth)
     */
    static inline NtesukiResult newNtesukiUnkown (int depth)
    {
      assert(depth >= 0);
      assert(depth <= (NTESUKI_UNKNOWN_MAX - NTESUKI_UNKNOWN_MIN));

      return static_cast<NtesukiResult>(depth + NTESUKI_UNKNOWN_MIN);
    }

    /**
     * 与えられた NtesukiResult が NTESUKI_UNKNOWN であるかを判別する
     * @param nr - 判別したい NtesukiResult
     * @return - 判別の結果
     */
    static inline bool isUnknown (NtesukiResult nr)
    {
      assert(nr <= NTESUKI_MAX);
      //return nr >= NTESUKI_UNKNOWN_MIN && nr <= NTESUKI_UNKNOWN_MAX;
      /*
       * 下のように書けば，比較が一回で済む
       */
      return static_cast<unsigned int>(nr - NTESUKI_UNKNOWN_MIN)
	<= static_cast<unsigned int>(NTESUKI_UNKNOWN_MAX - NTESUKI_UNKNOWN_MIN);
    }

    /**
     * 与えられた NTESUKI_UNKNOWN(d) の d を返す.
     * NTESUKI_YES や NTESUKI_NO は与えてはならない．
     * @param nr - NTESUKI_UNKNOWN(d)
     * @return - d
     */
    static inline int getDepth (NtesukiResult nr)
    {
      assert(isUnknown(nr));
      return nr - NTESUKI_UNKNOWN_MIN;
    }

    /**
     * NtesukiResult を出力する
     * @param os - 出力したい stream
     * @param nr - 出力したい NtesukiResult
     * @return - os を返す
     */
    std::ostream& operator<<(std::ostream& os, NtesukiResult nr);
  }
}
#endif /* _NTESUKI_NTESUKIRESULT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

