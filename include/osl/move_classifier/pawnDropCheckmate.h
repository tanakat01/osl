/* pawnDropCheckmate.h
 */
#ifndef _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H
#define _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H

#include "osl/ptype.h"
#include "osl/player.h"
#include "osl/position.h"
#include "osl/direction.h"
#include "osl/piece.h"
#include "osl/effectUtil.h"
#include "osl/numEffectState.h"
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
	if (isOnBoardByOwner<Opponent>(p))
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
      static bool isMember(const NumEffectState& state, 
			   Ptype ptype,Position from,Position to)
      {
	// 打歩
	if (! isOffBoard(from))
	  return false;
	if (ptype != PAWN)
	  return false;
	const Player Opponent = PlayerTraits<P>::opponent;
	const Piece king = state.template getKingPiece<Opponent>();
	const Position king_position = getPosition(king);
	// DirectionPlayerTraits?
	// 玉頭
	if (king_position != (to + directionTable.template getOffset<P>(U)))
	  return false;
	// 玉で取れない
	if (! state.hasEffectBy(P, to))
	  return false;
	// 玉以外の駒で取れない
	if (EffectUtil::template safeCaptureNotByKing<Opponent,NumEffectState>
	    (state, to, king)
	    != PIECE_EMPTY)
	  return false;
	// どこにも逃げられない
	if (canEscape(state, king_position, UL, to))
	  return false;
	return escape7(state, king_position, to);
      }
    };
  } // namespace move_classifier
} // namespace osl

template <osl::Player P>
template <class State>
bool osl::move_classifier::PawnDropCheckmate<P>::
escape7(const State& state, Position king_position, Position to)
{
  // U は歩
  if (canEscape(state, king_position, UR, to))
    return false;
  if (canEscape(state, king_position, L, to))
    return false;
  if (canEscape(state, king_position, R, to))
    return false;
  if (canEscape(state, king_position, DL, to))
    return false;
  if (canEscape(state, king_position, D, to))
    return false;
  if (canEscape(state, king_position, DR, to))
    return false;
  return true;
}
      

#endif /* _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
