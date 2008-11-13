#include "osl/pieceStand.h"
#include "osl/eval/experimental/pieceStand.h"

osl::misc::CArray<int, osl::PTYPE_SIZE>
osl::eval::experimental::SimplePieceStand::table;

void osl::eval::experimental::
SimplePieceStand::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[osl::PieceStand::order[i]] = weights.value(i);
  }
}

int osl::eval::experimental::
SimplePieceStand::eval(const NumEffectState &state) const
{
  int value = 0;
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    value += table[osl::PieceStand::order[i]] *
      (state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]) -
       state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]));
  }
  return value;
}

int osl::eval::experimental::
SimplePieceStand::evalWithUpdate(const NumEffectState &state,
				 Move moved, int last_value) const
{
  if (moved.isPass())
    return last_value;
  int value = last_value;
  osl::Ptype captured = moved.capturePtype();
  if (moved.isDrop())
  {
    if (moved.player() == BLACK)
      value -= table[moved.ptype()];
    else
      value += table[moved.ptype()];
  }
  else if (captured != PTYPE_EMPTY)
  {
    if (moved.player() == BLACK)
      value += table[unpromote(captured)];
    else
      value -= table[unpromote(captured)];
  }
  return value;
}


template <bool Opening>
osl::misc::CArray<int, osl::Piece::SIZE>
osl::eval::experimental::PieceStand<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
PieceStand<Opening>::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::PieceStand<Opening>::eval(
  const osl::state::NumEffectState &state)
{
  int result = 0;
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    const int black_count =
      state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]);
    const int white_count =
      state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]);
    for (int j = 0; j < black_count; ++j)
    {
      result += table[Ptype_Table.getIndexMin(ptype) + j];
    }
    for (int j = 0; j < white_count; ++j)
    {
      result -= table[Ptype_Table.getIndexMin(ptype) + j];
    }
  }
  return result;
}



template <bool Opening>
osl::misc::CArray<int, 21>
osl::eval::experimental::NonPawnPieceStand<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
NonPawnPieceStand<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::
NonPawnPieceStand<Opening>::eval(int black_count, int white_count)
{
  return table[black_count] - table[white_count];
}


osl::misc::CArray<int, 5625> osl::eval::experimental::NonPawnPieceStandCombination::opening_table;
osl::misc::CArray<int, 5625> osl::eval::experimental::NonPawnPieceStandCombination::ending_table;

void osl::eval::experimental::
NonPawnPieceStandCombination::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}


osl::misc::CArray<int, 2> osl::eval::experimental::
NonPawnPieceStandCombination::eval(const NumEffectState &state)
{
  const int black_index = index(state.countPiecesOnStand<ROOK>(BLACK),
				state.countPiecesOnStand<BISHOP>(BLACK),
				state.countPiecesOnStand<GOLD>(BLACK),
				state.countPiecesOnStand<SILVER>(BLACK),
				state.countPiecesOnStand<KNIGHT>(BLACK),
				state.countPiecesOnStand<LANCE>(BLACK));
  const int white_index = index(state.countPiecesOnStand<ROOK>(WHITE),
				state.countPiecesOnStand<BISHOP>(WHITE),
				state.countPiecesOnStand<GOLD>(WHITE),
				state.countPiecesOnStand<SILVER>(WHITE),
				state.countPiecesOnStand<KNIGHT>(WHITE),
				state.countPiecesOnStand<LANCE>(WHITE));
  CArray<int, 2> result;
  result[0] = opening_table[black_index] - opening_table[white_index];
  result[1] = ending_table[black_index] - ending_table[white_index];
  return result;
}

osl::misc::CArray<int, 2> osl::eval::experimental::
NonPawnPieceStandCombination::evalWithUpdate(const NumEffectState &state,
					     Move moved,
					     const CArray<int, 2> &last_value)
{
  if (!moved.isDrop() && moved.capturePtype() == PTYPE_EMPTY)
  {
    return last_value;
  }
  return eval(state);
}


