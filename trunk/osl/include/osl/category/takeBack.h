/* takeBack.h
 */
#ifndef _TAKEBACK_H
#define _TAKEBACK_H

#include "osl/position.h"
#include "osl/moveLogProbVector.h"
#include "osl/generateCaptureMoves.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/probTable.h"
namespace osl
{
  namespace category
  {
    /**
     * 取り返し
     */
    struct TakeBack
    {
      static const bool hasGenerator = true;
      static const bool useTableProbability = false;
      static size_t minimumProb() { return 158; } // 33.46%
      static size_t fixedProb() { return 158; }
      static const ProbTable *probTable;
      static const char *getName() { return "TakeBack"; }
      static bool isEffective(const CategoryEnv& env)
      {
	return env.hasLastMove();
      }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	assert(isEffective(env));
	return getTo(env.lastMove()) == getTo(move);
      }
      static void generate(const CategoryEnv& env, int limit, MoveVector& out)
      {
	assert(isEffective(env));
	StoreMoveAction store(out);
	GenerateCaptureMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	  generateMoves(env.state().getTurn(), env.state(), 
			getTo(env.lastMove()), store);
      }
#if 0
      static void addProbability(const CategoryEnv& env, 
				 const MoveVector& moves, int limit, 
				 MoveLogProbVector& out)
      {
	probTable->addProbability(env.state(), moves, limit, out);
      }
#endif
    };

    /**
     * 直前の直前の自分の指手を続けるもののうち駒をとるもの
     */
    struct ContinueCapture
    {
      static const bool hasGenerator = false;
      static const bool useTableProbability = false;
      static size_t minimumProb() { return 325; }
      static size_t fixedProb() { return 325; }
      static const ProbTable *probTable;
      const char *getName() const { return "ContinueCapture"; }
      static bool isEffective(const CategoryEnv& env)
      {
	return env.hasLastMove(2);
      }
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const Move lastLastMove=env.lastMove(2);
	return (getFrom(move) == getTo(lastLastMove)) 
	  && (getCapturePtype(move) != PTYPE_EMPTY);
      }
    };

  } // namespace category
} // namespace osl

#endif /* _TAKEBACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
