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
       * @param bestMove 詰む場合に詰ます手で上書きする
       */
      template <Player Attacker>
      bool proofWin(State& state, ProofOracleAttack<Attacker> oracle, 
		    Move& bestMove, int distance=0);
      /** 
       * oracle に基づき詰んでいるかどうかを判定する
       * @param state に alt(Attacker) に対して王手がかかっていること
       */
      template <Player Attacker>
      bool proofLose(State& state, ProofOracleDefense<Attacker> oracle,
		     Move lastMove=MOVE_INVALID, int distance=0);
      // private:
      template <Player P>
      void attack(CheckHashRecord *record, ProofOracleAttack<P> oracle);
      template <Player P>
      void defense(CheckHashRecord *record, ProofOracleDefense<P> oracle);
    private:
      // template instantiation 用途
      bool proofWin(State& state, const CheckHashRecord *oracle, 
		    Move& bestMove, int distance);
      bool proofLose(State& state, const CheckHashRecord *oracle,
		     Move lastMove, int distance);
    };

  } // namespace checkmate
} // namespace osl

#endif /* _ORACLEPROVER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
