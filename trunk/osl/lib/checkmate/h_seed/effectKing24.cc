#include "osl/trace.h"
OSL_TRACE;

/* effectKing24.cc
 */
#include "osl/checkmate/h_seed/effectKing24.h"
#include "osl/stat/sparseInstance.h"
#include "osl/pieceStandIO.h"
#include <iostream>
#include <fstream>

using osl::stat::SparseElement;
using osl::stat::SparseInstance;

BOOST_STATIC_ASSERT((osl::checkmate::h_seed::EffectKing24::MAX_INDEX
		     == 24 + 24*2 + 7*2));

void osl::checkmate::h_seed::
EffectKing24::init(const NumEffectState& state, const Player defender)
{
  this->defender = defender;
  set_stands(state);
  set_castle(state);
}

void osl::checkmate::h_seed::
EffectKing24::set_stands(const NumEffectState& state)
{
  const Player attacker = alt(defender);
  attack_stand  = PieceStand();
  defense_stand = PieceStand();
  for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    attack_stand.add(ptype, state.countPiecesOnStand(attacker, ptype));
    defense_stand.add(ptype, state.countPiecesOnStand(defender, ptype));
  }
}
      
void osl::checkmate::h_seed::
EffectKing24::set_castle(const NumEffectState& state)
{
  const Position raw_position = state.getKingPosition(defender);
  const Position king_position = positionForBlack(raw_position, defender);

  for (int y=2; y>=-2; --y)
  {
    for (int x=2; x>=-2; --x)
    {
      if ((y==0) && (x == 0))
	continue;
      set_location(state,  king_position, newOffset(x, y));
    }
  }
}

void osl::checkmate::h_seed::
EffectKing24::set_location(const NumEffectState& state, 
			   Position target, Offset offset)
{
  target += offset;
  const int index = offset2index(offset);
  if (isOnBoard(target))
  {
    const Position real_target = positionForBlack(target, defender);
    const Piece piece = state.getPieceAt(real_target);
    castle[index] = (isPiece(piece) && (getOwner(piece) == defender)) ? 1 : 0;
    attack_effect[index] = state.countEffect(alt(defender), real_target);
    defense_effect[index] = state.countEffect(defender, real_target);
  }
  else
  {
    castle[index] = 1;
    attack_effect[index] = 0;
    defense_effect[index] = 0;
  }
}

int osl::checkmate::h_seed::
EffectKing24::offset2index(Offset offset)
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

const osl::stat::SparseInstance osl::checkmate::h_seed::
EffectKing24::makeInstance() const
{
  SparseInstance result;
  for (int i=0; i<24; ++i)
  {
    if (castle[i])
      result.push_back(SparseElement(i, 1));
    if (attack_effect[i])
      result.push_back(SparseElement(ATTACK_EFFECT_INDEX+i, attack_effect[i]));
    if (defense_effect[i])
      result.push_back(SparseElement(DEFENSE_EFFECT_INDEX+i, defense_effect[i]));
  }
  for (unsigned int i=0; i<PieceStand::order.capacity(); ++i)
  {
    const Ptype ptype = PieceStand::order[i];
    const int attack_count = attack_stand.get(ptype);
    if (attack_count)
      result.push_back(SparseElement(ATTACK_STAND_INDEX + i, attack_count));
    const int defense_count = defense_stand.get(ptype);
    if (defense_count)
      result.push_back(SparseElement(DEFENSE_STAND_INDEX + i, defense_count));
  }
  return result;
}

const char * osl::checkmate::h_seed::
EffectKing24::name() const
{
  return "e";
}

int osl::checkmate::h_seed::
EffectKing24::maxIndex() const
{
  return MAX_INDEX;
}

void osl::checkmate::h_seed::
EffectKing24::save(std::ostream& os) const
{
  PieceStandIO::writeNumbers(os, attack_stand);
  os << "\t";
  PieceStandIO::writeNumbers(os, defense_stand);
  os << "\t";
  for (int i=0; i<24; ++i) 
  {
    os << (int)castle[i] 
       << " " << (int)attack_effect[i]
       << " " << (int)defense_effect[i] << "  ";
  }
}

void osl::checkmate::h_seed::
EffectKing24::load(std::istream& is)
{
  PieceStandIO::readNumbers(is, attack_stand);
  PieceStandIO::readNumbers(is, defense_stand);
  for (int i=0; i<24; ++i) 
  {
    int c, a, d;
    is >> c >> a >> d;
    castle[i] = c;
    attack_effect[i] = a;
    defense_effect[i] = d;
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
