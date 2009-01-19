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


template <int Stage>
osl::misc::CArray<int, osl::Piece::SIZE>
osl::eval::experimental::PieceStand<Stage>::table;

template <int Stage>
void osl::eval::experimental::
PieceStand<Stage>::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <int Stage>
int osl::eval::experimental::PieceStand<Stage>::eval(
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



template <int Stage>
osl::misc::CArray<int, 21>
osl::eval::experimental::NonPawnPieceStand<Stage>::table;

template <int Stage>
void osl::eval::experimental::
NonPawnPieceStand<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <int Stage>
int osl::eval::experimental::
NonPawnPieceStand<Stage>::eval(int black_count, int white_count)
{
  return table[black_count] - table[white_count];
}


osl::misc::CArray<osl::misc::CArray<int, 5625>,3> osl::eval::experimental::NonPawnPieceStandCombination::table;
osl::misc::CArray<osl::misc::CArray<int, 5625>,3> osl::eval::experimental::NonPawnPieceStandCombination::check_table;

void osl::eval::experimental::
NonPawnPieceStandCombination::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

void osl::eval::experimental::
CanCheckNonPawnPieceStandCombination::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    NonPawnPieceStandCombination::check_table[0][i] = weights.value(i);
    NonPawnPieceStandCombination::check_table[1][i] = weights.value(i + ONE_DIM);
    NonPawnPieceStandCombination::check_table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
NonPawnPieceStandCombination::eval(const NumEffectState &state,
				   const CArray<bool, 2> &can_check)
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
  CArray<int, EvalStages> result; result.fill(0);
  result[0] = table[0][black_index] - table[0][white_index];
#ifdef ADD_MIDEVAL
  result[1] = table[1][black_index] - table[1][white_index];
  result[2] = table[2][black_index] - table[2][white_index];
#else
  result[1] = table[2][black_index] - table[2][white_index];
#endif
  if (can_check[PlayerTraits<WHITE>::index])
  {
    result[0] += check_table[0][black_index];
#ifdef ADD_MIDEVAL
    result[1] += check_table[1][black_index];
    result[2] += check_table[2][black_index];
#else
    result[1] += check_table[2][black_index];
#endif
  }
  if (can_check[PlayerTraits<BLACK>::index])
  {
    result[0] -= check_table[0][white_index];
#ifdef ADD_MIDEVAL
    result[1] -= check_table[1][white_index];
    result[2] -= check_table[2][white_index];
#else
    result[1] -= check_table[2][white_index];
#endif
  }
  return result;
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
NonPawnPieceStandCombination::evalWithUpdate(
  const NumEffectState &state,
  Move moved,
  const CArray<int, EvalStages> &last_value,
  const CArray<bool, 2> &could_check,
  const CArray<bool, 2> &can_check)
{
  if (!moved.isDrop() && moved.capturePtype() == PTYPE_EMPTY &&
      could_check[0] == can_check[0] && could_check[1] == can_check[1])
  {
    return last_value;
  }
  return eval(state, can_check);
}


osl::misc::CArray<osl::misc::CArray<int, 44>,osl::NStages> osl::eval::experimental::NonPawnPieceStandTurn::table;

void osl::eval::experimental::
NonPawnPieceStandTurn::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

void osl::eval::experimental::
NonPawnPieceStandTurn::eval(const NumEffectState &state, PairEvalStage& result)
{
  result = PairEvalStage();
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
      result[0][BLACK] += table[0][index_black];
      result[0][WHITE] += table[0][index_white];
#ifdef ADD_MIDEVAL
      result[1][BLACK] += table[1][index_black];
      result[1][WHITE] += table[1][index_white];
#endif
      result[EndgameIndex][BLACK] += table[2][index_black];
      result[EndgameIndex][WHITE] += table[2][index_white];
    }
    for (int j = 0; j < white_count; ++j)
    {
      const int index_black = index(WHITE, BLACK, ptype, j);
      const int index_white = index(WHITE, WHITE, ptype, j);
      result[0][BLACK] -= table[0][index_black];
      result[0][WHITE] -= table[0][index_white];
#ifdef ADD_MIDEVAL
      result[1][BLACK] -= table[1][index_black];
      result[1][WHITE] -= table[1][index_white];
#endif
      result[EndgameIndex][BLACK] -= table[2][index_black];
      result[EndgameIndex][WHITE] -= table[2][index_white];
    }
  }
}

