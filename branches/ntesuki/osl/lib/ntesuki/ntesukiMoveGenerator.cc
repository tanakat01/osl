/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/effect_util/neighboring25Direct.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_classifier/check.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/ntesuki/enhancements.h"

/*
 * n 手すき探索で用いる move generator.
 */

namespace osl
{
  namespace ntesuki
  {
    NtesukiMoveGenerator::NtesukiMoveGenerator(bool verbose)
      :verbose(verbose) {}
    NtesukiMoveGenerator::~NtesukiMoveGenerator() {}

    static void
    generate_moves(const NumEffectState& state,
		       MoveVector& moves)
    {
      if (EffectUtil::isKingInCheck(state.getTurn(), state))
      {
	// 王手がかかっている時は防ぐ手のみを生成
	GenerateEscapeKing::generate(state, moves);
      }
      else
      {
	MoveVector all_moves;
	// そうでなければ全ての手を生成
	GenerateAllMoves::generate(state.getTurn(), state, all_moves);
	// この指手は，玉の素抜きがあったり，打歩詰の可能性があるので
	// 確認が必要
	using namespace osl::move_classifier;
	const Position opKingPosition =
	  state.getKingPosition (alt(state.getTurn()));
	for (unsigned int i=0; i<all_moves.size(); ++i)
	{
	  const Move m = all_moves[i];
	  if (m.isDrop()
	      || PlayerMoveAdaptor<SafeMove>::isMember(state, m))
	  {
#ifdef READ_ATTACK_MOVES_ONLY
	    if (move_classifier::PlayerMoveAdaptor<move_classifier::Check>::isMember(state, m) ||
		Neighboring8Direct::hasEffect(state, m.ptypeO(), m.to(),
					      opKingPosition))
	    {
	      moves.push_back(m);
	    }
	    else
	    {
	      Ptype c_ptype = m.capturePtype();
	      if (!isBasic(c_ptype)) c_ptype = unpromote(c_ptype);
	      if (c_ptype != PTYPE_EMPTY &&
		  c_ptype != PAWN &&
		  c_ptype != LANCE
		  )
	      {
		moves.push_back(m);
	      }
	    }
#else
	    moves.push_back(m);
#endif
	  }
	}
      }

    }

    template <Player P>
    void NtesukiMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      MoveVector all_moves;
      generate_moves(state, all_moves);
      moves = NtesukiMoveList(state, all_moves);

      //if under attack, all moves are treated as attack move
      if (EffectUtil::isKingInCheck(P, state))
      {
	for (NtesukiMoveList::iterator move_it = moves.begin();
	     move_it != moves.end(); move_it++)
	  move_it->setAttack();
	return;
      }
      
      const Position opKingPosition =
	state.getKingPosition (alt(state.getTurn()));

      for (NtesukiMoveList::iterator move_it = moves.begin();
	   move_it != moves.end(); move_it++)
      {
	const Move m = move_it->getMove();
	if (move_it->isCheck())
	{
	  move_it->setAttack();
	  continue;
	}
	const Position from = m.from();
      }//for each move in all_moves
    }//generate
    template void NtesukiMoveGenerator::generate<BLACK>(const NumEffectState& state,
							NtesukiMoveList& moves);
    template void NtesukiMoveGenerator::generate<WHITE>(const NumEffectState& state,
							NtesukiMoveList& moves);

  }//ntesuki
}//osl


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
