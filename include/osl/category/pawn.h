/* pawn.h
 */
#ifndef _PAWN_H
#define _PAWN_H

#include "osl/category/categoryTraits.h"
#include "osl/category/categoryEnv.h"
#include "osl/moveStack.h"
#include "osl/moveVector.h"
namespace osl
{
  namespace category
  {
    /**
     * 継ぎ歩 
     *
     * 継ぎ歩は相手が歩だけの様な気もするが連続する叩きもかねて
     */
    struct JoiningPawns : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // { return 263; } //0.161904
      static const char *getName() { return "JoiningPawns"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Move lastMove=env.history->lastMove();
	return move.isDrop()
	  && (move.ptype() == PAWN)
	  && (lastMove.capturePtype() == PAWN)
	  && (Direction_Table.nextPosition(move.player(), move.to() ,U)
	      == lastMove.to());
      }
      static void generate(const CategoryEnv& env, MoveVector& moves)
      {
	if (! env.history->hasLastMove())
	  return;
	const Move lastMove=env.history->lastMove();
	if (lastMove.capturePtype() != PAWN)
	  return;
	const Player P = env.state->getTurn();
	if (! env.state->hasPieceOnStand(P, PAWN))
	  return;
	const Position to
	  = Direction_Table.nextPosition(alt(P), lastMove.to(), U);
	if (env.state->getPieceAt(to) != Piece::EMPTY())
	  return;
	moves.push_back(Move(to, PAWN, P));
      }
    };

