#ifndef _ID_NTESUKI_RESULT_H
#define _ID_NTESUKI_RESULT_H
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
     * - 上の情報を下位 16bit に格納
     * - 上位 16bit はメモに利用可能(探索時の手の並び替えに使用可能)
     */
    enum IdNtesukiResult
    {
      NTESUKI_MASK = 0xffff,
      NTESUKI_YES = NTESUKI_MASK - 1,
      NTESUKI_NO = NTESUKI_MASK - 2,
      NTESUKI_UNKNOWN_MIN = 0,
      NTESUKI_UNKNOWN_MAX = NTESUKI_MASK - 3,
      NTESUKI_MAX = NTESUKI_MASK
    };

    /**
     * 深さ depth を受けとり，NTESUKI_UNKNOWN(depth) を返す
     * @param depth - 深さ
     * @return - NTESUKI_UNKNOWN(depth)
     */
    inline IdNtesukiResult newIdNtesukiUnknown (int depth)
    {
      assert(depth >= 0);
      assert(depth <= (NTESUKI_UNKNOWN_MAX - NTESUKI_UNKNOWN_MIN));

      return static_cast<IdNtesukiResult>(depth + NTESUKI_UNKNOWN_MIN);
    }

    /**
     * NTESUKI_YES を返す
     * @return - NTESUKI_UNKNOWN(depth)
     */
    inline IdNtesukiResult newIdNtesukiSuccess ()
    {
      return NTESUKI_YES;
    }

    /**
     * NTESUKI_NO を返す
     * @return - NTESUKI_UNKNOWN(depth)
     */
    inline IdNtesukiResult newIdNtesukiFail ()
    {
      return NTESUKI_NO;
    }

    /**
     * 与えられた IdNtesukiResult が成功であるかを判別する
     * @param nr - 判別したい IdNtesukiResult
     * @return - 判別の結果
     */
    inline bool isSucceed (IdNtesukiResult nr)
    {
      assert(nr <= NTESUKI_MAX);

      return NTESUKI_YES == nr;
    }

    /**
     * 与えられた IdNtesukiResult が失敗であるかを判別する
     * @param nr - 判別したい IdNtesukiResult
     * @return - 判別の結果
     */
    inline bool isFail (IdNtesukiResult nr)
    {
      assert(nr <= NTESUKI_MAX);

      return NTESUKI_NO == nr;
    }

    /**
     * 与えられた IdNtesukiResult が NTESUKI_UNKNOWN であるかを判別する
     * @param nr - 判別したい IdNtesukiResult
     * @return - 判別の結果
     */
    inline bool isUnknown (IdNtesukiResult nr)
    {
      return (nr & NTESUKI_MASK) < NTESUKI_UNKNOWN_MAX;
    }

    /**
     * 与えられた NTESUKI_UNKNOWN(d) の d を返す.
     * NTESUKI_YES や NTESUKI_NO は与えてはならない．
     * @param nr - NTESUKI_UNKNOWN(d)
     * @return - d
     */
    inline int getDepth (IdNtesukiResult nr)
    {
      return nr & NTESUKI_MASK;
    }

    /**
     * 余白に情報を詰めこむ
     */
    inline void setMemo (IdNtesukiResult& nr, const int val)
    {
      nr = static_cast<IdNtesukiResult>(val << 16 & nr);
    }

    /**
     * 余白に情報を詰めこむ
     */
    inline int getMemo (IdNtesukiResult& nr)
    {
      return nr >> 16;
    }
    /**
     * IdNtesukiResult を出力する
     * @param os - 出力したい stream
     * @param nr - 出力したい IdNtesukiResult
     * @return - os を返す
     */
    std::ostream& operator<<(std::ostream& os, IdNtesukiResult nr);
  }
}
#endif /* _ID_NTESUKI_RESULT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

