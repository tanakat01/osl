/* addEffect.h
 */
#ifndef _CATEGORY_ADDEFFECT_H
#define _CATEGORY_ADDEFFECT_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/ptypePtypeProbTable.h"
#include "osl/misc/carray.h"
#include "osl/container/moveVector.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/container/moveStack.h"
#include "osl/effect_util/effectUtil.h"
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
	if (highest[0] != Piece::EMPTY())
	{
	  CArray<bool,2> supported;
	  if(highest[0].position().isPieceStand())
	    supported[0]=false;
	  else
	    supported[0] = 
	      env.state->hasEffectBy(opponent, highest[0].position());
	  if(highest[1].position().isPieceStand())
	    supported[1]=false;
	  else
	    supported[1] = 
	      env.state->hasEffectBy(opponent, highest[1].position());
	  const size_t index = 
	    probTable.getIndex(highest[0].ptype(),  highest[1].ptype(),
			       supported, move.ptype(), pieceValue);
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
	if (env.state->hasEffectFromTo(move.ptypeO(),move.to(),
				       env.history->lastMove().to()))
	{
	  const Move lastMove = env.history->lastMove();
	  const Ptype target = lastMove.ptype();
	  const bool supported 
	    = env.state->hasEffectBy(alt(lastMove.player()),lastMove.to());
	  const size_t index 
	    = probTable.getIndex(target, supported,move.ptype(), pieceValue);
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
