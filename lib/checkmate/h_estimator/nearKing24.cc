/* nearKing24.cc
 */
#include "osl/checkmate/h_estimator/nearKing24.h"
#include <iostream>
#include <fstream>

using osl::stat::SparseElement;
using osl::stat::SparseInstance;

BOOST_STATIC_ASSERT((osl::checkmate::h_estimator::NearKing24::MAX_INDEX
		     == 24*osl::PTYPEO_SIZE + 24 + 81 + 7*2 +1));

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

struct NearKing24Estimator
{
  /** 攻撃側の move に対する proof_number と disproof_number を予想する */
  static void attackH(Player attacker, SimpleState& state, Move move, 
		      unsigned int& proof_number, unsigned int& disproof_number)
  {
    proof_number = 1;
    disproof_number = 1;
    // estimate(attacker, state, move, proof_number, disproof_number);
  }
      
  /** 防御側の move に対する proof_number と disproof_number を予想する */
  static void defenseH(Player attacker, SimpleState& state, Move move, 
		       unsigned int& proof_number, unsigned int& disproof_number)
  {
    estimate(attacker, state, move, proof_number, disproof_number);
  }
  static CArray<double,NearKing24::MAX_INDEX> weights;
  static void estimate(Player attacker, SimpleState& state, Move move, 
		       unsigned int& proof_number, unsigned int& disproof_number)
  {
    DoUndoMoveLock lock(state, move);
    NearKing24 castle(state, alt(attacker));
    NearKing24::instance_t a = castle.make_instance();
    const double value = NearKing24::dot_product(a, &weights[0]);
    mapping.mapTo(value, proof_number, disproof_number);
  }

  static void init(const char *weights_filename, const char *mapping_filename)
  {
    std::ifstream is(weights_filename);
    assert(is);
    for (int i=0; i<NearKing24::MAX_INDEX; ++i)
    {
      is >> weights[i];
    }
    assert(is);
    mapping.load(mapping_filename);
  }
};
CArray<double,NearKing24::MAX_INDEX> NearKing24Estimator::weights;
ValueMapping NearKing24Estimator::mapping;
#endif

void osl::checkmate::h_estimator::
NearKing24::init(const NumEffectState& state, const Player defender)
{
  this->defender = defender;
  PieceEval eval(state);
  material_balance = eval.getVal();
  if (defender == BLACK)
    material_balance = -material_balance;
  set_stands(state);
  set_castle(state);
}

void osl::checkmate::h_estimator::
NearKing24::set_stands(const NumEffectState& state)
{
  // TODO: ここは countOffBoard を使えば高速化可能
  const Player attacker = alt(defender);
  attack_stand  = PieceStand();
  defense_stand = PieceStand();
  for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    attack_stand.add(ptype, state.countOffBoard(attacker, ptype));
    defense_stand.add(ptype, state.countOffBoard(defender, ptype));
  }
}
      
void osl::checkmate::h_estimator::
NearKing24::set_castle(const NumEffectState& state)
{
  const Position pos = state.getKingPosition(defender);
  king_position = positionForBlack(pos, defender);
	
  set_location(state,  2, 2);
  set_location(state,  1, 2);
  set_location(state,  0, 2);
  set_location(state, -1, 2);
  set_location(state, -2, 2);
  set_location(state,  2, 1);
  set_location(state,  1, 1);
  set_location(state,  0, 1);
  set_location(state, -1, 1);
  set_location(state, -2, 1);
  set_location(state,  2, 0);
  set_location(state,  1, 0);
  set_location(state, -1, 0);
  set_location(state, -2, 0);
  set_location(state,  2,-1);
  set_location(state,  1,-1);
  set_location(state,  0,-1);
  set_location(state, -1,-1);
  set_location(state, -2,-1);
  set_location(state,  2,-2);
  set_location(state,  1,-2);
  set_location(state,  0,-2);
  set_location(state, -1,-2);
  set_location(state, -2,-2);
}

