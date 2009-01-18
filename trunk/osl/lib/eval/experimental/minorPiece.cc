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

void osl::eval::experimental::PawnDropX::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::opening_x_table[i] = weights.value(i);
    PawnDropBoth::ending_x_table[i] = weights.value(i+ONE_DIM);
  }
}

osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDropBoth::attack_opening_table;
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDropBoth::attack_ending_table;
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDropBoth::defense_opening_table;
osl::misc::CArray<int, 9>
osl::eval::experimental::PawnDropBoth::defense_ending_table;
osl::misc::CArray<int, 81>
osl::eval::experimental::PawnDropBoth::attack_y_opening_table;
osl::misc::CArray<int, 81>
osl::eval::experimental::PawnDropBoth::attack_y_ending_table;
osl::misc::CArray<int, 81>
osl::eval::experimental::PawnDropBoth::defense_y_opening_table;
osl::misc::CArray<int, 81>
osl::eval::experimental::PawnDropBoth::defense_y_ending_table;
osl::misc::CArray<int, 90>
osl::eval::experimental::PawnDropBoth::opening_x_table;
osl::misc::CArray<int, 90>
osl::eval::experimental::PawnDropBoth::ending_x_table;
osl::misc::CArray<int, 18>
osl::eval::experimental::PawnDropBoth::opening_stand_table;
osl::misc::CArray<int, 18>
osl::eval::experimental::PawnDropBoth::ending_stand_table;
osl::misc::CArray<int, 90>
osl::eval::experimental::PawnDropBoth::opening_x_stand_table;
osl::misc::CArray<int, 90>
osl::eval::experimental::PawnDropBoth::ending_x_stand_table;
osl::misc::CArray<int, 162>
osl::eval::experimental::PawnDropBoth::opening_y_stand_table;
osl::misc::CArray<int, 162>
osl::eval::experimental::PawnDropBoth::ending_y_stand_table;

