/* oracleProver.h
 */
#ifndef _ORACLEPROVER_H
#define _ORACLEPROVER_H

#include "osl/checkmate/proofOracle.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/player.h"
namespace osl
{
  namespace checkmate
  {
    /**
     * @param P 攻撃側
     */
    template <Player P, class State>
    class OracleProver
    {
      CheckHashTable& table;
      State *state;
    public:
      OracleProver(CheckHashTable& t) : table(t)
      {
      }
      /** 
       * oracle に基づき詰められるかどうかを判定する
       * @param bestMove 詰む場合に詰ます手で上書きする
       */
      bool proofWin(State& state, ProofOracleAttack oracle, Move& bestMove);
      /** 
       * oracle に基づき詰んでいるかどうかを判定する
       * @param state に alt(P) に対して王手がかかっていること
       */
      bool proofLose(State& state, ProofOracleDefense oracle);

      void attack(CheckHashRecord *& record, ProofOracleAttack oracle);
      void defense(CheckHashRecord *& record, ProofOracleDefense oracle);
    };

  } // namespace checkmate
} // namespace osl

#endif /* _ORACLEPROVER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
