/* addEffect.h
 */
#ifndef _CATEGORY_ADDEFFECT_H
#define _CATEGORY_ADDEFFECT_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/carray.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include "osl/moveStack.h"
#include "osl/category/ptypePtypeProbTable.h"
#include <utility>

namespace osl
{
  namespace category
  {
    /**
     * 敵の駒に利きをつける
     */
    struct AddEffect : public TableProbabilityCategory
    {
      static PtypePtypeProbTable probTable;
      static const char *getName() { return "AddEffect"; }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, Ptype target, 
		 int pieceValue)
      {
	const Player opponent = alt(env.state->getTurn());
	for (int num=ptypeTable.getIndexMin(target);
	     num<ptypeTable.getIndexLimit(target);
	     ++num)
	{
	  const Piece p=env.state->getPieceOf(num);
	  if (isPiece(p) 
	      && isOnBoard(p) 
	      && (getOwner(p)==opponent) 
	      && env.state->hasEffectFromTo(getPtypeO(move),getTo(move),
					    getPosition(p)))
	  {
	    const bool supported 
	      = env.state->hasEffectBy(opponent, getPosition(p));
	    const size_t index = 
	      probTable.getIndex(target, supported, getPtype(move), pieceValue);
	    return std::make_pair(true,index);
	  }
	}
	return std::make_pair(false,0u);
      }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int pieceValue)
      {
	static const Ptype ptypes[] = 
	  {
	    ROOK, BISHOP, GOLD, SILVER, KNIGHT, LANCE, PAWN,
	  }; // KING は別のカテゴリ
	for (size_t i=0; i<sizeof(ptypes)/sizeof(ptypes[0]); ++i)
	{
	  const std::pair<bool,size_t> r 
	    = getIndexIf(env, move, ptypes[i], pieceValue);
	  if (r.first)
	    return r;
	}
	return std::make_pair(false,0u);
      }

#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	Ptype targetPtype=getPtype(p);
	GenerateAddEffectMoves<effect_state_t,StoreMoveAction>::
	  generateMoves(state.getTurn(), state, to, store);
	PtypePtypeProbTable::
	  addProbability(rawMoves,limit,targetPtype,moves);
      }
#endif
    };

    /**
     * 直前に動いた敵の駒に利きをつける
     *
     * ここでは駒損しないもののみを対象にする (歩損まで)
     * (それらは後の方で AddEffect が拾う)
     * 
     * FIXME: isInCategory では hasEffectFromTo を使っているため
     * generate と 一貫性が無い
     */
    struct AddEffectToLastMove : public TableProbabilityCategory
    {
      static PtypePtypeProbTable probTable;
      static const char *getName();
      static const int minProb() { return 381; }
      static const int pieceValueLimit;
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int pieceValue)
      {
	if ((! env.history->hasLastMove())
	    || (pieceValue < pieceValueLimit))
	  return std::make_pair(false,0u);
	if (env.state->hasEffectFromTo(getPtypeO(move),getTo(move),
				       getTo(env.history->lastMove())))
	{
	  const Move lastMove = env.history->lastMove();
	  const Ptype target = getPtype(lastMove);
	  const bool supported 
	    = env.state->hasEffectBy(alt(getPlayer(lastMove)),getTo(lastMove));
	  const size_t index 
	    = probTable.getIndex(target, supported,getPtype(move), pieceValue);
	  return std::make_pair(true,index);
	}
	return std::make_pair(false,0u);
      }
      static void generate(const CategoryEnv& env, MoveLogProbVector& out);
      static void generate(const CategoryEnv& env, MoveLogProbVector& out,
			   int *indices);
    };

  } // namespace category
} // namespace osl

#endif /* _CATEGORY_ADDEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
