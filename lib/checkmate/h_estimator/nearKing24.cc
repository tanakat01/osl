#include "osl/trace.h"
OSL_TRACE;

/* nearKing24.cc
 */
#include "osl/checkmate/h_estimator/nearKing24.h"
#include "osl/checkmate/h_estimator/effectKing24.h"
#include "osl/checkmate/h_estimator/callEstimate.h"
#include "osl/applyMove.h"
#include <iostream>
#include <fstream>

using osl::stat::SparseElement;
using osl::stat::SparseInstance;

#if 0
// 後で復活
struct ValueMapping
{
  enum { STEPS = 20};
  
  CArray<int, STEPS> proofs;
  CArray<int, STEPS> disproofs;
  static int index(const double& val) 
  {
    const int result = static_cast<int>(floor((val+1.0)*10));
    return std::max(0, std::min(STEPS-1, result));
  }
  void mapTo(const double& value, unsigned int& proof, unsigned int& disproof)
  {
    const int index = ValueMapping::index(value);
    proof = proofs[index];
    disproof = disproofs[index];
  }
  void load(const char *filename)
  {
    std::ifstream is(filename);
    assert(is);
    for (int i=0; i<STEPS; ++i)
    {
      is >> proofs[i] >> disproofs[i];
    }
    assert(is);
  }
};
#endif

/* ------------------------------------------------------------------------- */

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      CArray<double,NearKing24::wlength> NearKing24::proof_weights;
      CArray<double,NearKing24::wlength> NearKing24::disproof_weights;
      double NearKing24::proof_intercept = 0.0;
      double NearKing24::disproof_intercept = 0.0;
      int NearKing24::max = 20;

      NearKing24::relative_ptypeo_t NearKing24::reverse_ptypeo = 
      {{
	PTYPEO_EMPTY,
	PTYPEO_EDGE,
	NEW_PTYPEO(BLACK,PPAWN),
	NEW_PTYPEO(BLACK,PLANCE),
	NEW_PTYPEO(BLACK,PKNIGHT),
	NEW_PTYPEO(BLACK,PSILVER),
	NEW_PTYPEO(BLACK,PBISHOP),
	NEW_PTYPEO(BLACK,PROOK),
	NEW_PTYPEO(BLACK,KING),
	NEW_PTYPEO(BLACK,GOLD),
	NEW_PTYPEO(BLACK,PAWN),
	NEW_PTYPEO(BLACK,LANCE),
	NEW_PTYPEO(BLACK,KNIGHT),
	NEW_PTYPEO(BLACK,SILVER),
	NEW_PTYPEO(BLACK,BISHOP),
	NEW_PTYPEO(BLACK,ROOK),

	PTYPEO_EMPTY,
	PTYPEO_EDGE,
	NEW_PTYPEO(WHITE,PPAWN),
	NEW_PTYPEO(WHITE,PLANCE),
	NEW_PTYPEO(WHITE,PKNIGHT),
	NEW_PTYPEO(WHITE,PSILVER),
	NEW_PTYPEO(WHITE,PBISHOP),
	NEW_PTYPEO(WHITE,PROOK),
	NEW_PTYPEO(WHITE,KING),
	NEW_PTYPEO(WHITE,GOLD),
	NEW_PTYPEO(WHITE,PAWN),
	NEW_PTYPEO(WHITE,LANCE),
	NEW_PTYPEO(WHITE,KNIGHT),
	NEW_PTYPEO(WHITE,SILVER),
	NEW_PTYPEO(WHITE,BISHOP),
	NEW_PTYPEO(WHITE,ROOK),
      }};
      NearKing24::relative_ptypeo_t NearKing24::identical_ptypeo = 
      {{
	PTYPEO_EMPTY,
	PTYPEO_EDGE,
	NEW_PTYPEO(WHITE,PPAWN),
	NEW_PTYPEO(WHITE,PLANCE),
	NEW_PTYPEO(WHITE,PKNIGHT),
	NEW_PTYPEO(WHITE,PSILVER),
	NEW_PTYPEO(WHITE,PBISHOP),
	NEW_PTYPEO(WHITE,PROOK),
	NEW_PTYPEO(WHITE,KING),
	NEW_PTYPEO(WHITE,GOLD),
	NEW_PTYPEO(WHITE,PAWN),
	NEW_PTYPEO(WHITE,LANCE),
	NEW_PTYPEO(WHITE,KNIGHT),
	NEW_PTYPEO(WHITE,SILVER),
	NEW_PTYPEO(WHITE,BISHOP),
	NEW_PTYPEO(WHITE,ROOK),

	PTYPEO_EMPTY,
	PTYPEO_EDGE,
	NEW_PTYPEO(BLACK,PPAWN),
	NEW_PTYPEO(BLACK,PLANCE),
	NEW_PTYPEO(BLACK,PKNIGHT),
	NEW_PTYPEO(BLACK,PSILVER),
	NEW_PTYPEO(BLACK,PBISHOP),
	NEW_PTYPEO(BLACK,PROOK),
	NEW_PTYPEO(BLACK,KING),
	NEW_PTYPEO(BLACK,GOLD),
	NEW_PTYPEO(BLACK,PAWN),
	NEW_PTYPEO(BLACK,LANCE),
	NEW_PTYPEO(BLACK,KNIGHT),
	NEW_PTYPEO(BLACK,SILVER),
	NEW_PTYPEO(BLACK,BISHOP),
	NEW_PTYPEO(BLACK,ROOK),
      }};
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

