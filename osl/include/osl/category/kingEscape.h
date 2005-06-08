/* kingEscape.h
 */
#ifndef CATEGORY_KINGESCAPE_H
#define CATEGORY_KINGESCAPE_H

#include "osl/category/categoryEnv.h"
#include "osl/category/categoryTraits.h"
#include "osl/category/ptypePtypeProbTable.h"
#include "osl/move_generator/escape.h"
#include "osl/move_action/store.h"
#include "osl/container/moveStack.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/neighboring8.h"
namespace osl
{
  namespace category
  {
    /**
     * 既に王手がかかっているときに逃げる手を生成する
     */
    struct KingEscape : public StandardProbabilityCategory
    {
      static Interpolator<PieceValueTable> probTable;
      static const char *getName() { return "KingEscape"; }
      static const bool IsKingEscape = true;
      static void generate(const CategoryEnv& env, MoveVector& out)
      {
	const Player player = env.state->getTurn();
	const Piece kingPiece=env.state->getKingPiece(player);
	const Position king_position=kingPiece.position();
	/**
	 * 自玉がいなくても大丈夫にする
	 */
	if (king_position.isPieceStand()) return;
	if (! env.state->hasEffectBy(alt(player), king_position))
	  return;

	move_action::Store store(out);
	assert(kingPiece == (*env.state).getPieceAt(king_position));
	if (player == BLACK)
	  move_generator::Escape<BLACK,CategoryEnv::effect_state_t,move_action::Store>::
	    generateMoves(*env.state,kingPiece,store);
	else
	  move_generator::Escape<WHITE,CategoryEnv::effect_state_t,move_action::Store>::
	    generateMoves(*env.state,kingPiece,store);
      }
    };

    /**
     * 入玉. もしくは8近傍の歩を進める(逃げ道)
     */
    struct EnteringKing : public FixedProbabilityCategory
    {
      static FixedValueTable probTable; // 700;
      static const char *getName() { return "EnteringKing"; }

      static bool isInCategory(const CategoryEnv& env, Move move)
      {
	return ((move.ptype() == KING)
		&& move.to().canPromote(move.player()))
	  || ((move.ptype() == PAWN)
	      && Neighboring8::isNeighboring8
	      (move.to(), env.state->getKingPosition(env.state->getTurn())));
      }
    };

    /**
     * 動いた(drop含む)後の場所から動いた駒が自玉の8近傍に利く
     * もしくは8近傍を固める．
     */
    struct DirectDefenseToKing8 : public TableProbabilityCategory
    {
      static Interpolator<PtypePtype2ProbTable> probTable;
      static const char *getName() { return "DirectDefenseToKing8"; }
    public:
      static bool isInCategory(const CategoryEnv& env, PtypeO ptypeo, 
			       Position to, Position king_position)
      {
	env.state->getKingPosition(env.state->getTurn());
	return Neighboring8::isNeighboring8(to, king_position)
	  || Neighboring8Direct::hasEffect(*env.state, ptypeo, 
					   to, king_position);
      }
      static std::pair<bool,size_t> 
      getIndexIf(const CategoryEnv& env, Move move, int piece_value)
      {
	const PtypeO ptypeo = move.ptypeO();
	const Position to = move.to();
	const Player turn = env.state->getTurn();
	const Position king_position = env.state->getKingPosition(turn);
	if (! isInCategory(env, ptypeo, to, king_position))
	  return std::make_pair(false,0u);

	const Move last_move = env.history->lastMove();
	Ptype attack_ptype = PTYPE_EMPTY;
	bool attack_back = false;
	if (last_move.isNormal()
	    && Neighboring8Direct::hasEffect(*env.state, last_move.ptypeO(),
					     last_move.to(), king_position))
	{
	  attack_ptype = last_move.ptype();
	  attack_back = env.state->hasEffectFromTo(ptypeo, to, last_move.to());
	}
	const CArray<bool,2> attributes = { attack_back, move.isDrop() };
	const int defense_count = env.state->countEffect(turn, move.to());
	const size_t index 
	  = probTable.getIndex(static_cast<Ptype>(defense_count),
			       move.ptype(), attributes,
			       attack_ptype, piece_value);
	return std::make_pair(true,index);


      }
    };
    
  } // namespace category
} // namespace osl

#endif /* _KINGESCAPE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