void osl::eval::experimental::
NonPawnPieceStandTurn::evalWithUpdateBang(
  const NumEffectState &state,
  Move moved, PairEvalStage &result)
{
  if (!moved.isDrop() && moved.capturePtype() == PTYPE_EMPTY)
    return;

  if (moved.isDrop())
  {
    const Ptype ptype = moved.ptype();
    if (ptype == PAWN)
      return;
    const int count =
      state.countPiecesOnStand(moved.player(), moved.ptype());
    const int index_black = index(moved.player(), BLACK, moved.ptype(), count);
    const int index_white = index(moved.player(), WHITE, moved.ptype(), count);
    result[0][BLACK] -= table[0][index_black] * (moved.player() == BLACK ? 1 : -1);
    result[0][WHITE] -= table[0][index_white] * (moved.player() == BLACK ? 1 : -1);
#ifdef ADD_MIDEVAL
    result[1][BLACK] -= table[1][index_black] * (moved.player() == BLACK ? 1 : -1);
    result[1][WHITE] -= table[1][index_white] * (moved.player() == BLACK ? 1 : -1);
#endif
    result[EndgameIndex][BLACK] -= table[2][index_black] * (moved.player() == BLACK ? 1 : -1);
    result[EndgameIndex][WHITE] -= table[2][index_white] * (moved.player() == BLACK ? 1 : -1);
  }
  if (moved.capturePtype() != PTYPE_EMPTY &&
      unpromote(moved.capturePtype()) != PAWN)
  {
    Ptype ptype = unpromote(moved.capturePtype());
    const int count = state.countPiecesOnStand(moved.player(), ptype) - 1;
    const int index_black = index(moved.player(), BLACK, ptype, count);
    const int index_white = index(moved.player(), WHITE, ptype, count);
    result[0][BLACK] += table[0][index_black] * (moved.player() == BLACK ? 1 : -1);
    result[0][WHITE] += table[0][index_white] * (moved.player() == BLACK ? 1 : -1);
#ifdef ADD_MIDEVAL
    result[1][BLACK] += table[1][index_black] * (moved.player() == BLACK ? 1 : -1);
    result[1][WHITE] += table[1][index_white] * (moved.player() == BLACK ? 1 : -1);
#endif
    result[EndgameIndex][BLACK] += table[2][index_black] * (moved.player() == BLACK ? 1 : -1);
    result[EndgameIndex][WHITE] += table[2][index_white] * (moved.player() == BLACK ? 1 : -1);
  }
}


osl::misc::CArray<osl::misc::CArray<int, 360>,osl::NStages> osl::eval::experimental::PieceStandY::y_attack_table;
osl::misc::CArray<osl::misc::CArray<int, 360>,osl::NStages> osl::eval::experimental::PieceStandY::y_defense_table;;
osl::misc::CArray<osl::misc::CArray<int, 9*7*19>,osl::NStages> osl::eval::experimental::PieceStandY::y_attack_table_sum;
osl::misc::CArray<osl::misc::CArray<int, 9*7*19>,osl::NStages> osl::eval::experimental::PieceStandY::y_defense_table_sum;

void osl::eval::experimental::
PieceStandY::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
    {
      y_attack_table[0][i] = weights.value(i);
      y_defense_table[0][i] = weights.value(i + ONE_DIM);
#ifdef ADD_MIDEVAL
      y_attack_table[1][i] = weights.value(i + ONE_DIM * 2);
      y_defense_table[1][i] = weights.value(i + ONE_DIM * 3);
#endif
      y_attack_table[2][i] = weights.value(i + ONE_DIM * 2 * EndgameIndex);
      y_defense_table[2][i] = weights.value(i + ONE_DIM * 2 * EndgameIndex + ONE_DIM);
    }
  for (int i=0;i<7;i++){
    Ptype ptype=osl::PieceStand::order[i];
    int ptypeSize=Ptype_Table.getIndexLimit(ptype)-Ptype_Table.getIndexMin(ptype);
    for(int king_y=1;king_y<=9;king_y++){
      CArray<int,NStages> attack_sum, defense_sum;
      attack_sum.fill(0);
      defense_sum.fill(0);
      for(int count=0;count<=ptypeSize;count++){
	int oldIndex=(king_y - 1) * 40 + Ptype_Table.getIndexMin(ptype) + count;
	int newIndex=(king_y - 1) * 7*19 + i*19 + count;
	for (int i=0; i<NStages; ++i) {
	  y_attack_table_sum[i][newIndex]=attack_sum[i];
	  y_defense_table_sum[i][newIndex]=defense_sum[i];
	}
	if(count==ptypeSize) break;
	for (int i=0; i<NStages; ++i) {
	  attack_sum[i] += y_attack_table[i][oldIndex];
	  defense_sum[i] += y_defense_table[i][oldIndex];
	}
      }
    }
  }
}

