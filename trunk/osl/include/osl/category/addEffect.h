/* addEffect.h
 */
#ifndef _ADDEFFECT_H
#define _ADDEFFECT_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/carray.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include <utility>

namespace osl
{
  namespace category
  {
    class AddEffectProbTable
    {
      static const CArray<int,16*16> prob;
      static const CArray<int,16> minVals;
    public:
      static int getProb(Ptype targetPtype,Ptype attackerPtype)
      {
	size_t index=static_cast<int>(targetPtype)*16+static_cast<int>(attackerPtype);
	return prob[index];
      }
      static int getMinVal(Ptype targetPtype)
      {
	size_t index=static_cast<int>(targetPtype);
	return minVals[index];
      }
      static int getPawnProb(Ptype targetPtype)
      {
	return getProb(targetPtype,PAWN);
      }
      static void addProbability(const MoveVector& rawMoves, 
				 int limit, Ptype targetPtype,
				 MoveLogProbVector& moves)
      {
	for (MoveVector::const_iterator p=rawMoves.begin(); p!=rawMoves.end();
	     ++p)
	{
	  /**
	   * tableを作る時はpromote前のptypeだったが良とする．
	   */
	  const Ptype attackerPtype=getPtype(*p);
	  const int moveProb =getProb(targetPtype, attackerPtype);
	  if (moveProb <= limit) 
	    moves.push_back(*p, moveProb);
	}
      }
    };

    /**
     * 敵の駒に利きをつける
     */
    struct AddEffect
    {
      static const ProbabilityType probType = SPECIAL;
      static const AddEffectProbTable probTable;
      static const char *getName() { return "AddEffect"; }
      static const int minProb() { return 381; }
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, Move move,
					   Ptype target)
      {
	for (int num=ptypeTable.getIndexMin(target);
	     num<ptypeTable.getIndexLimit(target);
	     ++num)
	{
	  const Piece p=env.state->getPieceOf(num);
	  if (isPiece(p) 
	      && isOnBoard(p) 
	      && (getOwner(p)==alt(env.state->getTurn())) 
	      && env.state->hasEffectFromTo(getPtypeO(move),getTo(move),
					    getPosition(p)))
	    return std::make_pair(true,probTable.getProb(target,getPtype(move)));
	}
	return std::make_pair(false,0);
      }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return getProbIf(env,move).first;
      }
      static std::pair<bool,int> getProbIf(const CategoryEnv& env, Move move)
      {
	static const Ptype ptypes[] = 
	  {
	    ROOK, BISHOP, GOLD, SILVER, KNIGHT, LANCE, PAWN,
	  }; // KING は別のカテゴリ
	for (size_t i=0; i<sizeof(ptypes)/sizeof(ptypes[0]); ++i)
	{
	  const std::pair<bool,int> r = getProbIf(env, move, ptypes[i]);
	  if (r.first)
	    return r;
	}
	return std::make_pair(false,0);
      }
#if 0
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	Ptype targetPtype=getPtype(p);
	GenerateAddEffectMoves<effect_state_t,StoreMoveAction>::
	  generateMoves(state.getTurn(), state, to, store);
	AddEffectProbTable::
	  addProbability(rawMoves,limit,targetPtype,moves);
	// pawn かそうでないかで確率が違う (AddEffectProbTable::getPawnProb(targetPtype)<limit)
      }
#endif
    };

  } // namespace category
} // namespace osl

#endif /* _ADDEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
