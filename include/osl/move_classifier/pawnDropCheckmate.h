/* pawnDropCheckmate.h
 */
#ifndef _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H
#define _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H

#include "osl/ptype.h"
#include "osl/player.h"
#include "osl/position.h"
#include "osl/direction.h"
#include "osl/piece.h"
namespace osl
{
  namespace move_classifier
  {
    /**
     * 打歩詰の判定.
     * @param P 指手(攻撃)側
     */
    template <Player P>
    struct PawnDropCheckmate
    {
      /**
       * kingPosition に居る alt(P)の玉が dir 方向に逃げられるか.
       */
      template <class State>
      static bool canEscape(const State& state, Position kingPosition, 
			    Direction dir, Position dropAt) 
      {
	const Player Opponent = PlayerTraits<P>::opponent;
	const Position target 
	  = kingPosition + directionTable.getOffset(Opponent, dir);
	const Piece p = state.getPieceAt(target);
	if (isOnBoardBy<Opponent>(p))
	  return false;		// 自分の駒がいたら移動不能
	if (! isOnBoard(target))
	  return false;
	Piece attacker;
	if (! state.template hasEffectBy<P>(target, attacker))
	  return true;		// 利きがない
	if (attacker == PIECE_EMPTY)
	  return false;		// 攻撃側に複数の利き
	assert(getOwner(attacker) == P);
	// drop によりふさがれた利きなら逃げられる
	//    -OU
	// XXX+FU+HI
	// の場合のXXXなど．
	const Offset shortOffset
	  = directionTable.getShortOffsetNotKnight(positionDiff(target,dropAt));
	if (! shortOffset)
	  return false;
	const Position attackFrom = getPosition(attacker);
	return shortOffset
	  == directionTable.getShortOffsetNotKnight(positionDiff(dropAt,attackFrom));
      }
      /** 王が前以外に移動可能か */
      template <class State>
      static bool escape7(const State& state, 
			  Position kingPosition, Position to);
      template <class State>
      static bool isMember(const State& state, 
			   Ptype ptype,Position from,Position to)
      {
	// 打歩
	if (! isOffBoard(from))
	  return false;
	if (ptype != PAWN)
	  return false;
	const Player Opponent = PlayerTraits<P>::opponent;
	const Position kingPosition 
	  = state.template getKingPosition<Opponent>();
	// DirectionPlayerTraits?
	// 玉頭
	if (kingPosition != (to + directionTable.template getOffset<P>(U)))
	  return false;
	// 玉で取れない
	if (! state.hasEffectBy(P, to))
	  return false;
	// 玉以外の駒で取れない
	if (state.hasMultipleEffectBy(Opponent, to))
	  return false;		// BUG!: 他の駒で取れても，玉が素抜きになればだめ
	// どこにも逃げられない
	if (canEscape(state, kingPosition, UL, to))
	  return false;
	return escape7(state, kingPosition, to);
      }
    };
  } // namespace move_classifier
} // namespace osl

template <osl::Player P>
template <class State>
bool osl::move_classifier::PawnDropCheckmate<P>::
escape7(const State& state, Position kingPosition, Position to)
{
  // U は歩
  if (canEscape(state, kingPosition, UR, to))
    return false;
  if (canEscape(state, kingPosition, L, to))
    return false;
  if (canEscape(state, kingPosition, R, to))
    return false;
  if (canEscape(state, kingPosition, DL, to))
    return false;
  if (canEscape(state, kingPosition, D, to))
    return false;
  if (canEscape(state, kingPosition, DR, to))
    return false;
  return true;
}
      

#endif /* _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
