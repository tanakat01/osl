/* checkMoveGenerator.h
 */
#ifndef _CHECKMOVEGENERATOR_H
#define _CHECKMOVEGENERATOR_H

#include "osl/player.h"
#include "osl/move.h"
#include <cstddef>

/**
 * 定義すると必要になるまで中合いを考慮しない
 * (CheckmateSearcher と CheckMoveGenerator の両方の協調が必要)
 */
#define DELAY_INTERPOSE

namespace osl
{
  namespace checkmate
  {
    class CheckMoveList;
    /** 
     * CheckmateSearcher と OracleProver で共通に使う move generator
     * @param P 攻撃側
     */
    template <Player P>
    struct CheckMoveGenerator
    {
      /** 
       * 防御側の move を生成し out に書き出す 
       * @return 生成した手の数
       * @param interposeOut 後回しで読むべき中合い
       */
      template <class State>
      static size_t generateEscape(const State& state, 
				   CheckMoveList& out, 
				   CheckMoveList& interposeOut,
				   Move=MOVE_INVALID);
    
    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECKMOVEGENERATOR_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
