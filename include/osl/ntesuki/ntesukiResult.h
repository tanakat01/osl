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
      NTESUKI_YES = 999,
      NTESUKI_NO = 1000,
      NTESUKI_UNKNOWN_MIN = 0,
      NTESUKI_UNKNOWN_MAX = 998,
      NTESUKI_MAX = 1000
    };

    /**
     * 深さ depth を受けとり，NTESUKI_UNKNOWN(depth) を返す
     * @param depth - 深さ
     * @return - NTESUKI_UNKNOWN(depth)
     */
    inline NtesukiResult newNtesukiUnknown (int depth)
    {
      assert(depth >= 0);
      assert(depth <= (NTESUKI_UNKNOWN_MAX - NTESUKI_UNKNOWN_MIN));

      return static_cast<NtesukiResult>(depth + NTESUKI_UNKNOWN_MIN);
    }

    /**
     * NTESUKI_YES を返す
     * @return - NTESUKI_UNKNOWN(depth)
     */
    inline NtesukiResult newNtesukiSucceed ()
    {
      return NTESUKI_YES;
    }

    /**
     * NTESUKI_NO を返す
     * @return - NTESUKI_UNKNOWN(depth)
     */
    inline NtesukiResult newNtesukiFail ()
    {
      return NTESUKI_NO;
    }

    /**
     * 与えられた NtesukiResult が成功であるかを判別する
     * @param nr - 判別したい NtesukiResult
     * @return - 判別の結果
     */
    inline bool isSucceed (NtesukiResult nr)
    {
      assert(nr <= NTESUKI_MAX);

      return NTESUKI_YES == nr;
    }

    /**
     * 与えられた NtesukiResult が失敗であるかを判別する
     * @param nr - 判別したい NtesukiResult
     * @return - 判別の結果
     */
    inline bool isFail (NtesukiResult nr)
    {
      assert(nr <= NTESUKI_MAX);

      return NTESUKI_NO == nr;
    }

    /**
     * 与えられた NtesukiResult が NTESUKI_UNKNOWN であるかを判別する
     * @param nr - 判別したい NtesukiResult
     * @return - 判別の結果
     */
    inline bool isUnknown (NtesukiResult nr)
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
    inline int getDepth (NtesukiResult nr)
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

