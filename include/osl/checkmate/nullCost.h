/* nullCost.h
 */
#ifndef _NULLCOST_H
#define _NULLCOST_H

namespace osl
{
  namespace checkmate
  {
    /** plain df-pn のためのCostの予想 */
    struct NullCost
    {
      /** 攻撃側の move に対する cost を計算する */
      template <class State>
      static void attackCost(Player attacker, const State&, Move move, 
			     int& proof, int& disproof)
      {
	proof = 0;
	disproof = 0;
      }
      /** 防御側の move に対する cost を計算する */
      template <class State>
      static void defenseCost(Player attacker, const State&, Move move, 
			      int& proof, int& disproof)
      {
	proof = 0;
	disproof = 0;
      }
    };
  } // namespace checkmate
} // namespace osl


#endif /* _NULLCOST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