void osl::eval::experimental::PawnDropOpening::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::defense_opening_table[i] = weights.value(i);
    PawnDropBoth::attack_opening_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::PawnDropEnding::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::defense_ending_table[i] = weights.value(i);
    PawnDropBoth::attack_ending_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::PawnDropYOpening::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::attack_y_opening_table[i] = weights.value(i);
    PawnDropBoth::defense_y_opening_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::PawnDropYEnding::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::attack_y_ending_table[i] = weights.value(i);
    PawnDropBoth::defense_y_ending_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::PawnDropPawnStand::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::opening_stand_table[i] = weights.value(i);
    PawnDropBoth::ending_stand_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::PawnDropPawnStandX::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::opening_x_stand_table[i] = weights.value(i);
    PawnDropBoth::ending_x_stand_table[i] = weights.value(i + ONE_DIM);
  }
}
void osl::eval::experimental::PawnDropPawnStandY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    PawnDropBoth::opening_y_stand_table[i] = weights.value(i);
    PawnDropBoth::ending_y_stand_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::PawnDropBoth::eval(
  const NumEffectState &state)
{
  CArray<int, 2> result = {{0,0}};
  CArray<Position, 2> kings = {{state.getKingPosition<BLACK>(),
			       state.getKingPosition<WHITE>()}};
  CArray<Piece, 2> king_piece = {{state.getKingPiece<BLACK>(),
				  state.getKingPiece<WHITE>()}};
  CArray<bool, 2> has_pawn = {{state.hasPieceOnStand<PAWN>(BLACK),
			       state.hasPieceOnStand<PAWN>(WHITE)}};
  for (int x = 1; x <= 9; ++x)
  {
    if (!state.isPawnMaskSet<BLACK>(x))
    {
      const int attack_index_x =
	indexX<true>(king_piece[WHITE], x);
      const int defense_index_x =
	indexX<false>(king_piece[BLACK], x);
      result[0] += (attack_opening_table[index(kings[WHITE], x)] +
		    defense_opening_table[index(kings[BLACK], x)] +
		    attack_y_opening_table[indexY(king_piece[WHITE], x)] +
		    defense_y_opening_table[indexY(king_piece[BLACK], x)] +
		    opening_x_table[attack_index_x] +
		    opening_x_table[defense_index_x]);
      result[1] += (attack_ending_table[index(kings[WHITE], x)] +
		    defense_ending_table[index(kings[BLACK], x)] +
		    attack_y_ending_table[indexY(king_piece[WHITE], x)] +
		    defense_y_ending_table[indexY(king_piece[BLACK], x)] +
		    ending_x_table[attack_index_x] +
		    ending_x_table[defense_index_x]);
      if (has_pawn[BLACK])
      {
	result[0] += (opening_stand_table[index(kings[WHITE], x)] +
		      opening_stand_table[index(kings[BLACK], x) + 9] +
		      opening_x_stand_table[attack_index_x] +
		      opening_x_stand_table[defense_index_x] +
		      opening_y_stand_table[indexY(king_piece[WHITE], x)] +
		      opening_y_stand_table[indexY(king_piece[BLACK], x) + 81]);
	result[1] += (ending_stand_table[index(kings[WHITE], x)] +
		      ending_stand_table[index(kings[BLACK], x) + 9] +
		      ending_x_stand_table[attack_index_x] +
		      ending_x_stand_table[defense_index_x] +
		      ending_y_stand_table[indexY(king_piece[WHITE], x)] +
		      ending_y_stand_table[indexY(king_piece[BLACK], x) + 81]);
      }
    }
    if (!state.isPawnMaskSet<WHITE>(x))
    {
      const int attack_index_x =
	indexX<true>(king_piece[BLACK], x);
      const int defense_index_x =
	indexX<false>(king_piece[WHITE], x);
      result[0] -= (attack_opening_table[index(kings[BLACK], x)] +
		    defense_opening_table[index(kings[WHITE], x)] +
		    attack_y_opening_table[indexY(king_piece[BLACK], x)] +
		    defense_y_opening_table[indexY(king_piece[WHITE], x)] +
		    opening_x_table[attack_index_x] +
		    opening_x_table[defense_index_x]);
      result[1] -= (attack_ending_table[index(kings[BLACK], x)] +
		    defense_ending_table[index(kings[WHITE], x)] +
		    attack_y_ending_table[indexY(king_piece[BLACK], x)] +
		    defense_y_ending_table[indexY(king_piece[WHITE], x)] +
		    ending_x_table[attack_index_x] +
		    ending_x_table[defense_index_x]);
      if (has_pawn[WHITE])
      {
	result[0] -= (opening_stand_table[index(kings[BLACK], x)] +
		      opening_stand_table[index(kings[WHITE], x) + 9] +
		      opening_x_stand_table[attack_index_x] +
		      opening_x_stand_table[defense_index_x] +
		      opening_y_stand_table[indexY(king_piece[BLACK], x)] +
		      opening_y_stand_table[indexY(king_piece[WHITE], x) + 81]);
	result[1] -= (ending_stand_table[index(kings[BLACK], x)] +
		      ending_stand_table[index(kings[WHITE], x) + 9] +
		      ending_x_stand_table[attack_index_x] +
		      ending_x_stand_table[defense_index_x] +
		      ending_y_stand_table[indexY(king_piece[BLACK], x)] +
		      ending_y_stand_table[indexY(king_piece[WHITE], x) + 81]);
      }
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

inline
bool osl::eval::experimental::
SilverRetreatBase::canRetreat(const osl::state::NumEffectState &state,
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
const osl::CArray<int,2> osl::eval::experimental::SilverRetreatBoth::
eval(const NumEffectState &state)
{
  const table_t& table_o = SilverRetreat<true>::table;
  const table_t& table_e = SilverRetreat<false>::table;
  CArray<int,2> result = {{0,0}};
  for (int i = PtypeTraits<SILVER>::indexMin;
       i < PtypeTraits<SILVER>::indexLimit; ++i)
  {
    const Piece silver = state.getPieceOf(i);
    if (!canRetreat(state, silver))
    {
      if (silver.owner() == BLACK) 
      {
	result[0] += table_o[index(silver.owner(), silver.position())];
	result[1] += table_e[index(silver.owner(), silver.position())];
      }
      else 
      {
	result[0] -= table_o[index(silver.owner(), silver.position())];
	result[1] -= table_e[index(silver.owner(), silver.position())];
      }
    }
  }
  return result;
}


template <bool Opening>
osl::misc::CArray<int, 9> osl::eval::experimental::GoldRetreat<Opening>::table;

inline
bool osl::eval::experimental::
GoldRetreatBase::canRetreat(const osl::state::NumEffectState &state,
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

const osl::CArray<int,2> osl::eval::experimental::GoldRetreatBoth::eval(const NumEffectState &state)
{
  const table_t& table_o = GoldRetreat<true>::table;
  const table_t& table_e = GoldRetreat<false>::table;
  CArray<int,2> result = {{0,0}};
  for (int i = PtypeTraits<GOLD>::indexMin;
       i < PtypeTraits<GOLD>::indexLimit; ++i)
  {
    const Piece gold = state.getPieceOf(i);
    if (!canRetreat(state, gold))
    {
      if (gold.owner() == BLACK) 
      {
	result[0] += table_o[index(gold.owner(), gold.position())];
	result[1] += table_e[index(gold.owner(), gold.position())];
      }
      else
      {
	result[0] -= table_o[index(gold.owner(), gold.position())];
	result[1] -= table_e[index(gold.owner(), gold.position())];
      }
    }
  }
  return result;
}


template <bool Opening>
osl::misc::CArray<int, 9> osl::eval::experimental::KnightAdvance<Opening>::table;

template <bool Opening>
inline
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
osl::misc::CArray<int, 144> osl::eval::experimental::PtypeY<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
PtypeY<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::PtypeY<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  for (int i = 0; i < Piece::SIZE; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (!p.isOnBoard())
      continue;
    const int weight = table[index(p)];
    if (p.owner() == BLACK)
      result += weight;
    else
      result -= weight;
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
PtypeY<Opening>::evalWithUpdate(const NumEffectState &state, Move moved,
				int last_value)
{
  int result = last_value;

  if (!moved.isDrop())
  {
    const int weight =
      table[index(moved.player(), moved.oldPtype(), moved.from())];
    if (moved.player() == BLACK)
      result -= weight;
    else
      result += weight;
  }
  Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    const int weight =
      table[index(alt(moved.player()), captured, moved.to())];
    if (moved.player() == BLACK)
      result += weight;
    else
      result -= weight;
  }
  {
    const int weight =
      table[index(moved.player(), moved.ptype(), moved.to())];
    if (moved.player() == BLACK)
      result += weight;
    else
      result -= weight;
  }

  return result;
}


template <bool Opening>
osl::misc::CArray<int, 80> osl::eval::experimental::PtypeX<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
PtypeX<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::PtypeX<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  for (int i = 0; i < Piece::SIZE; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (!p.isOnBoard())
      continue;
    const int weight = table[index(p)];
    if (p.owner() == BLACK)
      result += weight;
    else
      result -= weight;
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
PtypeX<Opening>::evalWithUpdate(const NumEffectState &state, Move moved,
				int last_value)
{
  int result = last_value;

  if (!moved.isDrop())
  {
    const int weight =
      table[index(moved.player(), moved.oldPtype(), moved.from())];
    if (moved.player() == BLACK)
      result -= weight;
    else
      result += weight;
  }
  Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    const int weight =
      table[index(alt(moved.player()), captured, moved.to())];
    if (moved.player() == BLACK)
      result += weight;
    else
      result -= weight;
  }
  {
    const int weight =
      table[index(moved.player(), moved.ptype(), moved.to())];
    if (moved.player() == BLACK)
      result += weight;
    else
      result -= weight;
  }

  return result;
}


template <bool Opening>
osl::misc::CArray<int, osl::PTYPEO_SIZE> osl::eval::experimental::PawnAndEmptyAndPiece<Opening>::table;
template <bool Opening>
osl::misc::CArray<int, osl::PTYPEO_SIZE*9> osl::eval::experimental::PawnAndEmptyAndPiece<Opening>::y_table;

template <bool Opening>
void osl::eval::experimental::
PawnAndEmptyAndPiece<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < DIM_BASE; ++i)
  {
    table[i] = weights.value(i);
  }
  for (size_t i = 0; i < DIM_Y; ++i)
  {
    y_table[i] = weights.value(DIM_BASE + 1);
  }
}

template <bool Opening>
int osl::eval::experimental::PawnAndEmptyAndPiece<Opening>::eval(
  const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<PAWN>::indexMin;
       i < PtypeTraits<PAWN>::indexLimit; ++i)
  {
    const Piece pawn = state.getPieceOf(i);
    if (pawn.isOnBoard() && !pawn.isPromoted() &&
	((pawn.owner() == BLACK && pawn.position().y() >= 3) ||
	 (pawn.owner() == WHITE && pawn.position().y() <= 7)))
    {
      if (pawn.owner() == BLACK &&
	  state.getPieceAt(Position(pawn.position().x(),
				    pawn.position().y() - 1)).isEmpty())
      {
	result += value(state, pawn,
			state.getPieceAt(Position(pawn.position().x(),
						  pawn.position().y() - 2)));
      }
      else if (pawn.owner() == WHITE &&
	       state.getPieceAt(Position(pawn.position().x(),
					 pawn.position().y() + 1)).isEmpty())
      {
	result -= value(state, pawn,
			state.getPieceAt(Position(pawn.position().x(),
						  pawn.position().y() + 2)));
      }
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
PawnAndEmptyAndPiece<Opening>::pawnBonusFrom(const NumEffectState &state,
					     const Player player,
					     const Move move)
{
  if (state.isPawnMaskSet(player, move.from().x()))
  {
    Position d = Board_Table.nextPosition(player, move.from(), D);
    const Piece piece_d = state.getPieceAt(d);
    if ((move.capturePtype() == PTYPE_EMPTY && d == move.to())
	|| piece_d.isEmpty())
    {
      const Piece piece =
	state.getPieceAt(Board_Table.nextPosition(player, d, D));
      if (piece.isOnBoardByOwner(player) &&
	  piece.ptype() == PAWN)
      {
	int weight = value(state, piece.owner(),
			   NEW_PTYPEO(move.player(),
				      move.oldPtype()),
			   piece.position());
	if (d != move.to())
	  weight -= value(state, piece, Piece::EMPTY());
	if (piece.owner() == BLACK)
	  return weight;
	else
	  return -weight;
      }
    }
    else if (piece_d.isOnBoardByOwner(player) &&
	     piece_d.ptype() == PAWN)
    {
      const Position up = Board_Table.nextPosition(player, move.from(), U);
      const Piece piece = state.getPieceAt(up);
      if (move.to() != up &&!piece.isEdge())
      {
	const int weight = move.to() == up ?
	  value(state, piece_d.owner(),
		(move.capturePtype() == PTYPE_EMPTY ?
		 PTYPEO_EMPTY : move.capturePtypeO()), piece_d.position()) :
	  value(state, piece_d, piece);
	if (piece_d.owner() == BLACK)
	  return -weight;
	else
	  return weight;
      }
    }
  }
  return 0;
}

template <bool Opening>
int osl::eval::experimental::
PawnAndEmptyAndPiece<Opening>::pawnBonusCapture(const NumEffectState &state,
						const Player player,
						const Move move)
{
  if (state.isPawnMaskSet(player, move.to().x()))
  {
    Position d = Board_Table.nextPosition(player, move.to(), D);
    if (state.getPieceAt(d).isEmpty() && (d != move.from()))
    {
      const Piece piece =
	state.getPieceAt(Board_Table.nextPosition(player, d, D));
      if (piece.isOnBoardByOwner(player) &&
	  piece.ptype() == PAWN)
      {
	const int weight = value(state, piece.owner(),
				NEW_PTYPEO(alt(move.player()),
					   move.capturePtype()),
				 piece.position());
	if (piece.owner() == BLACK)
	  return weight;
	else
	  return -weight;
      }
    }
  }
  return 0;
}

template <bool Opening>
int osl::eval::experimental::
PawnAndEmptyAndPiece<Opening>::pawnBonusTo(const NumEffectState &state,
					   const Player player,
					   const Move move)
{
  if (state.isPawnMaskSet(player, move.to().x()))
  {
    Position d = Board_Table.nextPosition(player, move.to(), D);
    const Piece piece_d = state.getPieceAt(d);
    if (piece_d.isEmpty())
    {
      const Piece piece =
	state.getPieceAt(Board_Table.nextPosition(player, d, D));
      if (piece.isOnBoardByOwner(player) &&
	  piece.ptype() == PAWN)
      {
	int weight = value(state, piece,
			   state.getPieceAt(move.to()));
	if (move.capturePtype() == PTYPE_EMPTY && move.from() != d)
	{
	  weight -= value(state, piece, Piece::EMPTY());
	}
	if (piece.owner() == BLACK)
	  return weight;
	else
	  return -weight;
      }
    }
    else if (piece_d.isOnBoardByOwner(player) &&
	     piece_d.ptype() == PAWN && move.capturePtype() == PTYPE_EMPTY)
    {
      const Position up = Board_Table.nextPosition(player, move.to(), U);
      const Piece piece = state.getPieceAt(up);
      if (up != move.from() && !piece.isEdge())
      {
	const int weight = value(state, piece_d, piece);
	if (piece_d.owner() == BLACK)
	  return -weight;
	else
	  return +weight;
      }
    }
  }
  return 0;
}

template <bool Opening>
int osl::eval::experimental::
PawnAndEmptyAndPiece<Opening>::evalWithUpdate(
  const NumEffectState &state, Move moved,
  int last_value)
{
  Ptype captured = moved.capturePtype();

  if (!moved.isDrop())
  {
    if (moved.oldPtype() == PAWN)
    {
      if (captured == PTYPE_EMPTY)
      {
	const Position pos =
	  Board_Table.nextPosition(moved.player(), moved.to(), U);
	if (pos.isOnBoard())
	{
	  const int weight = value(state, moved.player(),
				   state.getPieceAt(pos).ptypeO(),
				   moved.to());
	  if (moved.player() == BLACK)
	    last_value -= weight;
	  else
	    last_value += weight;
	}
      }
    }
    else
    {
      last_value -= pawnBonusFrom(state, moved.player(), moved);
    }
    last_value -= pawnBonusFrom(state, alt(moved.player()), moved);
  }

  if (captured != PTYPE_EMPTY)
  {
    if (captured == PAWN)
    {
      Position d = Board_Table.nextPosition(moved.player(), moved.to(), D);
      if (moved.from() != d && state.getPieceAt(d).isEmpty())
      {
	const Position target = Board_Table.nextPosition(moved.player(),
							 d, D);
	const Piece piece = state.getPieceAt(target);
	if (!piece.isEdge())
	{
	  const int weight = value(state, alt(moved.player()),
				   target == moved.from() ?
				   moved.oldPtypeO() :
				   piece.ptypeO(),
				   moved.to());
	  if (moved.player() == BLACK)
	    last_value += weight;
	  else
	    last_value -= weight;
	}
      }
    }
    else
    {
      last_value -= pawnBonusCapture(state, alt(moved.player()), moved);
    }
    last_value -= pawnBonusCapture(state, moved.player(), moved);
  }

  if (moved.ptype() == PAWN)
  {
    const Position pos =
      Board_Table.nextPosition(moved.player(), moved.to(), U);
    if (state.getPieceAt(pos).isEmpty())
    {
      const Position target =
	Board_Table.nextPosition(moved.player(), pos, U);

      if (target.isOnBoard())
      {
	const int weight = value(state, moved.player(),
				 state.getPieceAt(target).ptypeO(),
				 moved.to());
	if (moved.player() == BLACK)
	  last_value += weight;
	else
	  last_value -= weight;
      }
    }
  }
  else
  {
    last_value += pawnBonusTo(state, moved.player(), moved);
  }
  last_value += pawnBonusTo(state, alt(moved.player()), moved);

  return last_value;
}

int osl::eval::experimental::KnightCheck::opening;
int osl::eval::experimental::KnightCheck::ending;
osl::misc::CArray<int, 9> osl::eval::experimental::KnightCheck::opening_y_table;
osl::misc::CArray<int, 9> osl::eval::experimental::KnightCheck::ending_y_table;

void osl::eval::experimental::KnightCheckOpening::setUp(const Weights &weights)
{
  KnightCheck::opening = weights.value(0);
}

void osl::eval::experimental::KnightCheckEnding::setUp(const Weights &weights)
{
  KnightCheck::ending = weights.value(0);
}

void osl::eval::experimental::
KnightCheckY::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    KnightCheck::opening_y_table[i] = weights.value(i);
    KnightCheck::ending_y_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
KnightCheck::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  if (canCheck<BLACK>(state))
  {
    const int index_y = indexY<BLACK>(state.getKingPosition<BLACK>().y());
    result[0] += opening + opening_y_table[index_y];
    result[1] += ending + ending_y_table[index_y];
  }
  if (canCheck<WHITE>(state))
  {
    const int index_y = indexY<WHITE>(state.getKingPosition<WHITE>().y());
    result[0] -= (opening + opening_y_table[index_y]);
    result[1] -= (ending + ending_y_table[index_y]);
  }
  return result;
}

osl::misc::CArray<int, 1024> osl::eval::experimental::PawnPtypeOPtypeO::opening_table;
osl::misc::CArray<int, 1024> osl::eval::experimental::PawnPtypeOPtypeO::ending_table;
osl::misc::CArray<int, 9216> osl::eval::experimental::PawnPtypeOPtypeO::opening_y_table;
osl::misc::CArray<int, 9216> osl::eval::experimental::PawnPtypeOPtypeO::ending_y_table;

void osl::eval::experimental::
PawnPtypeOPtypeO::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::
PawnPtypeOPtypeOY::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    PawnPtypeOPtypeO::opening_y_table[i] = weights.value(i);
    PawnPtypeOPtypeO::ending_y_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
PawnPtypeOPtypeO::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  for (int i = PtypeTraits<PAWN>::indexMin;
       i < PtypeTraits<PAWN>::indexLimit; ++i)
  {
    Piece pawn = state.getPieceOf(i);
    if (pawn.isOnBoard() && !pawn.isPromoted())
    {
      const Position up = Board_Table.nextPosition(pawn.owner(),
						   pawn.position(), U);
      const Position up_up = Board_Table.nextPosition(pawn.owner(),
						      up, U);
      PtypeO up_p =
	(up.isOnBoard() ? state.getPieceAt(up).ptypeO() : PTYPEO_EDGE);
      PtypeO up_up_p =
	(up_up.isOnBoard() ? state.getPieceAt(up_up).ptypeO() : PTYPEO_EDGE);
      const int idx = index(pawn.owner(), up_p, up_up_p);
      const int idx_y = indexY(pawn.owner(), up_p, up_up_p,
			       pawn.position().y());
      if (pawn.owner() == BLACK)
      {
	result[0] += opening_table[idx] + opening_y_table[idx_y];
	result[1] += ending_table[idx] + ending_y_table[idx_y];
      }
      else
      {
	result[0] -= (opening_table[idx] + opening_y_table[idx_y]);
	result[1] -= (ending_table[idx] + ending_y_table[idx_y]);
      }
    }
  }
  return result;
}

osl::misc::CArray<int, 2> osl::eval::experimental::
PawnPtypeOPtypeO::evalWithUpdate(const NumEffectState &state, Move moved,
				 const CArray2d<int, 2, 9> &pawns,
				 const CArray<int, 2> &last_value)
{
  CArray<int, 2> result = last_value;
  if (!moved.isDrop())
  {
    if (moved.oldPtype() == PAWN)
    {
      const Position up_up =
	Board_Table.nextPosition(moved.player(), moved.to(), U);
      const PtypeO up_up_p =
	(up_up.isOnBoard() ? state.getPieceAt(up_up).ptypeO() : PTYPEO_EDGE);
      const int i = index(moved.player(), moved.capturePtypeOSafe(), up_up_p);
      const int i_y = indexY(moved.player(), moved.capturePtypeOSafe(),
			     up_up_p, moved.from().y());
      if (moved.player() == BLACK)
      {
	result[0] -= (opening_table[i] + opening_y_table[i_y]);
	result[1] -= (ending_table[i] + ending_y_table[i_y]);
      }
      else
      {
	result[0] += opening_table[i] + opening_y_table[i_y];
	result[1] += ending_table[i] + ending_y_table[i_y];
      }
    }
    if (pawns[PlayerTraits<BLACK>::index][moved.from().x() - 1] != 0)
    {
      if (pawns[PlayerTraits<BLACK>::index][moved.from().x() - 1] ==
	  moved.from().y() + 1)
      {
	const Position up_up =
	  Board_Table.nextPosition(BLACK, moved.from(), U);
	const PtypeO up_up_p =
	  (up_up.isOnBoard() ? (up_up == moved.to() ? moved.capturePtypeOSafe() :
				state.getPieceAt(up_up).ptypeO()) :
	   PTYPEO_EDGE);
	const int i = index(BLACK, moved.oldPtypeO(), up_up_p);
	const int i_y = indexY(BLACK, moved.oldPtypeO(), up_up_p,
			      moved.from().y() + 1);
	result[0] -= (opening_table[i] + opening_y_table[i_y]);
	result[1] -= (ending_table[i] + ending_y_table[i_y]);
	if (up_up != moved.to())
	{
	  const int new_i = index(BLACK, PTYPEO_EMPTY, up_up_p);
	  const int new_i_y = indexY(BLACK, PTYPEO_EMPTY, up_up_p,
				     moved.from().y() + 1);
	  result[0] += opening_table[new_i] + opening_y_table[new_i_y];
	  result[1] += ending_table[new_i] + ending_y_table[new_i_y];
	}
      }
      if (pawns[PlayerTraits<BLACK>::index][moved.from().x() - 1] ==
	  moved.from().y() + 2)
      {
	const Position up =
	  Board_Table.nextPosition(BLACK, moved.from(), D);
	const PtypeO up_p =
	  (up.isOnBoard() ? (up == moved.to() ? moved.capturePtypeOSafe() :
			     state.getPieceAt(up).ptypeO()) : PTYPEO_EDGE);
	const int i = index(BLACK, up_p, moved.oldPtypeO());
	const int i_y = indexY(BLACK, up_p, moved.oldPtypeO(),
			       moved.from().y() + 2);
	result[0] -= (opening_table[i] + opening_y_table[i_y]);
	result[1] -= (ending_table[i] + ending_y_table[i_y]);
	if (moved.to() != up)
	{
	  const int new_i = index(BLACK, up_p, PTYPEO_EMPTY);
	  const int new_i_y = indexY(BLACK, up_p, PTYPEO_EMPTY,
				     moved.from().y() + 2);
	  result[0] += opening_table[new_i] + opening_y_table[new_i_y];
	  result[1] += ending_table[new_i] + ending_y_table[new_i_y];
	}
      }
    }
    if (pawns[PlayerTraits<WHITE>::index][moved.from().x() - 1] != 0)
    {
      if (pawns[PlayerTraits<WHITE>::index][moved.from().x() - 1] ==
	  moved.from().y() - 1)
      {
	const Position up_up =
	  Board_Table.nextPosition(WHITE, moved.from(), U);
	const PtypeO up_up_p =
	  (up_up.isOnBoard() ? (up_up == moved.to() ? moved.capturePtypeOSafe() :
				state.getPieceAt(up_up).ptypeO()) :
	   PTYPEO_EDGE);
	const int i = index(WHITE, moved.oldPtypeO(), up_up_p);
	const int i_y = indexY(WHITE, moved.oldPtypeO(), up_up_p,
			       moved.from().y() - 1);
	result[0] += opening_table[i] + opening_y_table[i_y];
	result[1] += ending_table[i] + ending_y_table[i_y];
	if (moved.to() != up_up)
	{
	  const int new_i = index(WHITE, PTYPEO_EMPTY, up_up_p);
	  const int new_i_y = indexY(WHITE, PTYPEO_EMPTY, up_up_p,
				     moved.from().y() - 1);
	  result[0] -= (opening_table[new_i] + opening_y_table[new_i_y]);
	  result[1] -= (ending_table[new_i] + ending_y_table[new_i_y]);
	}
      }
      if (pawns[PlayerTraits<WHITE>::index][moved.from().x() - 1] ==
	  moved.from().y() - 2)
      {
	const Position up =
	  Board_Table.nextPosition(WHITE, moved.from(), D);
	const PtypeO up_p =
	  (up.isOnBoard() ? (up == moved.to() ? moved.capturePtypeOSafe() :
			     state.getPieceAt(up).ptypeO()) : PTYPEO_EDGE);
	const int i = index(WHITE, up_p, moved.oldPtypeO());
	const int i_y = indexY(WHITE, up_p, moved.oldPtypeO(),
			       moved.from().y() - 2);
	result[0] += opening_table[i] + opening_y_table[i_y];
	result[1] += ending_table[i] + ending_y_table[i_y];
	if (moved.to() != up)
	{
	  const int new_i = index(WHITE, up_p, PTYPEO_EMPTY);
	  const int new_i_y = indexY(WHITE, up_p, PTYPEO_EMPTY,
				     moved.from().y() - 2);
	  result[0] -= (opening_table[new_i] + opening_y_table[new_i_y]);
	  result[1] -= (ending_table[new_i] + ending_y_table[new_i_y]);
	}
      }
    }
  }
  Ptype captured = moved.capturePtype();
  if (captured == PAWN)
  {
    const Position up =
      Board_Table.nextPosition(moved.player(), moved.to(), D);
    const Position up_up =
      Board_Table.nextPosition(moved.player(), up, D);
    const PtypeO up_p =
      (up.isOnBoard() ? (up == moved.from() ? moved.oldPtypeO() :
			 state.getPieceAt(up).ptypeO()) : PTYPEO_EDGE);
    const PtypeO up_up_p =
      (up_up.isOnBoard() ? (up_up == moved.from() ? moved.oldPtypeO() :
			    state.getPieceAt(up_up).ptypeO()) : PTYPEO_EDGE);
    const int i = index(alt(moved.player()), up_p, up_up_p);
    const int i_y = indexY(alt(moved.player()), up_p, up_up_p,
			   moved.to().y());
    if (moved.player() == BLACK)
    {
      result[0] += opening_table[i] + opening_y_table[i_y];
      result[1] += ending_table[i] + ending_y_table[i_y];
    }
    else
    {
      result[0] -= (opening_table[i] + opening_y_table[i_y]);
      result[1] -= (ending_table[i] + ending_y_table[i_y]);
    }
  }
  if (moved.ptype() == PAWN)
  {
    const Position up =
      Board_Table.nextPosition(moved.player(), moved.to(), U);
    const Position up_up =
      Board_Table.nextPosition(moved.player(), up, U);
    const PtypeO up_p =
      (up.isOnBoard() ? (up == moved.from() ? moved.oldPtypeO() :
			 state.getPieceAt(up).ptypeO()) : PTYPEO_EDGE);
    const PtypeO up_up_p =
      (up_up.isOnBoard() ? (up_up == moved.from() ? moved.oldPtypeO() :
			    state.getPieceAt(up_up).ptypeO()) : PTYPEO_EDGE);
    const int i = index(moved.player(), up_p, up_up_p);
    const int i_y = indexY(moved.player(), up_p, up_up_p, moved.to().y());
    if (moved.player() == BLACK)
    {
      result[0] += opening_table[i] + opening_y_table[i_y];
      result[1] += ending_table[i] + ending_y_table[i_y];
    }
    else
    {
      result[0] -= (opening_table[i] + opening_y_table[i_y]);
      result[1] -= (ending_table[i] + ending_y_table[i_y]);
    }
  }
  if (pawns[PlayerTraits<BLACK>::index][moved.to().x() - 1] != 0)
  {
    if (pawns[PlayerTraits<BLACK>::index][moved.to().x() - 1] ==
	moved.to().y() + 1)
    {
      const Position up_up =
	Board_Table.nextPosition(BLACK, moved.to(), U);
      const PtypeO up_up_p =
	(up_up.isOnBoard() ? state.getPieceAt(up_up).ptypeO() :
	 PTYPEO_EDGE);
      const int i = index(BLACK, moved.ptypeO(), up_up_p);
      const int i_y = indexY(BLACK, moved.ptypeO(), up_up_p,
			     moved.to().y() + 1);
      result[0] += opening_table[i] + opening_y_table[i_y];
      result[1] += ending_table[i] + ending_y_table[i_y];
      if (moved.isDrop() || moved.from() != up_up)
      {
	const int old_i = index(BLACK, moved.capturePtypeOSafe(), up_up_p);
	const int old_i_y = indexY(BLACK, moved.capturePtypeOSafe(),
				   up_up_p, moved.to().y() + 1);
	result[0] -= (opening_table[old_i] + opening_y_table[old_i_y]);
	result[1] -= (ending_table[old_i] + ending_y_table[old_i_y]);
      }
    }
    if (pawns[PlayerTraits<BLACK>::index][moved.to().x() - 1] ==
	moved.to().y() + 2)
    {
      const Position up =
	Board_Table.nextPosition(BLACK, moved.to(), D);
      const PtypeO up_p =
	(up.isOnBoard() ? state.getPieceAt(up).ptypeO() : PTYPEO_EDGE);
      const int i = index(BLACK, up_p, moved.ptypeO());
      const int i_y = indexY(BLACK, up_p, moved.ptypeO(), moved.to().y() + 2);
      result[0] += opening_table[i] + opening_y_table[i_y];
      result[1] += ending_table[i] + ending_y_table[i_y];
      if (moved.isDrop() || up != moved.from())
      {
	const int old_i = index(BLACK, up_p, moved.capturePtypeOSafe());
	const int old_i_y = indexY(BLACK, up_p, moved.capturePtypeOSafe(),
				   moved.to().y() + 2);
	result[0] -= (opening_table[old_i] + opening_y_table[old_i_y]);
	result[1] -= (ending_table[old_i] + ending_y_table[old_i_y]);
      }
    }
  }
  if (pawns[PlayerTraits<WHITE>::index][moved.to().x() - 1] != 0)
  {
    if (pawns[PlayerTraits<WHITE>::index][moved.to().x() - 1] ==
	moved.to().y() - 1)
    {
      const Position up_up =
	Board_Table.nextPosition(WHITE, moved.to(), U);
      const PtypeO up_up_p =
	(up_up.isOnBoard() ? state.getPieceAt(up_up).ptypeO() :
	 PTYPEO_EDGE);
      const int i = index(WHITE, moved.ptypeO(), up_up_p);
      const int i_y = indexY(WHITE, moved.ptypeO(), up_up_p,
			     moved.to().y() - 1);
      result[0] -= (opening_table[i] + opening_y_table[i_y]);
      result[1] -= (ending_table[i] + ending_y_table[i_y]);
      if (up_up != moved.from())
      {
	const int old_i = index(WHITE, moved.capturePtypeOSafe(), up_up_p);
	const int old_i_y = indexY(WHITE, moved.capturePtypeOSafe(), up_up_p,
				   moved.to().y() - 1);
	result[0] += opening_table[old_i] + opening_y_table[old_i_y];
	result[1] += ending_table[old_i] + ending_y_table[old_i_y];
      }
    }
    if (pawns[PlayerTraits<WHITE>::index][moved.to().x() - 1] ==
	moved.to().y() - 2)
    {
      const Position up =
	Board_Table.nextPosition(WHITE, moved.to(), D);
      const PtypeO up_p =
	(up.isOnBoard() ? state.getPieceAt(up).ptypeO() : PTYPEO_EDGE);
      const int i = index(WHITE, up_p, moved.ptypeO());
      const int i_y = indexY(WHITE, up_p, moved.ptypeO(), moved.to().y() - 2);
      result[0] -= (opening_table[i] + opening_y_table[i_y]);
      result[1] -= (ending_table[i] + ending_y_table[i_y]);
      if (moved.isDrop() || up != moved.from())
      {
	const int old_i = index(WHITE, up_p, moved.capturePtypeOSafe());
	const int old_i_y = indexY(WHITE, up_p, moved.capturePtypeOSafe(),
				   moved.to().y() - 2);
	result[0] += opening_table[old_i] + opening_y_table[old_i_y];
	result[1] += ending_table[old_i] + ending_y_table[old_i_y];
      }
    }
  }
  return result;
}


osl::misc::CArray<int, 9> osl::eval::experimental::PromotedMinorPieces::opening_table;
osl::misc::CArray<int, 9> osl::eval::experimental::PromotedMinorPieces::ending_table;

void osl::eval::experimental::
PromotedMinorPieces::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

template <osl::Player P>
void osl::eval::experimental::
PromotedMinorPieces::evalOne(const NumEffectState &state,
			     const PieceMask promoted,
			     CArray<int, 2> &result)
{
  PieceMask attack = promoted & state.getOnBoardMask(P);
  const Position king = state.getKingPosition<PlayerTraits<P>::opponent>();
  int min_left = -10;
  int min_right = 10;
  while (attack.any())
  {
    const Piece p = state.getPieceOf(attack.takeOneBit());
    const int x_diff = (P == BLACK ? p.position().x() - king.x() :
			king.x() - p.position().x());
    if (x_diff <= 0)
    {
      if (x_diff > min_left)
      {
	if (min_left != -10)
	{
	  if (P == BLACK)
	  {
	    result[0] += opening_table[-min_left];
	    result[1] += ending_table[-min_left];
	  }
	  else
	  {
	    result[0] -= opening_table[-min_left];
	    result[1] -= ending_table[-min_left];
	  }
	}
	min_left = x_diff;
      }
      else
      {
	if (P == BLACK)
	{
	  result[0] += opening_table[-x_diff];
	  result[1] += ending_table[-x_diff];
	}
	else
	{
	  result[0] -= opening_table[-x_diff];
	  result[1] -= ending_table[-x_diff];
	}
      }
    }
    if (x_diff >= 0)
    {
      if (x_diff < min_right)
      {
	if (min_right != 10)
	{
	  if (P == BLACK)
	  {
	    result[0] += opening_table[min_right];
	    result[1] += ending_table[min_right];
	  }
	  else
	  {
	    result[0] -= opening_table[min_right];
	    result[1] -= ending_table[min_right];
	  }
	}
	min_right = x_diff;
      }
      else if (x_diff != 0)
      {
	if (P == BLACK)
	{
	  result[0] += opening_table[x_diff];
	  result[1] += ending_table[x_diff];
	}
	else
	{
	  result[0] -= opening_table[x_diff];
	  result[1] -= ending_table[x_diff];
	}
      }
    }
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
PromotedMinorPieces::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  PieceMask promoted_pieces = state.promotedPieces();
  promoted_pieces.clearBit<ROOK>();
  promoted_pieces.clearBit<BISHOP>();
  if (promoted_pieces.none())
    return result;

  evalOne<BLACK>(state, promoted_pieces, result);
  evalOne<WHITE>(state, promoted_pieces, result);
  return result;
}

osl::misc::CArray<int, 2> osl::eval::experimental::
PromotedMinorPieces::evalWithUpdate(const NumEffectState &state,
				    Move moved,
				    const CArray<int, 2> &last_values)
{
  Ptype captured = moved.capturePtype();
  if (!isPromoted(moved.ptype()) &&
      moved.ptype() != KING &&
      (captured == PTYPE_EMPTY || !isPromoted(captured)))
    return last_values;

  return eval(state);
}


osl::misc::CArray<int, 64> osl::eval::experimental::NonPawnAttacked::opening_table;
osl::misc::CArray<int, 64> osl::eval::experimental::NonPawnAttacked::ending_table;

void osl::eval::experimental::NonPawnAttacked::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 4> osl::eval::experimental::
NonPawnAttacked::eval(const NumEffectState &state)
{
  CArray<int, 4> result = {{0, 0}};
  PieceMask black_attacked = state.effectedMask(WHITE) & state.getOnBoardMask(BLACK);
  black_attacked.reset(state.getKingPiece<BLACK>().number());
  mask_t black_ppawn = state.promotedPieces().getMask<PAWN>() & black_attacked.selectBit<PAWN>();
  black_attacked.clearBit<PAWN>();
  black_attacked.orMask(PtypeFuns<PAWN>::indexNum, black_ppawn);
  PieceMask black_with_support = state.effectedMask(BLACK) & black_attacked;
  PieceMask black_without_support = (~state.effectedMask(BLACK)) & black_attacked;
  while (black_with_support.any())
  {
    const Piece piece = state.getPieceOf(black_with_support.takeOneBit());
    const int index_black_turn = index(true, true, piece.ptype());
    const int index_white_turn = index(false, true, piece.ptype());
    result[0] += opening_table[index_black_turn];
    result[1] += opening_table[index_white_turn];
    result[2] += ending_table[index_black_turn];
    result[3] += ending_table[index_white_turn];
  }
  while (black_without_support.any())
  {
    const Piece piece = state.getPieceOf(black_without_support.takeOneBit());
    const int index_black_turn = index(true, false, piece.ptype());
    const int index_white_turn = index(false, false, piece.ptype());
    result[0] += opening_table[index_black_turn];
    result[1] += opening_table[index_white_turn];
    result[2] += ending_table[index_black_turn];
    result[3] += ending_table[index_white_turn];
  }

  PieceMask white_attacked = state.effectedMask(BLACK) & state.getOnBoardMask(WHITE);
  white_attacked.reset(state.getKingPiece<WHITE>().number());
  mask_t white_ppawn = state.promotedPieces().getMask<PAWN>() & white_attacked.selectBit<PAWN>();
  white_attacked.clearBit<PAWN>();
  white_attacked.orMask(PtypeFuns<PAWN>::indexNum, white_ppawn);
  PieceMask white_with_support = state.effectedMask(WHITE) & white_attacked;
  PieceMask white_without_support = (~state.effectedMask(WHITE)) & white_attacked;
  while (white_with_support.any())
  {
    const Piece piece = state.getPieceOf(white_with_support.takeOneBit());
    const int index_black_turn = index(false, true, piece.ptype());
    const int index_white_turn = index(true, true, piece.ptype());
    result[0] -= opening_table[index_black_turn];
    result[1] -= opening_table[index_white_turn];
    result[2] -= ending_table[index_black_turn];
    result[3] -= ending_table[index_white_turn];
  }
  while (white_without_support.any())
  {
    const Piece piece = state.getPieceOf(white_without_support.takeOneBit());
    const int index_black_turn = index(false, false, piece.ptype());
    const int index_white_turn = index(true, false, piece.ptype());
    result[0] -= opening_table[index_black_turn];
    result[1] -= opening_table[index_white_turn];
    result[2] -= ending_table[index_black_turn];
    result[3] -= ending_table[index_white_turn];
  }
  return result;
}

osl::misc::CArray<int, 4> osl::eval::experimental::
NonPawnAttacked::evalWithUpdate(
  const NumEffectState &state,
  Move moved,
  const CArray<PieceMask, 2> &effected,
  const CArray<int, 4> &last_value)
{
  CArray<PieceMask, 2> effected_mask = effected;
  effected_mask[0].clearBit<KING>();
  effected_mask[1].clearBit<KING>();
  CArray<PieceMask, 2> new_mask = {{
      state.effectedMask(BLACK),
      state.effectedMask(WHITE)
    }};

  mask_t black_ppawn =
    new_mask[0].selectBit<PAWN>() & state.promotedPieces().getMask<PAWN>();
  mask_t white_ppawn =
    new_mask[1].selectBit<PAWN>() & state.promotedPieces().getMask<PAWN>();
  new_mask[0].clearBit<PAWN>();
  new_mask[1].clearBit<PAWN>();
  new_mask[0].orMask(PtypeFuns<PAWN>::indexNum, black_ppawn);
  new_mask[1].orMask(PtypeFuns<PAWN>::indexNum, white_ppawn);
  new_mask[0].clearBit<KING>();
  new_mask[1].clearBit<KING>();
  CArray<int, 4> result = last_value;
  const Piece p = state.getPieceAt(moved.to());
  if (!moved.isDrop())
  {
    if (effected_mask[alt(p.owner())].test(p.number()))
    {
      const bool has_support = effected_mask[p.owner()].test(p.number());
      const int index_black_turn = index(BLACK == p.owner(),
					 has_support, moved.oldPtype());
      const int index_white_turn = index(WHITE == p.owner(),
					 has_support, moved.oldPtype());
      if (p.owner() == BLACK)
      {
	result[0] -= opening_table[index_black_turn];
	result[1] -= opening_table[index_white_turn];
	result[2] -= ending_table[index_black_turn];
	result[3] -= ending_table[index_white_turn];
      }
      else
      {
	result[0] += opening_table[index_black_turn];
	result[1] += opening_table[index_white_turn];
	result[2] += ending_table[index_black_turn];
	result[3] += ending_table[index_white_turn];
      }
    }
  }
  if (new_mask[alt(p.owner())].test(p.number()))
  {
    const bool has_support = new_mask[p.owner()].test(p.number());
    const int index_black_turn = index(BLACK == p.owner(),
				       has_support, p.ptype());
    const int index_white_turn = index(WHITE == p.owner(),
				       has_support, p.ptype());
    if (p.owner() == BLACK)
    {
      result[0] += opening_table[index_black_turn];
      result[1] += opening_table[index_white_turn];
      result[2] += ending_table[index_black_turn];
      result[3] += ending_table[index_white_turn];
    }
    else
    {
      result[0] -= opening_table[index_black_turn];
      result[1] -= opening_table[index_white_turn];
      result[2] -= ending_table[index_black_turn];
      result[3] -= ending_table[index_white_turn];
    }
  }
  const Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY && captured != PAWN)
  {
    PieceMask captured_mask =
      effected_mask[moved.player()] & (~state.getOnBoardMask(BLACK)) &
      (~state.getOnBoardMask(WHITE));
    
    const bool has_support = effected_mask[alt(moved.player())].test(captured_mask.takeOneBit());
    const int index_black_turn =
      index(WHITE == moved.player(), has_support, captured);
    const int index_white_turn =
      index(BLACK == moved.player(), has_support, captured);
    if (p.owner() == BLACK)
    {
      result[0] += opening_table[index_black_turn];
      result[1] += opening_table[index_white_turn];
      result[2] += ending_table[index_black_turn];
      result[3] += ending_table[index_white_turn];
    }
    else
    {
      result[0] -= opening_table[index_black_turn];
      result[1] -= opening_table[index_white_turn];
      result[2] -= ending_table[index_black_turn];
      result[3] -= ending_table[index_white_turn];
    }
  }

  // old without, new with
  PieceMask black_old = (~effected_mask[1]) & new_mask[1] & state.getOnBoardMask(BLACK);
  black_old.reset(p.number());
  while (black_old.any())
  {
    const Piece piece = state.getPieceOf(black_old.takeOneBit());
    const bool has_support =
      new_mask[PlayerTraits<BLACK>::index].test(piece.number());
    const int index_black_turn =
      index(true, has_support, piece.ptype());
    const int index_white_turn =
      index(false, has_support, piece.ptype());
    result[0] += opening_table[index_black_turn];
    result[1] += opening_table[index_white_turn];
    result[2] += ending_table[index_black_turn];
    result[3] += ending_table[index_white_turn];
  }
  // old with, new without
  PieceMask black_new = effected_mask[1] & (~new_mask[1]) & state.getOnBoardMask(BLACK);
  black_new.reset(p.number());
  while (black_new.any())
  {
    const Piece piece = state.getPieceOf(black_new.takeOneBit());
    const bool has_support =
      effected_mask[PlayerTraits<BLACK>::index].test(piece.number());
    const int index_black_turn =
      index(true, has_support, piece.ptype());
    const int index_white_turn =
      index(false, has_support, piece.ptype());
    result[0] -= opening_table[index_black_turn];
    result[1] -= opening_table[index_white_turn];
    result[2] -= ending_table[index_black_turn];
    result[3] -= ending_table[index_white_turn];
  }
  // old with, new with, self with, self without
  PieceMask black_self_old = effected_mask[1] & new_mask[1] &
    effected_mask[0] & (~new_mask[0]) & state.getOnBoardMask(BLACK);
  black_self_old.reset(p.number());
  while (black_self_old.any())
  {
    const Piece piece = state.getPieceOf(black_self_old.takeOneBit());
    const int index_black_turn =
      index(true, false, piece.ptype());
    const int index_white_turn =
      index(false, false, piece.ptype());
    const int index_black_turn_old =
      index(true, true, piece.ptype());
    const int index_white_turn_old =
      index(false, true, piece.ptype());
    result[0] -= opening_table[index_black_turn_old];
    result[1] -= opening_table[index_white_turn_old];
    result[2] -= ending_table[index_black_turn_old];
    result[3] -= ending_table[index_white_turn_old];
    result[0] += opening_table[index_black_turn];
    result[1] += opening_table[index_white_turn];
    result[2] += ending_table[index_black_turn];
    result[3] += ending_table[index_white_turn];
  }
  // old with, new with, self without, self with
  PieceMask black_self_new = effected_mask[1] & new_mask[1] &
    (~effected_mask[0]) & new_mask[0] & state.getOnBoardMask(BLACK);
  black_self_new.reset(p.number());
  while (black_self_new.any())
  {
    const Piece piece = state.getPieceOf(black_self_new.takeOneBit());
    const int index_black_turn =
      index(true, true, piece.ptype());
    const int index_white_turn =
      index(false, true, piece.ptype());
    const int index_black_turn_old =
      index(true, false, piece.ptype());
    const int index_white_turn_old =
      index(false, false, piece.ptype());
    result[0] -= opening_table[index_black_turn_old];
    result[1] -= opening_table[index_white_turn_old];
    result[2] -= ending_table[index_black_turn_old];
    result[3] -= ending_table[index_white_turn_old];
    result[0] += opening_table[index_black_turn];
    result[1] += opening_table[index_white_turn];
    result[2] += ending_table[index_black_turn];
    result[3] += ending_table[index_white_turn];
  }

  // old without, new with
  PieceMask white_old = (~effected_mask[0]) & new_mask[0] & state.getOnBoardMask(WHITE);
  white_old.reset(p.number());
  white_old.clearBit<KING>();
  while (white_old.any())
  {
    const Piece piece = state.getPieceOf(white_old.takeOneBit());
    const bool has_support =
      new_mask[PlayerTraits<WHITE>::index].test(piece.number());
    const int index_black_turn =
      index(false, has_support, piece.ptype());
    const int index_white_turn =
      index(true, has_support, piece.ptype());
    result[0] -= opening_table[index_black_turn];
    result[1] -= opening_table[index_white_turn];
    result[2] -= ending_table[index_black_turn];
    result[3] -= ending_table[index_white_turn];
  }
  // old with, new without
  PieceMask white_new = effected_mask[0] & (~new_mask[0]) & state.getOnBoardMask(WHITE);
  white_new.reset(p.number());
  while (white_new.any())
  {
    const Piece piece = state.getPieceOf(white_new.takeOneBit());
    const bool has_support =
      effected_mask[PlayerTraits<WHITE>::index].test(piece.number());
    const int index_black_turn =
      index(false, has_support, piece.ptype());
    const int index_white_turn =
      index(true, has_support, piece.ptype());
    result[0] += opening_table[index_black_turn];
    result[1] += opening_table[index_white_turn];
    result[2] += ending_table[index_black_turn];
    result[3] += ending_table[index_white_turn];
  }
  // old with, new with, self with, self without
  PieceMask white_self_old = effected_mask[0] & new_mask[0] &
    effected_mask[1] & (~new_mask[1]) & state.getOnBoardMask(WHITE);
  white_self_old.reset(p.number());
  while (white_self_old.any())
  {
    const Piece piece = state.getPieceOf(white_self_old.takeOneBit());
    const int index_black_turn =
      index(false, false, piece.ptype());
    const int index_white_turn =
      index(true, false, piece.ptype());
    const int index_black_turn_old =
      index(false, true, piece.ptype());
    const int index_white_turn_old =
      index(true, true, piece.ptype());
    result[0] += opening_table[index_black_turn_old];
    result[1] += opening_table[index_white_turn_old];
    result[2] += ending_table[index_black_turn_old];
    result[3] += ending_table[index_white_turn_old];
    result[0] -= opening_table[index_black_turn];
    result[1] -= opening_table[index_white_turn];
    result[2] -= ending_table[index_black_turn];
    result[3] -= ending_table[index_white_turn];
  }
  // old with, new with, self without, self with
  PieceMask white_self_new = effected_mask[0] & new_mask[0] &
    (~effected_mask[1]) & new_mask[1] & state.getOnBoardMask(WHITE);
  white_self_new.reset(p.number());
  while (white_self_new.any())
  {
    const Piece piece = state.getPieceOf(white_self_new.takeOneBit());
    const int index_black_turn =
      index(false, true, piece.ptype());
    const int index_white_turn =
      index(true, true, piece.ptype());
    const int index_black_turn_old =
      index(false, false, piece.ptype());
    const int index_white_turn_old =
      index(true, false, piece.ptype());
    result[0] -= opening_table[index_black_turn];
    result[1] -= opening_table[index_white_turn];
    result[2] -= ending_table[index_black_turn];
    result[3] -= ending_table[index_white_turn];
    result[0] += opening_table[index_black_turn_old];
    result[1] += opening_table[index_white_turn_old];
    result[2] += ending_table[index_black_turn_old];
    result[3] += ending_table[index_white_turn_old];
  }

  return result;
}


osl::misc::CArray<int, 9> osl::eval::experimental::KnightHead::opening_table;
osl::misc::CArray<int, 9> osl::eval::experimental::KnightHead::ending_table;

void osl::eval::experimental::
KnightHead::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
KnightHead::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  for (int i = PtypeTraits<KNIGHT>::indexMin;
       i < PtypeTraits<KNIGHT>::indexLimit;
       ++i)
  {
    const Piece knight = state.getPieceOf(i);
    if (knight.isOnBoard() && !knight.isPromoted())
    {
      const Position up = Board_Table.nextPosition(knight.owner(),
						   knight.position(), U);
      const Piece up_piece = state.getPieceAt(up);
      if ((up_piece.isEmpty() && state.hasPieceOnStand<PAWN>(knight.owner()) &&
	   !state.isPawnMaskSet(knight.owner(), knight.position().x()) &&
	   state.countEffect(knight.owner(), up) >=
	   state.countEffect(alt(knight.owner()), up)) ||
	  (state.hasEffectByPtypeStrict<PAWN>(knight.owner(), up) &&
	   (up_piece.isEmpty() || up_piece.owner() != knight.owner()) &&
	   state.countEffect(knight.owner(), up) >
	   state.countEffect(alt(knight.owner()), up)))
      {
	const int y = knight.position().y();
	if (knight.owner() == BLACK)
	{
	  result[0] += opening_table[y - 1];
	  result[1] += ending_table[y - 1];
	}
	else
	{
	  result[0] -= opening_table[9 - y];
	  result[1] -= ending_table[9 - y];
	}
      }
    }
  }
  return result;
}


namespace osl
{
  namespace eval
  {
    namespace experimental
    {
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
      template class PtypeX<true>;
      template class PtypeX<false>;
      template class PtypeY<true>;
      template class PtypeY<false>;
      template class PawnAndEmptyAndPiece<true>;
      template class PawnAndEmptyAndPiece<false>;
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
