/* kingEscape.h
 */
#ifndef _KINGESCAPE_H
#define _KINGESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/generateEscapeMoves.h"
#include "osl/storeMoveAction.h"
namespace osl
{
  namespace category
  {
    /**
     * 既に王手がかかっているときに逃げる手を生成する
     */
    struct KingEscape
    {
      static const ProbabilityType probType = FIXED;
      static int fixedProb() { return 200; }
      static const char *getName() { return "Check"; }
#if 0
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
      }
#endif
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	const Player player = env.state->getTurn();
	const Piece kingPiece=env.state->getKingPiece(player);
	const Position kingPosition=getPosition(kingPiece);
	if (! env.state->hasEffectBy(alt(player), kingPosition))
	  return;

	StoreMoveAction store(out);
	if (player == BLACK)
	  GenerateEscapeMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	    template generateMovesBy<BLACK,KING>(*env.state,kingPiece,store);
	else
	  GenerateEscapeMoves<CategoryEnv::effect_state_t,StoreMoveAction>::
	    template generateMovesBy<WHITE,KING>(*env.state,kingPiece,store);
      }
    };

    struct CategoryTraits<KingEscape>
    {
      static const bool cutIfGenerate = true;
    };

  } // namespace category
} // namespace osl

#endif /* _KINGESCAPE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
