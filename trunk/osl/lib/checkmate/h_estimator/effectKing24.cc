#include "osl/trace.h"
OSL_TRACE;

/* effectKing24.cc
 */
#include "osl/checkmate/h_estimator/effectKing24.h"
#include "osl/checkmate/h_estimator/callEstimate.h"
#include "osl/applyMove.h"
#include <iostream>
#include <fstream>

using osl::stat::SparseElement;
using osl::stat::SparseInstance;

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      CArray<double,EffectKing24::wlength> EffectKing24::proof_weights;
      CArray<double,EffectKing24::wlength> EffectKing24::disproof_weights;
      double EffectKing24::proof_intercept = 0.0;
      double EffectKing24::disproof_intercept = 0.0;
      int EffectKing24::max = 20;

      EffectKing24::index2offset_t EffectKing24::white_index2offset =
      {{
	NEW_OFFSET( 2,-2),
	NEW_OFFSET( 1,-2),
	NEW_OFFSET( 0,-2),
	NEW_OFFSET(-1,-2),
	NEW_OFFSET(-2,-2),

	NEW_OFFSET( 2,-1),
	NEW_OFFSET( 1,-1),
	NEW_OFFSET( 0,-1),
	NEW_OFFSET(-1,-1),
	NEW_OFFSET(-2,-1),

	NEW_OFFSET( 2, 0),
	NEW_OFFSET( 1, 0),
	NEW_OFFSET(-1, 0),
	NEW_OFFSET(-2, 0),

	NEW_OFFSET( 2, 1),
	NEW_OFFSET( 1, 1),
	NEW_OFFSET( 0, 1),
	NEW_OFFSET(-1, 1),
	NEW_OFFSET(-2, 1),

	NEW_OFFSET( 2, 2),
	NEW_OFFSET( 1, 2),
	NEW_OFFSET( 0, 2),
	NEW_OFFSET(-1, 2),
	NEW_OFFSET(-2, 2),
      }};

      EffectKing24::index2offset_t EffectKing24::black_index2offset =
      {{
	NEW_OFFSET(-2, 2),
	NEW_OFFSET(-1, 2),
	NEW_OFFSET( 0, 2),
	NEW_OFFSET( 1, 2),
	NEW_OFFSET( 2, 2),

	NEW_OFFSET(-2, 1),
	NEW_OFFSET(-1, 1),
	NEW_OFFSET( 0, 1),
	NEW_OFFSET( 1, 1),
	NEW_OFFSET( 2, 1),

	NEW_OFFSET(-2, 0),
	NEW_OFFSET(-1, 0),
	NEW_OFFSET( 1, 0),
	NEW_OFFSET( 2, 0),

	NEW_OFFSET(-2,-1),
	NEW_OFFSET(-1,-1),
	NEW_OFFSET(-0,-1),
	NEW_OFFSET( 1,-1),
	NEW_OFFSET( 2,-1),

	NEW_OFFSET(-2,-2),
	NEW_OFFSET(-1,-2),
	NEW_OFFSET(-0,-2),
	NEW_OFFSET( 1,-2),
	NEW_OFFSET( 2,-2),
      }};

    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

void osl::checkmate::h_estimator::
EffectKing24::init(const char *proof_weights_filename, 
		   const char *disproof_weights_filename)
{
  load(proof_weights_filename, proof_weights, proof_intercept);
  load(disproof_weights_filename, disproof_weights, disproof_intercept);
}

void osl::checkmate::h_estimator::
EffectKing24::load(const char *filename, weights_t& w,
		   double& intercept)
{
  std::ifstream is(filename);
  assert(is);
  for (int i=0; i<wlength; ++i)
  {
    is >> w[i];
  }
  assert(is);
  is >> intercept;		// intercept may not exist
  double dummy;
  if (is >> dummy)
  {
    std::cerr << "additional data found in proof weights\n"
	      << dummy << "\n";
    assert(0);
  }
}


void osl::checkmate::h_estimator::
EffectKing24::estimate(Player attacker, const NumEffectState& state, 
		       unsigned int& proof_number, unsigned int& disproof_number)
{
  const int ATTACK_STAND_INDEX = seed_t::ATTACK_STAND_INDEX;
  const int DEFENSE_STAND_INDEX = seed_t::DEFENSE_STAND_INDEX;
  const int ATTACK_EFFECT_INDEX = seed_t::ATTACK_EFFECT_INDEX;
  const int DEFENSE_EFFECT_INDEX = seed_t::DEFENSE_EFFECT_INDEX;

  const Player defender = alt(attacker);
  double proof = proof_intercept;
  double disproof = disproof_intercept;

  // stand
  for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    if (const int attack_count = state.countPiecesOnStand(attacker, ptype))
    {
      const int index = ATTACK_STAND_INDEX + i;
      proof    += attack_count * proof_weights[index];
      disproof += attack_count * disproof_weights[index];
    }
    if (const int defense_count = state.countPiecesOnStand(defender, ptype))
    {
      const int index = DEFENSE_STAND_INDEX + i;
      proof    += defense_count * proof_weights[index];
      disproof += defense_count * disproof_weights[index];
    }
  }

  // castle + effect
  const Position king_position = state.getKingPosition(defender);
  const index2offset_t& index2offset 
    = (defender == BLACK) ? black_index2offset : white_index2offset;

  for (unsigned int index=0; index<index2offset.capacity(); ++index)
  {
    const Offset offset = index2offset[index];
    const Position target = king_position + offset;
    assert((0 <= index) && (index <= 24));
    if (isOnBoard(target))
    {
      const Piece piece = state.getPieceAt(target);

      // castle
      if (isPiece(piece) && (getOwner(piece) == defender))
      {
	proof    += proof_weights[index];
	disproof += disproof_weights[index];
      }
      // effect
      if (const int attack_count 
	  = state.countEffect(attacker, target))
      {
	proof    += attack_count * proof_weights   [ATTACK_EFFECT_INDEX+index];
	disproof += attack_count * disproof_weights[ATTACK_EFFECT_INDEX+index];
      }
      if (const int defense_count 
	  = state.countEffect(defender, target))
      {
	proof    += defense_count * proof_weights   [DEFENSE_EFFECT_INDEX+index];
	disproof += defense_count * disproof_weights[DEFENSE_EFFECT_INDEX+index];
      }
    }
    else
    {
      // castle
      proof    += proof_weights[index];
      disproof += disproof_weights[index];
      // effect .. empty
    }
  }

  proof_number = saturate(proof);
  disproof_number = saturate(disproof);
}

void osl::checkmate::h_estimator::
EffectKing24::estimate(Player attacker, NumEffectState& state, Move move, 
		       unsigned int& proof_number, unsigned int& disproof_number)
{
  CallEstimate<EffectKing24> helper = 
    {
      attacker, state, proof_number, disproof_number
    };
  ApplyMoveOfTurn::doUndoMove(state, move, helper);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
