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
	const Move last_move = env.history->lastMove();
	if ((! last_move.isNormal()) || (pieceValue < pieceValueLimit))
	  return std::make_pair(false,0u);
	if (env.state->hasEffectFromTo(move.ptypeO(),move.to(),
				       env.history->lastMove().to()))
	{
	  const Ptype target = last_move.ptype();
	  const bool supported 
	    = env.state->hasEffectBy(alt(last_move.player()),last_move.to());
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

    /**
     * 角道を開ける。ただし銀が角の利きに沿って進むのも含む
     */
    struct OpenBishop : public StandardProbabilityCategory
    {
      static Interpolator<PieceValueTable> probTable;
      static const char *getName() { return "OpenBishop"; }
      static bool isInCategory(const CategoryEnv& env,
			       Move move)
      {
	const Player player = move.player();
	return
	  (env.state->hasEffectByPtype<BISHOP>(player, move.from()) &&
	   (move.from().x() >= 3 && move.from().x() <= 7 &&
	    move.from().y() >= 3 && move.from().y() <= 7));
      }
    };
  } // namespace category
} // namespace osl

#endif /* _CATEGORY_ADDEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
