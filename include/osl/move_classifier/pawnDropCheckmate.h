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
			    Direction dir) 
      {
	const Player Opponent = PlayerTraits<P>::opponent;
	const Position target 
	  = kingPosition + directionTable.getOffset(Opponent, dir);
	const Piece p = state.getPieceAt(target);
	if (isOnBoardBy<Opponent>(p))
	  return false;		// 自分の駒がいたら移動不能
	return isOnBoard(target) // 次の条件は盤からはみでない時のみ正しい
	  && (! state.template hasEffectBy<P>(target));
      }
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
	  return false;
	// どこにも逃げられない
	if (canEscape(state, kingPosition, UL))
	  return false;
	// U は歩
	if (canEscape(state, kingPosition, UR))
	  return false;
	if (canEscape(state, kingPosition, L))
	  return false;
	if (canEscape(state, kingPosition, R))
	  return false;
	if (canEscape(state, kingPosition, DL))
	  return false;
	if (canEscape(state, kingPosition, D))
	  return false;
	if (canEscape(state, kingPosition, DR))
	  return false;
	return true;
      }
    };
  }
} // namespace osl


#endif /* _MOVE_CLASSIFIER_PAWNDROPCHECKMATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