osl::misc::CArray<int, 44> osl::eval::experimental::NonPawnPieceStandTurn::opening_table;
osl::misc::CArray<int, 44> osl::eval::experimental::NonPawnPieceStandTurn::ending_table;

void osl::eval::experimental::
NonPawnPieceStandTurn::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 4> osl::eval::experimental::
NonPawnPieceStandTurn::eval(const NumEffectState &state)
{
  CArray<int, 4> result;
  result.fill(0);
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    if (ptype == PAWN)
      continue;
    const int black_count =
      state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]);
    const int white_count =
      state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]);
    for (int j = 0; j < black_count; ++j)
    {
      const int index_black = index(BLACK, BLACK, ptype, j);
      const int index_white = index(BLACK, WHITE, ptype, j);
      result[0] += opening_table[index_black];
      result[1] += opening_table[index_white];
      result[2] += ending_table[index_black];
      result[3] += ending_table[index_white];
    }
    for (int j = 0; j < white_count; ++j)
    {
      const int index_black = index(WHITE, BLACK, ptype, j);
      const int index_white = index(WHITE, WHITE, ptype, j);
      result[0] -= opening_table[index_black];
      result[1] -= opening_table[index_white];
      result[2] -= ending_table[index_black];
      result[3] -= ending_table[index_white];
    }
  }
  return result;
}

osl::misc::CArray<int, 4> osl::eval::experimental::
NonPawnPieceStandTurn::evalWithUpdate(
  const NumEffectState &state,
  Move moved, const CArray<int, 4> &last_value)
{
  if (!moved.isDrop() && moved.capturePtype() == PTYPE_EMPTY)
    return last_value;

  CArray<int, 4> result = last_value;
  if (moved.isDrop())
  {
    const Ptype ptype = moved.ptype();
    if (ptype == PAWN)
    {
      return last_value;
    }
    const int count =
      state.countPiecesOnStand(moved.player(), moved.ptype());
    const int index_black = index(moved.player(), BLACK, moved.ptype(), count);
    const int index_white = index(moved.player(), WHITE, moved.ptype(), count);
    result[0] -= opening_table[index_black] * (moved.player() == BLACK ? 1 : -1);
    result[1] -= opening_table[index_white] * (moved.player() == BLACK ? 1 : -1);
    result[2] -= ending_table[index_black] * (moved.player() == BLACK ? 1 : -1);
    result[3] -= ending_table[index_white] * (moved.player() == BLACK ? 1 : -1);
  }
  if (moved.capturePtype() != PTYPE_EMPTY &&
      unpromote(moved.capturePtype()) != PAWN)
  {
    Ptype ptype = unpromote(moved.capturePtype());
    const int count = state.countPiecesOnStand(moved.player(), ptype) - 1;
    const int index_black = index(moved.player(), BLACK, ptype, count);
    const int index_white = index(moved.player(), WHITE, ptype, count);
    result[0] += opening_table[index_black] * (moved.player() == BLACK ? 1 : -1);
    result[1] += opening_table[index_white] * (moved.player() == BLACK ? 1 : -1);
    result[2] += ending_table[index_black] * (moved.player() == BLACK ? 1 : -1);
    result[3] += ending_table[index_white] * (moved.player() == BLACK ? 1 : -1);
  }
  return result;
}


osl::misc::CArray<int, 360> osl::eval::experimental::PieceStandY::opening_y_attack_table;
osl::misc::CArray<int, 360> osl::eval::experimental::PieceStandY::opening_y_defense_table;;
osl::misc::CArray<int, 360> osl::eval::experimental::PieceStandY::ending_y_attack_table;
osl::misc::CArray<int, 360> osl::eval::experimental::PieceStandY::ending_y_defense_table;;