    /**
     * 端攻
     *
     * 歩を打つ
     */
    struct SideAttackDrop : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // { return 263; } //0.161904
      static const char *getName() { return "SideAttackDrop"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (move.ptype() != PAWN) 
	  return false;
	if (! move.isDrop())
	  return false;

	if (move.player() == BLACK)
	{
	  const Position king = env.state->getKingPosition<WHITE>();
	  if ((king.x() >= 8) && (king.y() <= 3))
	  {
	    return (move.to().x() == 9)
	      && (move.to().y() <= 4);
	  }
	  if ((king.x() <= 2) && (king.y() <= 3))
	  {
	    return (move.to().x() == 1)
	      && (move.to().y() <= 4);
	  }
	  return false;
	}
	else
	{
	  assert(move.player() == WHITE);
	  const Position king = env.state->getKingPosition<BLACK>();
	  if ((king.x() >= 8) && (king.y() >= 7))
	  {
	    return (move.to().x() == 9)
	      && (move.to().y() >= 6);
	  }
	  if ((king.x() <= 2) && (king.y() >= 7))
	  {
	    return (move.to().x() == 1)
	      && (move.to().y() >= 6);
	  }
	  return false;
	}
      }
    };
    
    /**
     * 端攻
     *
     * まず突捨
     */
    struct SideAttack : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // { return 263; } //0.161904
      static const char *getName() { return "SideAttack"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (move.ptype() != PAWN) 
	  return false;
	if (move.player() == BLACK)
	{
	  const Position king = env.state->getKingPosition<WHITE>();
	  if ((king.x() >= 8) && (king.y() <= 3))
	  {
	    if (move.from() == newPosition(9,5))
	    {
	      return env.state->getPieceOnBoard(newPosition(9,3)).ptype()
		== PAWN;
	    }
	    if (move.from() == newPosition(9,6))
	    {
	      return env.state->getPieceOnBoard(newPosition(9,4)).ptype()
		== PAWN;
	    }
	    return false;
	  }
	  if ((king.x() <= 2) && (king.y() <= 3))
	  {
	    if (move.from() == newPosition(1,5))
	    {
	      return env.state->getPieceOnBoard(newPosition(1,3)).ptype()
		== PAWN;
	    }
	    if (move.from() == newPosition(1,6))
	    {
	      return env.state->getPieceOnBoard(newPosition(1,4)).ptype()
		== PAWN;
	    }
	    return false;
	  }
	  return false;
	}
	else
	{
	  assert(move.player() == WHITE);
	  const Position king = env.state->getKingPosition<BLACK>();
	  if ((king.x() >= 8) && (king.y() >= 7))
	  {
	    if (move.from() == newPosition(9,5))
	    {
	      return env.state->getPieceOnBoard(newPosition(9,7)).ptype()
		== PAWN;
	    }
	    if (move.from() == newPosition(9,4))
	    {
	      return env.state->getPieceOnBoard(newPosition(9,6)).ptype()
		== PAWN;
	    }
	    return false;
	  }
	  if ((king.x() <= 2) && (king.y() >= 7))
	  {
	    if (move.from() == newPosition(1,5))
	    {
	      return env.state->getPieceOnBoard(newPosition(1,7)).ptype()
		== PAWN;
	    }
	    if (move.from() == newPosition(1,4))
	    {
	      return env.state->getPieceOnBoard(newPosition(1,6)).ptype()
		== PAWN;
	    }
	    return false;
	  }
	  return false;
	}
      }
    };

    /**
     * 相手の歩を動かした後の歩打
     */
    struct DropAfterOpposingPawn : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // { return 385; } // 0.0692099
      static const char *getName() { return "DropAfterOpposingPawn"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (! env.history->hasLastMove()) 
	  return false;
	const Move lastMove=env.history->lastMove();
	const Player P = move.player();
	return move.isDrop()
	  && (move.ptype() == PAWN)
	  && Direction_Table.nextPosition(P,move.to(),U).canPromote(P)
	  && (lastMove.capturePtype() == PAWN)
	  && (Direction_Table.nextPosition(alt(P),lastMove.from(),U)
	      == lastMove.to())
	  && (move.to() == lastMove.from());
      }
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if (! env.history->hasLastMove()) 
	  return;
	const Move lastMove=env.history->lastMove();
	const Player P = env.state->getTurn();
	const Position to = lastMove.from();
	if ((lastMove.capturePtype() == PAWN)
	    && (Direction_Table.nextPosition(alt(P),lastMove.from(),U)
		== lastMove.to())
	    && Direction_Table.nextPosition(P, to, U).isOnBoard()
	    && Direction_Table.nextPosition(P, to, U).canPromote(P)
	    && env.state->hasPieceOnStand(P, PAWN)
	    && (env.state->getPieceOnBoard(to) == Piece::EMPTY())
	    && (Ptype_Table.canDropTo(P, PAWN, to)))
	{
	  out.push_back(Move(to, PAWN, P));
	}
      }
    };

    /**
     * 垂れ歩を受ける
     *
     * 垂れ歩の先に駒があっても気にしない方が性能が良いらしい
     */
    struct ImmediateAntiPawnPromotion : public FixedProbabilityCategory
    {
      static FixedValueTable probTable;
      static const char *getName() { return "AntiPawnPromotion!"; }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	if (! env.history->hasLastMove()) 
	  return false;
	const Move lastMove=env.history->lastMove();
	const Player P = move.player();
	if (move.isDrop()
	    && (move.ptype() == PAWN)
	    && (lastMove.ptype() == PAWN))
	{
	  const Position focus = Direction_Table.nextPosition(P,move.to(),U);
	  return focus.canPromote(alt(P))
	    && (Direction_Table.nextPosition(P,focus,U)
		== lastMove.to());
	}
	return false;
      }
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	if (! env.history->hasLastMove()) 
	  return;
	const Move lastMove=env.history->lastMove();
	const Player P = env.state->getTurn();
	if (lastMove.ptype() == PAWN)
	{
	  const Position focus = 
	    Direction_Table.nextPosition(alt(P),lastMove.to(),U);
	  if (focus.canPromote(alt(P)))
	  {
	    const Position target =
	      Direction_Table.nextPosition(alt(P),focus,U);
	    if ((env.state->getPieceAt(target) == Piece::EMPTY()) // はみ出す可能性
		&& env.state->hasPieceOnStand(P, PAWN)
		&& (! env.state->isPawnMaskSet(P, target.x())))
	    {
	      out.push_back(Move(target, PAWN, P));
	    }
	  }
	}
      }
    };
  } // namespace category
} // namespace osl

#endif /* _PAWN_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
