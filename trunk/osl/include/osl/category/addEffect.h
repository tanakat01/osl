/* addEffect.h
 */
#ifndef _CATEGORY_ADDEFFECT_H
#define _CATEGORY_ADDEFFECT_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/ptypePtypeProbTable.h"
#include "osl/carray.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include "osl/moveStack.h"
#include "osl/effectUtil.h"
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
      static Interpolator<PtypePtype2ProbTable> probTable;
      static const char *getName() { return "AddEffect"; }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int pieceValue)
      {
	const Player opponent = alt(env.state->getTurn());
	CArray<Piece,2> highest; 
	EffectUtil::mostValuableEffectOfMoveNotKing
	  (opponent, *env.state, move, highest);
	if (highest[0] != PIECE_EMPTY)
	{
	  CArray<bool,2> supported;
	  if(isOffBoard(getPosition(highest[0])))
	    supported[0]=false;
	  else
	    supported[0] = 
	      env.state->hasEffectBy(opponent, getPosition(highest[0]));
	  if(isOffBoard(getPosition(highest[1])))
	    supported[1]=false;
	  else
	    supported[1] = 
	      env.state->hasEffectBy(opponent, getPosition(highest[1]));
	  const size_t index = 
	    probTable.getIndex(getPtype(highest[0]),  getPtype(highest[1]),
			       supported, getPtype(move), pieceValue);
	    return std::make_pair(true,index);
	}
	return std::make_pair(false,0u);
      }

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
      static Interpolator<PtypePtypeProbTable> probTable;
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