inline 
void osl::eval::experimental::PieceStandY::updateResult(osl::state::NumEffectState const& state,osl::misc::CArray<int, EvalStages> &result,int i, osl::Ptype ptype, osl::misc::CArray<osl::Position,2> const&kings)
{
  const int black_count = state.countPiecesOnStand(BLACK, ptype);
  const int white_count = state.countPiecesOnStand(WHITE, ptype);
  if (black_count > white_count)
  {
    const int attack_index_1 = PieceStandY::index(i, BLACK, kings[WHITE], black_count);
    const int attack_index_2 = PieceStandY::index(i, BLACK, kings[WHITE], white_count);
    const int defense_index_1 = PieceStandY::index(i, BLACK, kings[BLACK], black_count);
    const int defense_index_2 = PieceStandY::index(i, BLACK, kings[BLACK], white_count);
    CArray<int,EvalStages> val = {{
      y_attack_table_sum[0][attack_index_1] - y_attack_table_sum[0][attack_index_2] +
      y_defense_table_sum[0][defense_index_1] - y_defense_table_sum[0][defense_index_2],
#ifdef ADD_MIDEVAL
      y_attack_table_sum[1][attack_index_1] - y_attack_table_sum[1][attack_index_2] +
      y_defense_table_sum[1][defense_index_1] - y_defense_table_sum[1][defense_index_2],
#endif
      y_attack_table_sum[2][attack_index_1] - y_attack_table_sum[2][attack_index_2] +
      y_defense_table_sum[2][defense_index_1] - y_defense_table_sum[2][defense_index_2]
    }};
    for (int i=0; i<EvalStages; ++i)
      result[i] += val[i];
  }
  else if (black_count < white_count)
  {
    const int attack_index_1 = PieceStandY::index(i, WHITE, kings[BLACK], white_count);
    const int attack_index_2 = PieceStandY::index(i, WHITE, kings[BLACK], black_count);
    const int defense_index_1 = PieceStandY::index(i, WHITE, kings[WHITE], white_count);
    const int defense_index_2 = PieceStandY::index(i, WHITE, kings[WHITE], black_count);
    CArray<int,EvalStages> val = {{
      y_attack_table_sum[0][attack_index_1] - y_attack_table_sum[0][attack_index_2] +
      y_defense_table_sum[0][defense_index_1] - y_defense_table_sum[0][defense_index_2],
#ifdef ADD_MIDEVAL
      y_attack_table_sum[1][attack_index_1] - y_attack_table_sum[1][attack_index_2] +
      y_defense_table_sum[1][defense_index_1] - y_defense_table_sum[1][defense_index_2],
#endif
      y_attack_table_sum[2][attack_index_1] - y_attack_table_sum[2][attack_index_2] +
      y_defense_table_sum[2][defense_index_1] - y_defense_table_sum[2][defense_index_2]
    }};
    for (int i=0; i<EvalStages; ++i)
      result[i] -= val[i];
  }
}


osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
PieceStandY::eval(const NumEffectState &state)
{
  CArray<int, EvalStages> result;
  result.fill(0);
  const CArray<Position,2> kings = {{ 
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  updateResult(state,result,0,ROOK,kings);
  updateResult(state,result,1,BISHOP,kings);
  updateResult(state,result,2,GOLD,kings);
  updateResult(state,result,3,SILVER,kings);
  updateResult(state,result,4,KNIGHT,kings);
  updateResult(state,result,5,LANCE,kings);
  updateResult(state,result,6,PAWN,kings);
  return result;
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
PieceStandY::evalWithUpdate(
  const NumEffectState &state,
  Move moved, const CArray<int, EvalStages> &last_value)
{
  if (moved.ptype() == KING)
    return eval(state);

  CArray<int, EvalStages> result = last_value;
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
    CArray<int, EvalStages> val = {{
      (y_attack_table[0][attack_index] +
       y_defense_table[0][defense_index]),
#ifdef ADD_MIDEVAL
      (y_attack_table[1][attack_index] +
       y_defense_table[1][defense_index]),
#endif
      (y_attack_table[2][attack_index] +
       y_defense_table[2][defense_index])
    }};    
    if (moved.player() == BLACK)
    {
      for (int i=0; i<EvalStages; ++i)
	result[i] -= val[i];
    }
    else
    {
      for (int i=0; i<EvalStages; ++i)
	result[i] += val[i];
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
    CArray<int, EvalStages> val = {{
      (y_attack_table[0][attack_index] +
       y_defense_table[0][defense_index]),
#ifdef ADD_MIDEVAL
      (y_attack_table[1][attack_index] +
       y_defense_table[1][defense_index]),
#endif
      (y_attack_table[2][attack_index] +
       y_defense_table[2][defense_index])
    }};    
    if (moved.player() == BLACK)
    {
      for (int i=0; i<EvalStages; ++i)
	result[i] -= val[i];
    }
    else
    {
      for (int i=0; i<EvalStages; ++i)
	result[i] += val[i];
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
      template class PieceStand<0>;
      template class PieceStand<1>;
      template class PieceStand<2>;
      template class NonPawnPieceStand<0>;
      template class NonPawnPieceStand<1>;
      template class NonPawnPieceStand<2>;
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
