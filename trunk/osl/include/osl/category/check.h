/* check.h
 */
#ifndef _CHECK_H
#define _CHECK_H

#include "osl/category/categoryEnv.h"
#include "osl/category/probTable.h"
#include "osl/category/categoryTraits.h"
#include "osl/generateAddEffectMoves.h"
#include "osl/storeMoveAction.h"

namespace osl
{
  namespace category
  {
    /**
     * ²¦¼ê
     */
    struct Check
    {
      static const ProbabilityType probType = STANDARD;
      static size_t minProb() { return 0; }
      static const ProbTable probTable;
      static const char *getName() { return "Check"; }
#if 0
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
      }
#endif
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	StoreMoveAction store(out);
	const Position target = 
	  env.state->getKingPosition(alt(env.state->getTurn()));
	GenerateAddEffectMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	  generateMoves(env.state->getTurn(), *env.state, target, store);
      }
    };

  } // namespace category
} // namespace osl

#endif /* _CHECK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
