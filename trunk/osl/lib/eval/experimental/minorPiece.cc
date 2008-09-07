#include "osl/eval/experimental/minorPiece.h"

template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDrop<Opening>::attack_table;
template <bool Opening>
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDrop<Opening>::defense_table;

template <bool Opening>
void osl::eval::experimental::PawnDrop<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    attack_table[i] = weights.value(i);
    defense_table[i] = weights.value(i+ONE_DIM);
  }
}

template <bool Opening>
int osl::eval::experimental::PawnDrop<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  for (int x = 1; x <= 9; ++x)
  {
    if (!state.isPawnMaskSet<BLACK>(x))
    {
      result += attack_table[std::abs(x - black_king.x())];
      result += defense_table[std::abs(x - white_king.x())];
    }
    if (!state.isPawnMaskSet<WHITE>(x))
    {
      result -= attack_table[std::abs(x - white_king.x())];
      result -= defense_table[std::abs(x - black_king.x())];
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::PawnDrop<Opening>::evalWithUpdate(
  const NumEffectState &state, Move moved,
  int last_value)
{
  if (moved.ptype() == KING)
  {
    return eval(state);
  }

  int result = last_value;
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  if (moved.isDrop() && moved.ptype() == PAWN)
  {
    if (moved.player() == BLACK)
    {
      result -= attack_table[std::abs(moved.to().x() - black_king.x())];
      result -= defense_table[std::abs(moved.to().x() - white_king.x())];
    }
    else
    {
      result += attack_table[std::abs(moved.to().x() - white_king.x())];
      result += defense_table[std::abs(moved.to().x() - black_king.x())];
    }
  }

  if (moved.isPromote() && moved.ptype() == PPAWN)
  {
    if (moved.player() == BLACK)
    {
      result += attack_table[std::abs(moved.to().x() - black_king.x())];
      result += defense_table[std::abs(moved.to().x() - white_king.x())];
    }
    else
    {
      result -= attack_table[std::abs(moved.to().x() - white_king.x())];
      result -= defense_table[std::abs(moved.to().x() - black_king.x())];
    }
  }

  Ptype captured = moved.capturePtype();
  if (captured == PAWN)
  {
    if (moved.player() == BLACK)
    {
      result -= attack_table[std::abs(moved.to().x() - white_king.x())];
      result -= defense_table[std::abs(moved.to().x() - black_king.x())];
    }
    else
    {
      return eval(state);
      result += attack_table[std::abs(moved.to().x() - black_king.x())];
      result += defense_table[std::abs(moved.to().x() - white_king.x())];
    }
  }
  return result;
}



template <bool Opening>
int osl::eval::experimental::NoPawnOnStand<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
NoPawnOnStand<Opening>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}

template <bool Opening>
int osl::eval::experimental::NoPawnOnStand<Opening>::eval(
  const NumEffectState &state, int black_pawn_count)
{
  if (black_pawn_count > 9 && !state.hasPieceOnStand<WHITE, PAWN>())
    return -weight;
  else if (black_pawn_count < 9 && !state.hasPieceOnStand<BLACK, PAWN>())
    return weight;

  return 0;
}


template <bool Opening>
osl::misc::CArray<int, 9> osl::eval::experimental::PawnAdvance<Opening>::table;

template <bool Opening>
bool osl::eval::experimental::
PawnAdvance<Opening>::cantAdvance(const NumEffectState &state,
				  const PtypeO ptypeO,
				  const Position position)
{
  assert(getPtype(ptypeO) == PAWN);
  return state.getPieceAt(Board_Table.nextPosition(getOwner(ptypeO),
						   position,
						   U)).isOnBoardByOwner(getOwner(ptypeO));
}


template <bool Opening>
void osl::eval::experimental::
PawnAdvance<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i) {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::PawnAdvance<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<PAWN>::indexMin;
       i < PtypeTraits<PAWN>::indexLimit; ++i)
  {
    const Piece pawn = state.getPieceOf(i);
    if (pawn.isOnBoard() && !pawn.isPromoted() &&
	cantAdvance(state, pawn))
    {
      if (pawn.owner() == BLACK)
	result += table[index(pawn.owner(), pawn.position())];
      else
	result -= table[index(pawn.owner(), pawn.position())];
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
PawnAdvance<Opening>::evalWithUpdate(const osl::state::NumEffectState &state,
				     osl::Move moved, int last_value)
{
  if (moved.ptype() == PAWN)
  {
    if (cantAdvance(state, moved.ptypeO(), moved.to()))
    {
      return last_value + table[index(moved.player(), moved.to())] *
	(moved.player() == BLACK ? 1 : -1);
    }
  }
  int result = last_value;
  Ptype captured = moved.capturePtype();
  if (captured == PAWN)
  {
    if (cantAdvance(state, moved.capturePtypeO(), moved.to()))
      result += table[index(alt(moved.player()), moved.to())] *
		      (moved.player() == BLACK ? 1 : -1);
  }
  else if (captured != PTYPE_EMPTY)
  {
    const Piece piece = state.getPieceAt(
      Board_Table.nextPosition(alt(moved.player()), moved.to(), D));
    if (piece.isOnBoardByOwner(alt(moved.player())) &&
	piece.ptype() == PAWN)
      result += table[index(piece.owner(), piece.position())] *
	(moved.player() == BLACK ? 1 : -1);
  }
  if (!moved.isDrop())
  {
    const Piece piece = state.getPieceAt(
      Board_Table.nextPosition(moved.player(), moved.from(), D));
    if (piece.isOnBoardByOwner(moved.player()) &&
	piece.ptype() == PAWN)
      result -= table[index(piece.owner(), piece.position())] *
	(moved.player() == BLACK ? 1 : -1);
  }
  {
    const Piece piece = state.getPieceAt(
      Board_Table.nextPosition(moved.player(), moved.to(), D));
    if (piece.isOnBoardByOwner(moved.player()) &&
	piece.ptype() == PAWN)
      result += table[index(piece.owner(), piece.position())] *
	(moved.player() == BLACK ? 1 : -1);
  }
  return result;
}


template <bool Opening>
osl::misc::CArray<int, 9> osl::eval::experimental::SilverRetreat<Opening>::table;

template <bool Opening>
bool osl::eval::experimental::
SilverRetreat<Opening>::canRetreat(const osl::state::NumEffectState &state,
				   const osl::Piece silver)
{
  if (!silver.isOnBoard() || silver.isPromoted())
    return true;

  if ((silver.owner() == BLACK && silver.position().y() != 9) ||
      (silver.owner() == WHITE && silver.position().y() != 1))
  {
    Position dl = Board_Table.nextPosition(silver.owner(),
					   silver.position(), DL);
    Piece pdl = state.getPieceAt(dl);
    if (pdl.isEdge() ||
	pdl.isOnBoardByOwner(silver.owner()) ||
	state.hasEffectBy(alt(silver.owner()), dl))
    {
      Position dr = Board_Table.nextPosition(silver.owner(),
					     silver.position(), DR);
      Piece pdr = state.getPieceAt(dr);
      if (pdr.isEdge() ||
	  pdr.isOnBoardByOwner(silver.owner()) ||
	  state.hasEffectBy(alt(silver.owner()), dr))
      {
	return false;
      }
    }    
  }
  return true;
}

template <bool Opening>
void osl::eval::experimental::
SilverRetreat<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i) {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::SilverRetreat<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<SILVER>::indexMin;
       i < PtypeTraits<SILVER>::indexLimit; ++i)
  {
    const Piece silver = state.getPieceOf(i);
    if (!canRetreat(state, silver))
    {
      if (silver.owner() == BLACK)
	result += table[index(silver.owner(), silver.position())];
      else
	result -= table[index(silver.owner(), silver.position())];
    }
  }
  return result;
}