void osl::eval::experimental::
PieceStandY::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_y_attack_table[i] = weights.value(i);
    opening_y_defense_table[i] = weights.value(i + ONE_DIM);
    ending_y_attack_table[i] = weights.value(i + ONE_DIM * 2);
    ending_y_defense_table[i] = weights.value(i + ONE_DIM * 3);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
PieceStandY::eval(const NumEffectState &state)
{
  CArray<int, 2> result;
  result.fill(0);
  const CArray<Position,2> kings = {{ 
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    const int black_count =
      state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]);
    const int white_count =
      state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]);
    if (black_count > white_count)
    {
      for (int j = white_count; j < black_count; ++j)
      {
	const int attack_index = index(ptype, BLACK, kings[WHITE], j);
	const int defense_index = index(ptype, BLACK, kings[BLACK], j);
	result[0] += opening_y_attack_table[attack_index] +
	  opening_y_defense_table[defense_index];
	result[1] += ending_y_attack_table[attack_index] +
	  ending_y_defense_table[defense_index];
      }
    }
    else if (black_count < white_count)
    {
      for (int j = black_count; j < white_count; ++j)
      {
	const int attack_index = index(ptype, WHITE, kings[BLACK], j);
	const int defense_index = index(ptype, WHITE, kings[WHITE], j);
	result[0] -= (opening_y_attack_table[attack_index] +
		      opening_y_defense_table[defense_index]);
	result[1] -= (ending_y_attack_table[attack_index] +
		      ending_y_defense_table[defense_index]);
      }
    }
  }
  return result;
}

#include <iostream>
osl::misc::CArray<int, 2> osl::eval::experimental::
PieceStandY::evalWithUpdate(
  const NumEffectState &state,
  Move moved, const CArray<int, 2> &last_value)
{
  if (moved.ptype() == KING)
    return eval(state);

  CArray<int, 2> result = last_value;
  if (moved.isDrop())
  {
    const Ptype ptype = moved.ptype();
    const int count =
      state.countPiecesOnStand(moved.player(), ptype);
    const int attack_index = index(ptype, moved.player(),
				   state.getKingPosition(alt(moved.player())),
				   count);
    const int defense_index = index(ptype, moved.player(),
				    state.getKingPosition(moved.player()),
				    count); 
    if (moved.player() == BLACK)
    {
      result[0] -= (opening_y_attack_table[attack_index] +
		     opening_y_defense_table[defense_index]);
      result[1] -= (ending_y_attack_table[attack_index] +
		    ending_y_defense_table[defense_index]);
    }
    else
    {
      result[0] += (opening_y_attack_table[attack_index] +
		     opening_y_defense_table[defense_index]);
      result[1] += (ending_y_attack_table[attack_index] +
		    ending_y_defense_table[defense_index]);
    }
  }
  if (moved.capturePtype() != PTYPE_EMPTY)
  {
    Ptype ptype = unpromote(moved.capturePtype());
    const int count = state.countPiecesOnStand(moved.player(), ptype) - 1;
    const int attack_index = index(ptype, moved.player(),
				   state.getKingPosition(alt(moved.player())),
				   count);
    const int defense_index = index(ptype, moved.player(),
				    state.getKingPosition(moved.player()),
				    count);
    if (moved.player() == BLACK)
    {
      result[0] -= (opening_y_attack_table[attack_index] +
		     opening_y_defense_table[defense_index]);
      result[1] -= (ending_y_attack_table[attack_index] +
		    ending_y_defense_table[defense_index]);
    }
    else
    {
      result[0] += (opening_y_attack_table[attack_index] +
		     opening_y_defense_table[defense_index]);
      result[1] += (ending_y_attack_table[attack_index] +
		    ending_y_defense_table[defense_index]);
    }
  }
  return eval(state);
}



namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class PieceStand<true>;
      template class PieceStand<false>;
      template class NonPawnPieceStand<true>;
      template class NonPawnPieceStand<false>;
    }
  }
}