void osl::checkmate::h_estimator::
NearKing24::set_location(const NumEffectState& state, int dx, int dy)
{
  const Offset offset = newOffset(dx, dy);
  const Position target = king_position + offset;
  const int index = offset2index(offset);
	
  if (isOnBoard(target))
  {
    const Position real_target = positionForBlack(target, defender);
    castle[index] = 
      relative_ptypeo(getPtypeO(state.getPieceAt(real_target)));
    attack_effect[index] = state.countEffect2(alt(defender), real_target);
  }
  else
  {
    castle[index] = PTYPEO_EDGE;
    attack_effect[index] = 0;
  }
}

int osl::checkmate::h_estimator::
NearKing24::offset2index(Offset offset)
{
  switch (offset) {
  case NEW_OFFSET(-2, 2): return  0;
  case NEW_OFFSET(-1, 2): return  1;
  case NEW_OFFSET( 0, 2): return  2;
  case NEW_OFFSET( 1, 2): return  3;
  case NEW_OFFSET( 2, 2): return  4;

  case NEW_OFFSET(-2, 1): return  5;
  case NEW_OFFSET(-1, 1): return  6;
  case NEW_OFFSET( 0, 1): return  7;
  case NEW_OFFSET( 1, 1): return  8;
  case NEW_OFFSET( 2, 1): return  9;

  case NEW_OFFSET(-2, 0): return 10;
  case NEW_OFFSET(-1, 0): return 11;
  case NEW_OFFSET( 1, 0): return 12;
  case NEW_OFFSET( 2, 0): return 13;

  case NEW_OFFSET(-2,-1): return 14;
  case NEW_OFFSET(-1,-1): return 15;
  case NEW_OFFSET(-0,-1): return 16;
  case NEW_OFFSET( 1,-1): return 17;
  case NEW_OFFSET( 2,-1): return 18;

  case NEW_OFFSET(-2,-2): return 19;
  case NEW_OFFSET(-1,-2): return 20;
  case NEW_OFFSET(-0,-2): return 21;
  case NEW_OFFSET( 1,-2): return 22;
  case NEW_OFFSET( 2,-2): return 23;

  default: assert(0);
  }
  return 0;
}
void osl::checkmate::h_estimator::
NearKing24::print_stand(std::ostream& os, PieceStand stand)
{
  // TODO: PieceStand::order の順番に並べる
  os << stand.get(PAWN) << " ";
  os << stand.get(LANCE) << " ";
  os << stand.get(KNIGHT) << " ";
  os << stand.get(SILVER) << " ";
  os << stand.get(GOLD) << " ";
  os << stand.get(BISHOP) << " ";
  os << stand.get(ROOK) << " ";
}
void osl::checkmate::h_estimator::
NearKing24::input_stand(std::istream& is, PieceStand& stand)
{
  int val;
  stand  = PieceStand();
  if (is >> val) stand.add(PAWN, val);
  if (is >> val) stand.add(LANCE, val);
  if (is >> val) stand.add(KNIGHT, val);
  if (is >> val) stand.add(SILVER, val);
  if (is >> val) stand.add(GOLD, val);
  if (is >> val) stand.add(BISHOP, val);
  if (is >> val) stand.add(ROOK, val);
}

const osl::stat::SparseInstance osl::checkmate::h_estimator::
NearKing24::make_instance() const
{
  SparseInstance result;
  for (int i=0; i<24; ++i)
  {
    const PtypeO ptypeo = castle[i];
    const int castle_index = (ptypeo - PTYPEO_MIN) + i*PTYPEO_SIZE;
    assert(castle_index < NearKing24::EFFECT_INDEX);
    result.push_back(SparseElement(castle_index, 1));
    const int effect_index = NearKing24::EFFECT_INDEX + i;
    assert(effect_index < NearKing24::KING_INDEX);
    result.push_back(SparseElement(effect_index, attack_effect[i]));
  }
  const int x = getX(king_position);
  const int y = getY(king_position);
  result.push_back(SparseElement(KING_INDEX + (x-1)*9+y-1, 1));

  static const CArray<Ptype,7> order = {{
    PAWN, LANCE, KNIGHT, SILVER, GOLD, BISHOP, ROOK, 
  }};
  for (int i=0; i<7; ++i)
  {
    const Ptype ptype = order[i];
    const int attack_count = attack_stand.get(ptype);
    if (attack_count)
      result.push_back(SparseElement(ATTACK_STAND_INDEX + i, attack_count));
    const int defense_count = attack_stand.get(ptype);
    if (defense_count)
      result.push_back(SparseElement(ATTACK_STAND_INDEX + i, defense_count));
  }
  result.push_back(SparseElement(MATERIAL_INDEX, material_balance));
  return result;
}