template <bool Opening>
osl::misc::CArray<int, 9> osl::eval::experimental::GoldRetreat<Opening>::table;

template <bool Opening>
bool osl::eval::experimental::
GoldRetreat<Opening>::canRetreat(const osl::state::NumEffectState &state,
				 const osl::Piece gold)
{
  if (!gold.isOnBoard())
    return true;

  if ((gold.owner() == BLACK && gold.position().y() != 9) ||
      (gold.owner() == WHITE && gold.position().y() != 1))
  {
    Position d = Board_Table.nextPosition(gold.owner(),
					  gold.position(), D);
    if ((state.getPieceAt(d).isOnBoardByOwner(gold.owner()) ||
	 state.hasEffectBy(alt(gold.owner()), d)))
    {
      return false;
    }
  }
  return true;
}

template <bool Opening>
void osl::eval::experimental::
GoldRetreat<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i) {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::GoldRetreat<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<GOLD>::indexMin;
       i < PtypeTraits<GOLD>::indexLimit; ++i)
  {
    const Piece gold = state.getPieceOf(i);
    if (!canRetreat(state, gold))
    {
      if (gold.owner() == BLACK)
	result += table[index(gold.owner(), gold.position())];
      else
	result -= table[index(gold.owner(), gold.position())];
    }
  }
  return result;
}

template <bool Opening>
osl::misc::CArray<int, 9> osl::eval::experimental::KnightAdvance<Opening>::table;

template <bool Opening>
bool osl::eval::experimental::
KnightAdvance<Opening>::cantAdvance(const osl::state::NumEffectState &state,
				    const osl::Piece knight)
{
  // knight が敵陣一段目にいないと仮定
  // もしいる場合はPosition(1,1)のUURが駒台に衝突
  const Position uul = Board_Table.nextPosition(knight.owner(),
						knight.position(),
						UUL);
  const Piece puul = state.getPieceAt(uul);
  if (puul.isEdge() || puul.isOnBoardByOwner(knight.owner()))
  {
    const Position uur = Board_Table.nextPosition(knight.owner(),
						knight.position(),
						UUR);
    const Piece puur = state.getPieceAt(uur);
    if (puur.isEdge() || puur.isOnBoardByOwner(knight.owner()))
      return true;
  }
  return false;
}

template <bool Opening>
void osl::eval::experimental::
KnightAdvance<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i) {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::KnightAdvance<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<KNIGHT>::indexMin;
       i < PtypeTraits<KNIGHT>::indexLimit; ++i)
  {
    const Piece knight = state.getPieceOf(i);
    if (knight.isOnBoard() && !knight.isPromoted() &&
	cantAdvance(state, knight))
    {
      if (knight.owner() == BLACK)
	result += table[index(knight.owner(), knight.position())];
      else
	result -= table[index(knight.owner(), knight.position())];
    }
  }
  return result;
}


template <bool Opening>
int osl::eval::experimental::AllGold<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
AllGold<Opening>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}

template <bool Opening>
int osl::eval::experimental::AllGold<Opening>::eval(int black_major_count)
{
  if (black_major_count == 4)
    return weight;
  else if (black_major_count == 0)
    return -weight;

  return 0;
}


namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class PawnDrop<true>;
      template class PawnDrop<false>;
      template class NoPawnOnStand<true>;
      template class NoPawnOnStand<false>;
      template class PawnAdvance<true>;
      template class PawnAdvance<false>;
      template class SilverRetreat<true>;
      template class SilverRetreat<false>;
      template class GoldRetreat<true>;
      template class GoldRetreat<false>;
      template class KnightAdvance<true>;
      template class KnightAdvance<false>;
      template class AllGold<true>;
      template class AllGold<false>;
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
