/* ntesukiMoveGenerator.cc
 */
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/state/numEffectState.h"
#include "osl/effect_util/neighboring8Direct.h"
#include "osl/effect_util/neighboring25Direct.h"
#include "osl/move_generator/escape_.h"
#include "osl/move_classifier/canAttackInNMoves.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/move_classifier/check_.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/move_generator/addEffect_.h"
#include "osl/move_generator/drop.h"
#include "osl/move_generator/addEffect8.h"
#include "osl/move_generator/kingWalk.h"
#include "osl/move_generator/openKingRoad.h"
#include "osl/move_generator/dropAroundKing8.h"
#include "osl/move_generator/captureEffectToAroundKing8.h"
#include "osl/move_generator/addEffect8Defense.h"
#include "osl/move_action/store.h"
#include <iostream>

/*
 * n 手すき探索で用いる move generator.
 */

namespace osl
{
  namespace ntesuki
  {
    /* ----------------------------------------------------------------------
     * BASE
     * ----------------------------------------------------------------------
     */
    NtesukiAttackMoveGenerator::
    NtesukiAttackMoveGenerator(bool verbose)
      : verbose(verbose) {}
    NtesukiAttackMoveGenerator::~NtesukiAttackMoveGenerator() {}
    template <Player P>
    void NtesukiAttackMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves)
    {
      MoveVector move_candidates;
      const Position pos = state.template getKingPosition<P>();
      const bool check = state.hasEffectBy(PlayerTraits<P>::opponent, pos);
      
      if (check)
      {
	GenerateEscapeKing::generate(state, move_candidates);
	moves = NtesukiMoveList(state, move_candidates);
      }
    }
    template void NtesukiAttackMoveGenerator::generate<BLACK>(const NumEffectState& state,
							      NtesukiMoveList& moves);
    template void NtesukiAttackMoveGenerator::generate<WHITE>(const NumEffectState& state,
							      NtesukiMoveList& moves);

    NtesukiDefenseMoveGenerator::
    NtesukiDefenseMoveGenerator(bool verbose)
      : verbose(verbose) {}
    NtesukiDefenseMoveGenerator::~NtesukiDefenseMoveGenerator() {}
    template <Player P>
    void NtesukiDefenseMoveGenerator::
    generate(const NumEffectState& state,
	     NtesukiMoveList& moves,
	     const Position& last_to)
    {
      MoveVector move_candidates;
      const Position pos = state.template getKingPosition<P>();
      const bool check = state.hasEffectBy(PlayerTraits<P>::opponent, pos);
      
      if (check)
      {
	GenerateEscapeKing::generate(state, move_candidates);
	moves = NtesukiMoveList(state, move_candidates);
      }
    }
    template void NtesukiDefenseMoveGenerator::generate<BLACK>(const NumEffectState& state,
							       NtesukiMoveList& moves,
							       const Position& last_to);
    template void NtesukiDefenseMoveGenerator::generate<WHITE>(const NumEffectState& state,
							       NtesukiMoveList& moves,
							       const Position& last_to);

  }//ntesuki
}//osl


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
