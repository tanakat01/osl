/* pin.h
 */
#ifndef _PIN_H
#define _PIN_H

#include "osl/simpleState.h"
#include "osl/pieceMask.h"
namespace osl
{
  namespace utility
  {

    /**
     * 素抜きがあるため動けない駒を求める.
     * TODO: 差分計算で高速に更新する
     */
    class Pin
    {
    private:
      /**
       * @return 盤外ならPTYPE_EDGE
       */
      static Piece nextPiece(const SimpleState& state, Position cur, Offset diff)
      {
	cur += diff;
	while (state.getPieceAt(cur) == PIECE_EMPTY)
	  cur += diff;
	return state.getPieceAt(cur);
      }
      template <Direction DIR>
      static void testDirection(const SimpleState& state, Position target, 
				Player defense, PieceMask& pins)
      {
	const Offset diff = directionTable.getOffset(defense, DIR);
	const Piece pin = nextPiece(state, target, diff);
	if (! isPiece(pin))
	  return;
	if (getOwner(pin) != defense)
	  return;
	const Piece attack_piece = nextPiece(state, getPosition(pin), diff);
	if (! isPiece(attack_piece))
	  return;
	if (getOwner(attack_piece) == defense)
	  return;
	if (ptypeTable.getMoveMask(getPtype(attack_piece))
	    & DirectionTraits<DirectionTraits<DIR>::longDir>::mask)
	  pins.setNum(getNum(pin));
      }
    public:
      /**
       * 8方向計算する方法
       * @see make, makeByPiece
       */
      static PieceMask makeNaive(const SimpleState& state, Position target, 
				 Player defense)
      {
	assert(isOnBoard(target));
	PieceMask result;
	testDirection<UL>(state, target, defense, result);
	testDirection<U>(state, target, defense, result);
	testDirection<UR>(state, target, defense, result);
	testDirection<L>(state, target, defense, result);
	testDirection<R>(state, target, defense, result);
	testDirection<DL>(state, target, defense, result);
	testDirection<D>(state, target, defense, result);
	testDirection<DR>(state, target, defense, result);
	return result;
      }
    private:
      static void testOffset(const SimpleState& state, 
			     Piece attack_piece, Position target, 
			     Player defense, Offset diff, PieceMask& pins)
      {
	const Piece pin = nextPiece(state, target, diff);
	assert(isPiece(pin));
	if (getOwner(pin) != defense)
	  return;
	const Piece attack_piece2 = nextPiece(state, getPosition(pin), diff);
	if (attack_piece != attack_piece2)
	  return;
	pins.setNum(getNum(pin));
      }
      template <Ptype PTYPE>
      static void testPtype(const SimpleState& state, Position target, 
			    Player attack, Player defense, PieceMask& result)
      {
	assert((PTYPE == ROOK) || (PTYPE == BISHOP));
	const PtypeO attack_ptypeo = newPtypeO(attack, PTYPE);
	for (int i=PtypeTraits<PTYPE>::indexMin; 
	     i < PtypeTraits<PTYPE>::indexLimit; ++i)
	{
	  const Piece attack_piece = state.getPieceOf(i);
	  if (isOnBoard(attack_piece) && (getOwner(attack_piece) == attack))
	  {
	    const Position attack_position = getPosition(attack_piece);
	    const Offset32 diff = positionDiff(attack_position, target);
	    const Offset offset
	      = directionTable.getShortOffsetNotKnight(diff);
	    if (offset == 0)	// 一直線か
	      continue;
	    if (! hasEffect(ptypeTable.getEffect(attack_ptypeo, diff)))
	      continue;		// 利きはあるか
	    testOffset(state, attack_piece, target, defense, 
		       offset, result);
	  }
	}
      }
    public:
      /**
       * 飛車角は駒の位置から判断する計算方法.
       * @see make, makeNaive
       */
      static PieceMask makeByPiece(const SimpleState& state, Position target, 
				   Player defense)
      {
	assert(isOnBoard(target));
	const Player attack = alt(defense);
	PieceMask result;
	// 香車
	testDirection<U>(state, target, defense, result);
	// 飛車 角
	testPtype<ROOK>(state, target, attack, defense, result);
	testPtype<BISHOP>(state, target, attack, defense, result);
	return result;
      }

      /**
       * pin されている駒を計算する
       * @param target 守るマス
       * @param defense pin されている駒の所有者
       * @see makeByPiece, makeNaive
       */
      static PieceMask make(const SimpleState& state, Position target, 
			    Player defense)
      {
	return makeNaive(state, target, defense);
      }
      /**
       * defense の王を守るために pin されている駒を計算する
       */
      static PieceMask make(const SimpleState& state, Player defense)
      {
	return makeByPiece(state, defense);
      }
      static PieceMask makeNaive(const SimpleState& state, Player defense)
      {
	return makeNaive(state, state.getKingPosition(defense), defense);
      }
      static PieceMask makeByPiece(const SimpleState& state, Player defense)
      {
	return makeByPiece(state, state.getKingPosition(defense), defense);
      }
    };
    
    
  } // namespace utility
} // namespace osl

#endif /* _PIN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
