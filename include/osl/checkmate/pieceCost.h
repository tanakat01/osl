/* pieceCost.h
 */
#ifndef _PIECECOST_H
#define _PIECECOST_H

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
      static void attackCost(Player attacker, const State&, Move move, 
			     int& proof, int& disproof);
      /** 防御側の move に対する cost を計算する */
      template <class State>
      static void defenseCost(Player attacker, const State&, Move move, 
			      int& proof, int& disproof);
    };
  } // namespace checkmate
} // namespace osl

template<typename State> inline
void osl::checkmate::PieceCost::
attackCost(Player attacker, const State& state, Move move, int& proof, int& disProof)
{
  proof = 0;
  disProof = 0;
  static const signed char sacrificeCost[PTYPE_MAX+1] = 
    { 0, 0,			// empty, edge
      0, 1, 1, 1,		// ppawn - psilver
      2, 2,			// pbishop, prook
      0, 2, 			// king, gold
      0, 1, 1, 1,
      2, 1,
    };
  const Position from=getFrom(move);
  const Position to=getTo(move);
  const Ptype capturePtype = getCapturePtype(move);
  // 駒取り以外で，ただでとられる駒は後回し
  // おそらく歩頭桂や送り金など良くでる手筋をセットにするとなお良い
  if ((capturePtype == PTYPE_EMPTY)
      && state.hasEffectBy(alt(attacker),to))
  {
    if ((isOffBoard(from)
	 && (! state.hasEffectBy(attacker,to)))
	|| (!isOffBoard(from)
	    && (! state.hasEffectNotBy(attacker,state.getPieceOnBoard(from),to))))
    {
      const Ptype ptype = getPtype(move);
      proof = sacrificeCost[ptype];
    }
  }
}

template<typename State> inline
void osl::checkmate::PieceCost::
defenseCost(Player attacker, const State& state, Move move, int& proof, int& disProof)
{
  proof = 0;
  disProof = 0;
  const Position to=getTo(move);
  const Ptype capturePtype = getCapturePtype(move);

  static const signed char captureCost[PTYPE_MAX+1] = 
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
    disProof += captureCost[capturePtype];
  }
}


#endif /* _PIECECOST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