void osl::checkmate::h_estimator::
NearKing24::init(const char *proof_weights_filename, 
		 const char *disproof_weights_filename)
{
  load(proof_weights_filename, proof_weights, proof_intercept);
  load(disproof_weights_filename, disproof_weights, disproof_intercept);
}

void osl::checkmate::h_estimator::
NearKing24::load(const char *filename, weights_t& w,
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
NearKing24::makeFixedIndex(Player attacker, const NumEffectState& state,
			   fixed_instance_t& array)
{
  // NearKing24Squared の重みを (a,b) = (b,a) にするまでは順番に注意
  assert(array.empty());
  const int ATTACK_STAND_INDEX = seed_t::ATTACK_STAND_INDEX;
  const int DEFENSE_STAND_INDEX = seed_t::DEFENSE_STAND_INDEX;
  const int EFFECT_INDEX = seed_t::EFFECT_INDEX;
  const int MATERIAL_INDEX = seed_t::MATERIAL_INDEX;
  const int KING_INDEX = seed_t::KING_INDEX;

  const Player defender = alt(attacker);

  // castle + effect
  const Position king_position = state.getKingPosition(defender);
  const EffectKing24::index2offset_t& index2offset 
    = (defender == BLACK)
    ? EffectKing24::black_index2offset
    : EffectKing24::white_index2offset;
  const relative_ptypeo_t& relative_ptypeo
    = (defender == BLACK) ? identical_ptypeo : reverse_ptypeo;

  for (unsigned int index=0; index<index2offset.capacity(); ++index)
  {
    const Offset offset = index2offset[index];
    const Position target = king_position + offset;
    assert((0 <= index) && (index <= 24));
    if (isOnBoard(target))
    {
      const Piece piece = state.getPieceAt(target);
      const PtypeO ptypeo
	= relative_ptypeo[getPtypeO(piece)-PTYPEO_MIN];

      const int castle_index = (ptypeo - PTYPEO_MIN) + index*PTYPEO_SIZE;
      assert(castle_index < EFFECT_INDEX);

      array.push_back(SparseElement(castle_index, 1));

      // effect
      if (const int attack_count 
	  = state.countEffect2(attacker, target))
      {
	array.push_back(SparseElement(EFFECT_INDEX+index, attack_count));
      }
    }
    else
    {
      // castle
      const int castle_index = (PTYPEO_EDGE - PTYPEO_MIN) + index*PTYPEO_SIZE;
      assert(castle_index < EFFECT_INDEX);

      array.push_back(SparseElement(castle_index, 1));
      // effect .. empty
    }
  }

  // king position
  const Position relative_king_position = positionForBlack(king_position, defender);
  const int x = getX(relative_king_position);
  const int y = getY(relative_king_position);
  const int king_index = KING_INDEX + (x-1)*9+y-1;
  array.push_back(SparseElement(king_index, 1));

  // stand
  static const CArray<Ptype,7> order = {{
    PAWN, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK, 
  }};
  for (unsigned int i=0; i<order.capacity(); ++i)
  {
    const Ptype ptype = order[i];
    if (const int attack_count = state.countPiecesOnStand(attacker, ptype))
    {
      const int index = ATTACK_STAND_INDEX + i;
      array.push_back(SparseElement(index, attack_count));
    }
    if (const int defense_count = state.countPiecesOnStand(defender, ptype))
    {
      const int index = DEFENSE_STAND_INDEX + i;
      array.push_back(SparseElement(index, defense_count));
    }
  }

  // material_balance
  const PieceEval eval(state);
  const int material_balance
    = (defender == BLACK) ? -eval.getVal() : eval.getVal();
  if (material_balance)
    array.push_back(SparseElement(MATERIAL_INDEX, material_balance));
}

void osl::checkmate::h_estimator::
NearKing24::estimate(Player attacker, const NumEffectState& state, 
		     unsigned int& proof_number, unsigned int& disproof_number)
{
  const int ATTACK_STAND_INDEX = seed_t::ATTACK_STAND_INDEX;
  const int DEFENSE_STAND_INDEX = seed_t::DEFENSE_STAND_INDEX;
  const int EFFECT_INDEX = seed_t::EFFECT_INDEX;
  const int MATERIAL_INDEX = seed_t::MATERIAL_INDEX;
  const int KING_INDEX = seed_t::KING_INDEX;

  const Player defender = alt(attacker);
  double proof = proof_intercept;
  double disproof = disproof_intercept;

  // material_balance
  const PieceEval eval(state);
  const int material_balance
    = (defender == BLACK) ? -eval.getVal() : eval.getVal();
  proof    += material_balance * proof_weights[MATERIAL_INDEX];
  disproof += material_balance * disproof_weights[MATERIAL_INDEX];

  // stand
  static const CArray<Ptype,7> order = {{
    PAWN, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK, 
  }};
  for (unsigned int i=0; i<order.capacity(); ++i)
  {
    const Ptype ptype = order[i];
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

  // king position
  const Position king_position = state.getKingPosition(defender);
  const Position relative_king_position = positionForBlack(king_position, defender);
  const int x = getX(relative_king_position);
  const int y = getY(relative_king_position);
  const int king_index = KING_INDEX + (x-1)*9+y-1;
  proof += proof_weights[king_index];
  disproof += disproof_weights[king_index];

  // castle + effect
  const EffectKing24::index2offset_t& index2offset 
    = (defender == BLACK)
    ? EffectKing24::black_index2offset
    : EffectKing24::white_index2offset;
  const relative_ptypeo_t& relative_ptypeo
    = (defender == BLACK) ? identical_ptypeo : reverse_ptypeo;

  for (unsigned int index=0; index<index2offset.capacity(); ++index)
  {
    const Offset offset = index2offset[index];
    const Position target = king_position + offset;
    assert((0 <= index) && (index <= 24));
    if (isOnBoard(target))
    {
      const Piece piece = state.getPieceAt(target);
      const PtypeO ptypeo
	= relative_ptypeo[getPtypeO(piece)-PTYPEO_MIN];

      const int castle_index = (ptypeo - PTYPEO_MIN) + index*PTYPEO_SIZE;
      assert(castle_index < EFFECT_INDEX);

      proof    += proof_weights[castle_index];
      disproof += disproof_weights[castle_index];

      // effect
      if (const int attack_count 
	  = state.countEffect2(attacker, target))
      {
	proof    += attack_count * proof_weights   [EFFECT_INDEX+index];
	disproof += attack_count * disproof_weights[EFFECT_INDEX+index];
      }
    }
    else
    {
      // castle
      const int castle_index = (PTYPEO_EDGE - PTYPEO_MIN) + index*PTYPEO_SIZE;
      assert(castle_index < EFFECT_INDEX);

      proof    += proof_weights[castle_index];
      disproof += disproof_weights[castle_index];
      // effect .. empty
    }
  }

  proof_number = saturate(proof);
  disproof_number = saturate(disproof);
}

void osl::checkmate::h_estimator::
NearKing24::estimate(Player attacker, NumEffectState& state, Move move, 
		     unsigned int& proof_number, unsigned int& disproof_number)
{
  CallEstimate<NearKing24> helper = 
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
