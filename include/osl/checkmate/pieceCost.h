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
  static const CArray<signed char,PTYPE_MAX+1> sacrificeCost = 
    { 0, 0,			// empty, edge
      2, 4, 4, 4,		// ppawn - psilver
      8, 8,			// pbishop, prook
      0, 8, 			// king, gold
      1, 4, 4, 4,
      6, 6,
    };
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
      move.cost_proof = sacrificeCost[ptype] /* *8 */;
    }
  }
}

template<typename State> inline
void osl::checkmate::PieceCost::
setDefenseCost(Player attacker, const State& state, CheckMove& move)
{
  const Position to=getTo(move.move);
  const Ptype capturePtype = getCapturePtype(move.move);

  static const CArray<signed char, PTYPE_MAX+1> captureCost = 
    { 0, 0,			// empty, edge
      0, -2, -2, -2,		// ppawn - psilver
      -3, -3,			// pbishop, prook
      0, -2, 			// king, gold
      0, -1, -1, -2,
      -2, -2,
    };
  // ただでとれる駒は先にとる
  if (! state.hasEffectBy(attacker,to))
  {
    move.cost_disproof = captureCost[capturePtype];
  }
}


#endif /* _PIECECOST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
