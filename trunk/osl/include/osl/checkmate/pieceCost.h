/* pieceCost.h
 */
#ifndef _PIECECOST_H
#define _PIECECOST_H

#include "osl/checkmate/checkMove.h"
#include "osl/carray.h"
namespace osl
{
  namespace checkmate
  {

    /**
     * 駒の損得に基づいたcostの推定
     */
    struct PieceCost
    {
      static const CArray<signed char, PTYPE_SIZE> attack_sacrifice_cost;
      static const CArray<signed char, PTYPE_SIZE> defense_capture_cost;
      
      /** 攻撃側の move に対する cost を計算する */
      template <class State>
      static void setAttackCost(Player attacker, const State&, 
				CheckMove& move);
      /** 防御側の move に対する cost を計算する */
      template <class State>
      static void setDefenseCost(Player attacker, const State&, 
				 CheckMove& move);
    };
  } // namespace checkmate
} // namespace osl

template<typename State> inline
void osl::checkmate::PieceCost::
setAttackCost(Player attacker, const State& state, CheckMove& move)
{
  const Position from=getFrom(move.move);
  const Position to=getTo(move.move);
  const Ptype capturePtype = getCapturePtype(move.move);
  const Player defender = alt(attacker);
  // 駒取り以外で，ただでとられる駒は後回し
  // おそらく歩頭桂や送り金など良くでる手筋をセットにするとなお良い
  if ((capturePtype == PTYPE_EMPTY)
      && 
      ((isOffBoard(from) 
	&& (state.countEffect2(attacker,to) < state.countKingEffect(defender,to)))
       || (! isOffBoard(from) 
	  && state.countEffect2(attacker,to) < 1+state.countKingEffect(defender,to)))
    )
  {
    {
      const Ptype ptype = getPtype(move.move);
      move.cost_proof = attack_sacrifice_cost[ptype] /* *8 */;
    }
  }
}

template<typename State> inline
void osl::checkmate::PieceCost::
setDefenseCost(Player attacker, const State& state, CheckMove& move)
{
  const Position to=getTo(move.move);
  const Ptype capturePtype = getCapturePtype(move.move);

  // ただでとれる駒は先にとる
  if (! state.hasEffectBy(attacker,to))
  {
    move.cost_disproof = defense_capture_cost[capturePtype];
  }
}


#endif /* _PIECECOST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
