/* pin.h
 */
#ifndef _PIN_H
#define _PIN_H

#include "osl/numEffectState.h"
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
      template <Direction DIR>
      static void findDirection(const SimpleState& state, Position target,
				Player defense, PieceMask& pins)
      {
	const Offset diff = directionTable.getOffset(defense, DIR);
	const Piece pin = state.nextPiece(target, diff);
	if (! isPiece(pin))
	  return;
	if (getOwner(pin) != defense)
	  return;
	const Piece attack_piece = state.nextPiece(getPosition(pin), diff);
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
	findDirection<UL>(state, target, defense, result);
	findDirection<U>(state, target, defense, result);
	findDirection<UR>(state, target, defense, result);
	findDirection<L>(state, target, defense, result);
	findDirection<R>(state, target, defense, result);
	findDirection<DL>(state, target, defense, result);
	findDirection<D>(state, target, defense, result);
	findDirection<DR>(state, target, defense, result);
	return result;
      }
    private:
      static bool hasEffectWithOffset(const SimpleState& state, 
				      Piece attack_piece, Piece pin, Offset diff)
      {
	const Piece attack_piece2 = state.nextPiece(getPosition(pin), diff);
	return attack_piece == attack_piece2;
      }
      static bool hasEffectWithOffset(const NumEffectState& state, 
				      Piece attack_piece, Piece pin, Offset)
      {
	return state.hasEffectByPiece(attack_piece, getPosition(pin));
      }
      static void findOffset(const NumEffectState& state, 
			     Piece attack_piece, Position target, 
			     Player defense, Offset diff, PieceMask& pins)
      {
	const Piece pin = state.nextPiece(target, diff);
	assert(isPiece(pin));
	if (getOwner(pin) != defense)
	  return;
	if (! hasEffectWithOffset(state, attack_piece, pin, diff))
	  return;
	pins.setNum(getNum(pin));
      }
      template <Ptype PTYPE>
      static void findPtype(const NumEffectState& state, Position target, 
			    Player attack, Player defense, PieceMask& result)
      {
	assert((PTYPE == ROOK) || (PTYPE == BISHOP));
	const PtypeO attack_ptypeo = newPtypeO(attack, PTYPE);
	for (int i=PtypeTraits<PTYPE>::indexMin; 
	     i < PtypeTraits<PTYPE>::indexLimit; ++i)
	{
	  const Piece attack_piece = state.getPieceOf(i);
	  if (isOnBoardByOwner(attack, attack_piece))
	  {
	    const Position attack_position = getPosition(attack_piece);
	    const Offset32 diff = positionDiff(attack_position, target);
	    const EffectContent effect 
	      = ptypeTable.getEffect(attack_ptypeo, diff);
	    if (! hasEffect(effect)) // 利きはあるか
	      continue;
	    const Offset offset = effectOffset(effect);
	    if (! offset)	// 隣にいる場合: pin はない
	      continue;
	    findOffset(state, attack_piece, target, defense, 
			    offset, result);
	  }
	}
      }
    public:
      /**
       * 飛車角は駒の位置から判断する計算方法.
       * @see make, makeNaive
       */
      static PieceMask makeByPiece(const NumEffectState& state, Position target, 
				   Player defense)
      {
	assert(isOnBoard(target));
	const Player attack = alt(defense);
	PieceMask result;
	// 香車
	findDirection<U>(state, target, defense, result);
	// 飛車 角
	findPtype<ROOK>(state, target, attack, defense, result);
	findPtype<BISHOP>(state, target, attack, defense, result);
	return result;
      }

      /**
       * pin されている駒を計算する
       * @param target 守るマス
       * @param defense pin されている駒の所有者
       * @see makeByPiece, makeNaive
       */
      static PieceMask make(const NumEffectState& state, Position target, 
			    Player defense)
      {
	return makeByPiece(state, target, defense);
      }
      /**
       * defense の王を守るために pin されている駒を計算する
       */
      static PieceMask make(const NumEffectState& state, Player defense)
      {
	return makeByPiece(state, defense);
      }
      static PieceMask makeNaive(const SimpleState& state, Player defense)
      {
	return makeNaive(state, state.getKingPosition(defense), defense);
      }
      static PieceMask makeByPiece(const NumEffectState& state, Player defense)
      {
	return makeByPiece(state, state.getKingPosition(defense), defense);
      }
      /**
       * defense の王について pin されている駒を計算する
       */
      static int count(const NumEffectState& state, Player defense)
      {
	const PieceMask pins = make(state, defense);
	return pins.countBit();
      }
      static int count(const NumEffectState& state, Position target, 
		       Player defense)
      {
	const PieceMask pins = make(state, target, defense);
	return pins.countBit();
      }
    };
    
    
  } // namespace utility
} // namespace osl

#endif /* _PIN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
