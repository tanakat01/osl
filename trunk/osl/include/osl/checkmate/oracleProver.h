/* oracleProver.h
 */
#ifndef _ORACLEPROVER_H
#define _ORACLEPROVER_H

#include "osl/checkmate/proofOracle.h"
#include "osl/player.h"
namespace osl
{
  namespace checkmate
  {
    /**
     * Simulationによる詰の確認.
     * 攻撃側は類似局面で詰める手のみを試す．
     */
    template <class State, class Table>
    class OracleProver
    {
    public:
      typedef State state_t;
    private:
      Table& table;
      State *state;
      Player attacker;
    public:
      explicit OracleProver(Table& t) : table(t), attacker(t.getAttacker())
      {
      }
      /** 
       * oracle に基づき詰められるかどうかを判定する
       * @param P 攻撃側
       * @param bestMove 詰む場合に詰ます手で上書きする
       */
      template <Player P>
      bool proofWin(State& state, ProofOracleAttack oracle, Move& bestMove, 
		    int distance=0);
      bool proofWinSlow(State& state, ProofOracleAttack oracle, Move& bestMove, 
		    int distance=0)
      {
	if (attacker == BLACK)
	  return proofWin<BLACK>(state, oracle, bestMove, distance);
	else
	  return proofWin<WHITE>(state, oracle, bestMove, distance);
      }
      /** 
       * oracle に基づき詰んでいるかどうかを判定する
       * TODO: lastMove
       * @param P 攻撃側
       * @param state に alt(P) に対して王手がかかっていること
       */
      template <Player P>
      bool proofLose(State& state, ProofOracleDefense oracle,
		     Move lastMove=MOVE_INVALID, int distance=0);
      bool proofLoseSlow(State& state, ProofOracleDefense oracle,
		     Move lastMove=MOVE_INVALID, int distance=0)
      {
	if (attacker == BLACK)
	  return proofLose<BLACK>(state, oracle, lastMove, distance);
	else
	  return proofLose<WHITE>(state, oracle, lastMove, distance);
      }
      // private:
      template <Player P>
      void attack(CheckHashRecord *record, ProofOracleAttack oracle);
      template <Player P>
      void defense(CheckHashRecord *record, ProofOracleDefense oracle);
    };

  } // namespace checkmate
} // namespace osl

#endif /* _ORACLEPROVER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