const osl::stat::SparseInstance
osl::checkmate::h_estimator::
NearKing24::make_instance2(const stat::SparseInstance& a)
{
  SparseInstance result;
  for (SparseInstance::const_iterator p=a.begin(); p!=a.end(); ++p)
  {
    for (SparseInstance::const_iterator q=p; q!=a.end(); ++q)
    {
      const int index = p->index*MAX_INDEX + q->index;
      const int value = (p==q) ? p->value : p->value*q->value;
      result.push_back(SparseElement(index, value));
    }
  }
  return result;
}

std::ostream& 
osl::checkmate::h_estimator::operator<<(std::ostream& os, const NearKing24& n)
{
  n.print_stand(os, n.attack_stand);
  os << "\t";
  n.print_stand(os, n.defense_stand);
  os << "\t";
  os << getX(n.king_position) << getY(n.king_position) << "  ";
  for (int i=0; i<24; ++i) 
  {
    os << (int)n.castle[i] << " " << (int)n.attack_effect[i] << "  ";
  }
  os << n.material_balance << " ";
  return os;
}

std::istream& 
osl::checkmate::h_estimator::operator>>(std::istream& is, NearKing24& n)
{
  n.input_stand(is, n.attack_stand);
  n.input_stand(is, n.defense_stand);
  int xy;
  is >> xy;
  n.king_position = newPosition(xy/10,xy%10);
  for (int i=0; i<24; ++i) 
  {
    int ptypeo, effect;
    is >> ptypeo >> effect;
    n.castle[i] = static_cast<PtypeO>(ptypeo);
    n.attack_effect[i] = effect;
  }
  is >> n.material_balance;
  return is;
}

/* ------------------------------------------------------------------------- */

namespace osl
{
  namespace checkmate
  {
    namespace h_estimator
    {
      CArray<double,NearKing24Estimator2::wlength> NearKing24Estimator2::proof_weights;
      CArray<double,NearKing24Estimator2::wlength> NearKing24Estimator2::disproof_weights;
      double NearKing24Estimator2::proof_intercept = 0.0;
      double NearKing24Estimator2::disproof_intercept = 0.0;
    } // namespace h_estimator
  } // namespace checkmate
} // namespace osl

void osl::checkmate::h_estimator::
NearKing24Estimator2::init(const char *proof_weights_filename, 
			   const char *disproof_weights_filename)
{
  load(proof_weights_filename, proof_weights, proof_intercept);
  load(disproof_weights_filename, disproof_weights, disproof_intercept);
}

void osl::checkmate::h_estimator::
NearKing24Estimator2::load(const char *filename, weights_t& w,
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
NearKing24Estimator2::estimate(Player attacker, NumEffectState& state, Move move, 
			       unsigned int& proof_number, unsigned int& disproof_number)
{
  DoUndoMoveLock lock(state, move);
  NearKing24 castle(state, alt(attacker));
  const SparseInstance a = castle.make_instance();
  const SparseInstance a2 = castle.make_instance2(a);

  // direct mapping
  proof_number = saturate(a2.dot_product(&proof_weights[0])
			  + proof_intercept);
  disproof_number = saturate(a2.dot_product(&disproof_weights[0])
			     + disproof_intercept);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
