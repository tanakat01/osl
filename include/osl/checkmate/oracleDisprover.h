/* oracleDisprover.h
 */
#ifndef _ORACLEDISPROVER_H
#define _ORACLEDISPROVER_H

#include "osl/checkmate/disproofOracle.h"
#include "osl/player.h"
namespace osl
{
  namespace checkmate
  {
    /**
     * Simulationによる不詰の確認.
     * 受方は類似局面で不詰となる手のみを試す．
     */
    template <class State, class Table>
    class OracleDisprover
    {
    public:
      typedef State state_t;
    private:
      Table& table;
      State *state;
      Player attacker;
    public:
      explicit OracleDisprover(Table& t) : table(t), attacker(t.getAttacker())
      {
      }
      /** 
       * oracle に基づき逃げられるかどうかを判定する.
       * 手番は攻方
       */
      template <Player Attacker>
      bool proofNoCheckmate(State& state, DisproofOracleAttack<Attacker> oracle,
			    int distance=0);
      /** 
       * oracle に基づき詰んでいるかどうかを判定する.
       * 手番は受方
       * @param bestMove 不詰の場合に逃れる手で上書きする
       * @param state に alt(Attacker) に対して王手がかかっていること
       */
      template <Player Attacker>
      bool proofEscape(State& state, DisproofOracleDefense<Attacker> oracle,
		       Move& bestMove, Move lastMove=MOVE_INVALID, int distance=0);
      // private:
      template <Player P>
      void attack(CheckHashRecord *record, DisproofOracleAttack<P> oracle);
      template <Player P>
      void defense(CheckHashRecord *record, DisproofOracleDefense<P> oracle);

      // テスト兼用template instantiation 用
      bool proofNoCheckmate(State& state, const CheckHashRecord *oracle, 
			    int distance=0);
      bool proofEscape(State& state, const CheckHashRecord *oracle,
		       Move&, Move lastMove=MOVE_INVALID, int distance=0);
    private:
      template <Player P>
      void confirmNoEscape(CheckHashRecord *record);
    };

  } // namespace checkmate
} // namespace osl

#endif /* _ORACLEDISPROVER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
