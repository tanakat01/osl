/* kingEscape.h
 */
#ifndef _KINGESCAPE_H
#define _KINGESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/generateEscapeMoves.h"
#include "osl/storeMoveAction.h"
#include "osl/neighboring8.h"
namespace osl
{
  namespace category
  {
    /**
     * 既に王手がかかっているときに逃げる手を生成する
     */
    struct KingEscape : public FixedProbabilityCategory
    {
      static const ProbabilityType probType = FIXED;
      static int fixedProb() { return 200; }
      static const char *getName() { return "KingEscape"; }
      static const bool cutIfGenerate = true;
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

    /**
     * 入玉
     */
    struct EnteringKing : public FixedProbabilityCategory
    {
      static int fixedProb() { return 700; } // いくつか分からないが PtypePosition に任せると 2000 になるので
      static const char *getName() { return "EnteringKing"; }

      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return (getPtype(move) == KING)
	  && canPromotePosition(getPlayer(move), getTo(move));
      }
    };

    /**
     * 動いた(drop含む)後の場所から動いた駒が自玉の8近傍に利く
     * もしくは8近傍を固める
     */
    struct DirectDefenseToKing8 : public FixedProbabilityCategory
    {
      static const ProbabilityType probType = FIXED;
      // DirectAttackToPtypeAroundKing8 が 660-900 だったので適当に
      static int fixedProb() { return 800; }
      static const char *getName() { return "DirectDefenseToKing8"; }
    public:
      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	const PtypeO ptypeo = getPtypeO(move);
	const Position to = getTo(move);
	const Position kingPosition =
	  env.state->getKingPosition(env.state->getTurn());
	return Neighboring8::isNeighboring8(kingPosition - getTo(move))
	  || Neighboring8::hasEffectFromNeighboring8(*env.state, ptypeo, 
						     to, kingPosition);
      }
    };
    
  } // namespace category
} // namespace osl

#endif /* _KINGESCAPE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
