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
    struct Pin
    {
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
      static PieceMask make(const SimpleState& state, Position target, 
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
      static PieceMask make(const SimpleState& state, Player defense)
      {
	return make(state, state.getKingPosition(defense), defense);
      }
    };
    
    
  } // namespace utility
} // namespace osl

#endif /* _PIN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
