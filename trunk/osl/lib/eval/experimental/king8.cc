#include "osl/eval/experimental/king8.h"
#include "osl/checkmate/king8Info.h"

template <bool Opening>
osl::misc::CArray<int, 32> osl::eval::experimental::King8EffectEmptyPosition<Opening>::table;
template <bool Opening>
osl::misc::CArray<int, 32> osl::eval::experimental::King8EffectDefensePosition<Opening>::table;

osl::misc::CArray<int, 32> osl::eval::experimental::King8Effect::empty_table;
osl::misc::CArray<int, 32> osl::eval::experimental::King8Effect::defense_table;
osl::misc::CArray<int, 288> osl::eval::experimental::King8Effect::empty_y_table;
osl::misc::CArray<int, 288> osl::eval::experimental::King8Effect::defense_y_table;

void osl::eval::experimental::
King8Effect::setUp(const Weights &weights)
{
  for (size_t i = 0; i < empty_table.size(); ++i)
  {
    empty_table[i] = weights.value(i);
  }
  for (size_t i = 0; i < defense_table.size(); ++i)
  {
    defense_table[i] = weights.value(i + empty_table.size());
  }
  for (size_t i = 0; i < empty_y_table.size(); ++i)
  {
    empty_y_table[i] = weights.value(i + empty_table.size() +
				     defense_table.size());
  }
  for (size_t i = 0; i < defense_y_table.size(); ++i)
  {
    defense_y_table[i] = weights.value(i + empty_table.size() +
				       defense_table.size() +
				       empty_y_table.size());
  }
}

int osl::eval::experimental::King8Effect::eval(
  const osl::state::NumEffectState &state)
{
  int result = 0;
  const Piece black_king = state.getKingPiece<BLACK>();
  const Piece white_king = state.getKingPiece<WHITE>();
  for (int i = UL; i <= DR; ++i)
  {
    const Direction dir = static_cast<Direction>(i);
    {
      EffectState empty, defense;
      effectState(state, BLACK, dir, empty, defense);
      if (empty != NOT_EMPTY)
      {
	result -= empty_table[index(dir, empty)];
	result -= empty_y_table[indexY(black_king, dir, empty)];
      }
      if (defense != NOT_EMPTY)
      {
	result -= defense_table[index(dir, defense)];
	result -= defense_y_table[indexY(black_king, dir, defense)];
      }
    }
    {
      EffectState empty, defense;
      effectState(state, WHITE, dir, empty, defense);
      if (empty != NOT_EMPTY)
      {
	result += empty_table[index(dir, empty)];
	result += empty_y_table[indexY(white_king, dir, empty)];
      }
      if (defense != NOT_EMPTY)
      {
	result += defense_table[index(dir, defense)];
	result += defense_y_table[indexY(white_king, dir, defense)];
      }
    }
  }
  return result;
}

int osl::eval::experimental::
King8Effect::index(const Direction dir,
		   EffectState state)
{
  return (dir * 4 + state);
}

int osl::eval::experimental::
King8Effect::indexY(Piece king,
		    const Direction dir,
		    EffectState state)
{
  const int y = ((king.owner() == BLACK) ?
		 king.position().y() : 10 - king.position().y());
  return (dir * 4 + state) * 9 + y - 1;
}



void osl::eval::experimental::
King8Effect::effectState(const NumEffectState &state,
			 const Player defenseP,
			 const Direction dir,
			 EffectState &empty,
			 EffectState &defense)
{
  const Position target =
    Board_Table.nextPosition(defenseP,
			     state.getKingPosition(defenseP),
			     dir);
  if (!state.getPieceAt(target).isEmpty())
  {
    empty = defense = NOT_EMPTY;
    return;
  }
  const int attack_count = state.countEffect(alt(defenseP), target);
  const int defense_count = state.countEffect(defenseP, target);
  if (attack_count == 0)
  {
    empty = NO_EFFECT;
    defense = NO_EFFECT;
  }
  else if (defense_count == 1)
  {
    empty = MORE_EFFECT_KING_ONLY;
  }
  else if (attack_count >= defense_count)
  {
    empty = MORE_EFFECT;
  }
  else
  {
    empty = LESS_EFFECT;
  }
  if (defense_count == 1 && attack_count > defense_count)
  {
    defense = MORE_EFFECT_KING_ONLY;
  }
  else if (attack_count > defense_count)
  {
    defense = MORE_EFFECT;
  }
  else
  {
    defense = LESS_EFFECT;
  }
}



struct osl::eval::experimental::King8EffectBase::
    MakeEffectStateSimple
{
  EffectState operator()(const NumEffectState &state,
			 const Player defense,
			 const Direction dir) const
  {
    const Position target =
      Board_Table.nextPosition(defense,
			       state.getKingPosition(defense),
			       dir);
    if (!state.getPieceAt(target).isEmpty())
      return NOT_EMPTY;
	
    const int attack_count = state.countEffect(alt(defense), target);
    if (attack_count == 0)
      return NO_EFFECT;
    const int defense_count = state.countEffect(defense, target);
    if (defense_count == 1)
      return MORE_EFFECT_KING_ONLY;
    else if (attack_count >= defense_count)
      return MORE_EFFECT;
    else
      return LESS_EFFECT;
  }
};

struct osl::eval::experimental::King8EffectBase::
    MakeEffectStateDefense
{
  EffectState operator()(const NumEffectState &state,
			 const Player defense,
			 const Direction dir) const
  {
    const Position target =
      Board_Table.nextPosition(defense,
			       state.getKingPosition(defense),
			       dir);
    if (!state.getPieceAt(target).isOnBoardByOwner(defense))
      return NOT_EMPTY;

    const int attack_count = state.countEffect(alt(defense), target);
    if (attack_count == 0)
      return NO_EFFECT;

    const int defense_count = state.countEffect(defense, target);
    if (defense_count == 1 && attack_count > defense_count)
      return MORE_EFFECT_KING_ONLY;
    else if (attack_count > defense_count)
      return MORE_EFFECT;
    else
      return LESS_EFFECT;
  }
};

template <class MakeEffectState>
const osl::CArray<int,2>
#ifdef __GNUC__
__attribute__ ((used))
#endif
 osl::eval::experimental::
King8EffectBase::evalCommon(const osl::state::NumEffectState &state, const table_t& table)
{
  MakeEffectState f;
  CArray<int,2> result = {{0, 0}};
  for (int i = UL; i <= DR; ++i)
  {
    const Direction dir = static_cast<Direction>(i);
    const EffectState black_effect_state = f(state, BLACK, dir);
    if (black_effect_state != NOT_EMPTY)
    {
      result[0] -= table[index(dir, black_effect_state)];
    }
    const EffectState white_effect_state = f(state, WHITE, dir);
    if (white_effect_state != NOT_EMPTY)
    {
      result[1] += table[index(dir, white_effect_state)];
    }
  }

  return result;
}

template <class MakeEffectState>
const osl::CArray<int,2>
#ifdef __GNUC__
__attribute__ ((used))
#endif
 osl::eval::experimental::
King8EffectBase::evalWithUpdateCommon(const osl::state::NumEffectState &new_state, Move last_move, 
				      const CArray<int,2>& last_value, const table_t& table)
{
  CArray<int,2> result = last_value;
  MakeEffectState f;
  BoardMask mask = new_state.changedEffects();
  mask.set(last_move.to()); mask.set(last_move.from());
  for (int z=0; z<2; ++z) 
  {
    const Player pl = indexToPlayer(z);
    const Position king = new_state.getKingPosition(pl);
    bool update = mask.anyInRange(Board_Mask_Table3x3.mask(king));
    if (! update) 
      continue;
    result[z] = 0;
    for (int i = UL; i <= DR; ++i)
    {
      const Direction dir = static_cast<Direction>(i);
      const EffectState effect_state = f(new_state, pl, dir);
      if (effect_state != NOT_EMPTY)
      {
	result[z] -= table[index(dir, effect_state)];
      }
    }
    if (z == 1)
      result[1] = -result[1];
  }
  return result;
}

template <class MakeEffectState>
inline
std::pair<osl::CArray<int,2>, osl::CArray<int,2> > osl::eval::experimental::
King8EffectBase::evalWithUpdateCommon(const osl::state::NumEffectState &new_state, Move last_move, 
				      const CArray<int,2>& last_value_o, const CArray<int,2>& last_value_e, 
				      const table_t& table_o, const table_t& table_e)
{
  CArray<int,2> result_o = last_value_o, result_e = last_value_e;
  MakeEffectState f;
  BoardMask mask = new_state.changedEffects();
  mask.set(last_move.to()); mask.set(last_move.from());
  for (int z=0; z<2; ++z) 
  {
    const Player pl = indexToPlayer(z);
    const Position king = new_state.getKingPosition(pl);
    bool update = mask.anyInRange(Board_Mask_Table3x3.mask(king));
    if (! update) 
      continue;
    result_o[z] = result_e[z] = 0;
    for (int i = UL; i <= DR; ++i)
    {
      const Direction dir = static_cast<Direction>(i);
      const EffectState effect_state = f(new_state, pl, dir);
      if (effect_state != NOT_EMPTY)
      {
	result_o[z] -= table_o[index(dir, effect_state)];
	result_e[z] -= table_e[index(dir, effect_state)];
      }
    }
    if (z == 1) 
    {
      result_o[1] = -result_o[1];
      result_e[1] = -result_e[1];
    }
  }
  return std::make_pair(result_o, result_e);
}

template <bool Opening>
void osl::eval::experimental::
King8EffectEmptyPosition<Opening>::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
const osl::CArray<int,2> osl::eval::experimental::
King8EffectEmptyPosition<Opening>::eval(const osl::state::NumEffectState &state)
{
  return evalCommon<MakeEffectStateSimple>(state, table);
}
template <bool Opening>
const osl::CArray<int,2> osl::eval::experimental::
King8EffectEmptyPosition<Opening>::evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
					  const CArray<int,2>& last_value)
{
  return evalWithUpdateCommon<MakeEffectStateSimple>
    (new_state, last_move, last_value, table);
}

std::pair<osl::CArray<int,2>, osl::CArray<int,2> >
osl::eval::experimental::King8EffectEmptyPositionBoth::
evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
	       const CArray<int,2>& last_value_opening,
	       const CArray<int,2>& last_value_ending)
{
  return evalWithUpdateCommon<MakeEffectStateSimple>
    (new_state, last_move, last_value_opening, last_value_ending, 
     King8EffectEmptyPosition<true>::table, King8EffectEmptyPosition<false>::table);
}	


template <bool Opening>
void osl::eval::experimental::
King8EffectDefensePosition<Opening>::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}
template <bool Opening>
const osl::CArray<int,2> osl::eval::experimental::
King8EffectDefensePosition<Opening>::eval(const osl::state::NumEffectState &state)
{
  return evalCommon<MakeEffectStateDefense>(state, table);
}
template <bool Opening>
const osl::CArray<int,2> osl::eval::experimental::
King8EffectDefensePosition<Opening>::evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
					  const CArray<int,2>& last_value)
{
  return evalWithUpdateCommon<MakeEffectStateDefense>
    (new_state, last_move, last_value, table);
}


std::pair<osl::CArray<int,2>, osl::CArray<int,2> >
osl::eval::experimental::King8EffectDefensePositionBoth::
evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
	       const CArray<int,2>& last_value_opening,
	       const CArray<int,2>& last_value_ending)
{
  return evalWithUpdateCommon<MakeEffectStateDefense>
    (new_state, last_move, last_value_opening, last_value_ending, 
     King8EffectDefensePosition<true>::table, King8EffectDefensePosition<false>::table);
}	



osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::base_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::u_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::d_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::l_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::r_table;

osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::base_defense_piece_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::u_defense_piece_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::d_defense_piece_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::l_defense_piece_table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectAll::ONE_DIM>
osl::eval::experimental::King8EffectAll::r_defense_piece_table;

void osl::eval::experimental::
King8EffectAll::setUp(const Weights &weights)
{
  base_table.fill(0);
  u_table.fill(0);
  d_table.fill(0);
  l_table.fill(0);
  r_table.fill(0);
  base_defense_piece_table.fill(0);
  u_defense_piece_table.fill(0);
  d_defense_piece_table.fill(0);
  l_defense_piece_table.fill(0);
  r_defense_piece_table.fill(0);
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    base_table[i] = weights.value(i);
    u_table[i] = weights.value(i+ONE_DIM);
    d_table[i] = weights.value(i+ONE_DIM*2);
    l_table[i] = weights.value(i+ONE_DIM*3);
    r_table[i] = weights.value(i+ONE_DIM*4);
    base_defense_piece_table[i] = weights.value(i+ONE_DIM*5);
    u_defense_piece_table[i] = weights.value(i+ONE_DIM*6);
    d_defense_piece_table[i] = weights.value(i+ONE_DIM*7);
    l_defense_piece_table[i] = weights.value(i+ONE_DIM*8);
    r_defense_piece_table[i] = weights.value(i+ONE_DIM*9);
  }
}

void
osl::eval::experimental::King8EffectAll::effectState(
  const NumEffectState &state,
  const Player defense,
  const Direction dir,
  EffectState &empty, EffectState &defense_effect)
{
  empty = NOT_EMPTY;
  defense_effect = NOT_EMPTY;
  const Position target =
    Board_Table.nextPosition(defense,
			     state.getKingPosition(defense),
			     dir);
  const Piece piece = state.getPieceAt(target);
  if (!target.isOnBoard() ||
      piece.isOnBoardByOwner(alt(defense)))
    return;

  const int attack_count = state.countEffect(alt(defense), target);
  const int defense_count = state.countEffect(defense, target);

  if (piece.isEmpty())
  {
    if (attack_count == 0)
      empty = NO_EFFECT;
    else if (defense_count == 1)
      empty = MORE_EFFECT_KING_ONLY;
    else if (attack_count >= defense_count)
      empty = MORE_EFFECT;
    else
      empty = LESS_EFFECT;
  }
  else
  {
    if (attack_count == 0)
      defense_effect = NO_EFFECT;
    else if (defense_count == 1 && attack_count > defense_count)
      defense_effect = MORE_EFFECT_KING_ONLY;
    else if (attack_count > defense_count)
      defense_effect = MORE_EFFECT;
    else
      defense_effect = LESS_EFFECT;
  }
}

int osl::eval::experimental::
King8EffectAll::index(const Direction dir, EffectState state)
{
  return dir * 4 + state;
}

int osl::eval::experimental::
King8EffectAll::eval(const osl::state::NumEffectState &state,
		     PieceMask /*black_mask*/, PieceMask /*white_mask*/)
{
  int result = 0;
  osl::checkmate::King8Info black_king = state.king8Info(BLACK);
  const int black_liberty = black_king.liberty();
  const bool black_u_blocked =
    (black_liberty & ((DirectionTraits<UL>::mask |
		       DirectionTraits<U>::mask |
		       DirectionTraits<UR>::mask))) == 0;
  const bool black_d_blocked =
    (black_liberty & ((DirectionTraits<DL>::mask |
		       DirectionTraits<D>::mask |
		       DirectionTraits<DR>::mask))) == 0;
  const bool black_l_blocked =
    (black_liberty & ((DirectionTraits<UL>::mask |
		       DirectionTraits<L>::mask |
		       DirectionTraits<DL>::mask))) == 0;
  const bool black_r_blocked =
    (black_liberty & ((DirectionTraits<UR>::mask |
		       DirectionTraits<R>::mask |
		       DirectionTraits<DR>::mask))) == 0;
  osl::checkmate::King8Info white_king = state.king8Info(WHITE);
  const int white_liberty = white_king.liberty();
  const bool white_u_blocked =
    (white_liberty & ((DirectionTraits<UL>::mask |
		       DirectionTraits<U>::mask |
		       DirectionTraits<UR>::mask))) == 0;
  const bool white_d_blocked =
    (white_liberty & ((DirectionTraits<DL>::mask |
		       DirectionTraits<D>::mask |
		       DirectionTraits<DR>::mask))) == 0;
  const bool white_l_blocked =
    (white_liberty & ((DirectionTraits<UL>::mask |
		       DirectionTraits<L>::mask |
		       DirectionTraits<DL>::mask))) == 0;
  const bool white_r_blocked =
    (white_liberty & ((DirectionTraits<UR>::mask |
		       DirectionTraits<R>::mask |
		       DirectionTraits<DR>::mask))) == 0;

  for (int i = UL; i <= DR; ++i)
  {
    const Direction dir = static_cast<Direction>(i);
    EffectState black_empty_effect_state,
      black_defense_effect_state;
    effectState(state, BLACK, dir,
		black_empty_effect_state, black_defense_effect_state);
    if (black_empty_effect_state != NOT_EMPTY)
    {
      const int idx = index(dir, black_empty_effect_state);
      result -= base_table[idx];
      if (black_u_blocked)
	result -= u_table[idx];
      if (black_d_blocked)
	result -= d_table[idx];
      if (black_l_blocked)
	result -= l_table[idx];
      if (black_r_blocked)
	result -= r_table[idx];
    }
    if (black_defense_effect_state != NOT_EMPTY)
    {
      const int idx = index(dir, black_defense_effect_state);
      result -= base_defense_piece_table[idx];
      if (black_u_blocked)
	result -= u_defense_piece_table[idx];
      if (black_d_blocked)
	result -= d_defense_piece_table[idx];
      if (black_l_blocked)
	result -= l_defense_piece_table[idx];
      if (black_r_blocked)
	result -= r_defense_piece_table[idx];
    }
    EffectState white_empty_effect_state,
      white_defense_effect_state;
    effectState(state, WHITE, dir,
		white_empty_effect_state, white_defense_effect_state);
    if (white_empty_effect_state != NOT_EMPTY)
    {
      const int idx = index(dir, white_empty_effect_state);
      result += base_table[idx];
      if (white_u_blocked)
	result += u_table[idx];
      if (white_d_blocked)
	result += d_table[idx];
      if (white_l_blocked)
	result += l_table[idx];
      if (white_r_blocked)
	result += r_table[idx];
    }
    if (white_defense_effect_state != NOT_EMPTY)
    {
      const int idx = index(dir, white_defense_effect_state);
      result += base_defense_piece_table[idx];
      if (white_u_blocked)
	result += u_defense_piece_table[idx];
      if (white_d_blocked)
	result += d_defense_piece_table[idx];
      if (white_l_blocked)
	result += l_defense_piece_table[idx];
      if (white_r_blocked)
	result += r_defense_piece_table[idx];
    }
  }

  return result;
}


osl::misc::CArray<osl::misc::CArray<int, osl::eval::experimental::KingXBothBlocked::ONE_DIM>,3>
osl::eval::experimental::KingXBothBlocked::table;
osl::misc::CArray<osl::misc::CArray<int, osl::eval::experimental::KingXBothBlockedY::ONE_DIM>,3>
osl::eval::experimental::KingXBothBlockedY::table;

void osl::eval::experimental::
KingXBothBlocked::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

void osl::eval::experimental::
KingXBothBlockedY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

template <int Sign>
inline
void osl::eval::experimental::
KingXBothBlocked::adjust(int index, int index_y, CArray<int,EvalStages> &out)
{
  out[0] += Sign * KingXBothBlocked::table[0][index];
  out[0] += Sign * KingXBothBlockedY::table[0][index_y];
  out[1] += Sign * KingXBothBlocked::table[1][index];
  out[1] += Sign * KingXBothBlockedY::table[1][index_y];
  out[EndgameIndex] += Sign * KingXBothBlocked::table[EndgameIndex][index];
  out[EndgameIndex] += Sign * KingXBothBlockedY::table[EndgameIndex][index_y];
}

osl::eval::experimental::EvalStagePair osl::eval::experimental::
KingXBothBlocked::eval(const NumEffectState &state)
{
  EvalStagePair result;
  result[BLACK].fill(0);
  result[WHITE].fill(0);
  King8Info black = state.king8Info(BLACK);
  if ((black.liberty() & (DirectionTraits<UL>::mask |
			  DirectionTraits<L>::mask |
			  DirectionTraits<DL>::mask |
			  DirectionTraits<UR>::mask |
			  DirectionTraits<R>::mask |
			  DirectionTraits<DR>::mask)) == 0)
  {
    const Position black_king = state.getKingPosition<BLACK>();
    adjust<1>(index(black_king),
	      indexY<BLACK>(black_king),
	      result[BLACK]);
  }

  King8Info white = state.king8Info(WHITE);
  if ((white.liberty() & (DirectionTraits<UL>::mask |
			  DirectionTraits<L>::mask |
			  DirectionTraits<DL>::mask |
			  DirectionTraits<UR>::mask |
			  DirectionTraits<R>::mask |
			  DirectionTraits<DR>::mask)) == 0)
  {
    const Position white_king = state.getKingPosition<WHITE>();
    adjust<-1>(index(white_king),
	       indexY<WHITE>(white_king),
	       result[WHITE]);
  }

  return result;
}

template <osl::Player P>
int osl::eval::experimental::KingXBlockedBase::index(
  Position king, int diff)
{
  const int king_x = king.x();
  if (P == BLACK)
  {
    const int target_x = (king_x > 5) ? 10 - king_x : king_x;
    int x_diff = diff;
    if (king_x >= 6)
      x_diff = -x_diff;
    return target_x - 1 + (x_diff == 1 ? 0 : 5);
  }
  else
  {
    const int target_x = (king_x > 5) ? 10 - king_x : king_x;
    int x_diff = diff;
    if (king_x >= 5)
      x_diff = -x_diff;
    return target_x - 1 + (x_diff == 1 ? 0 : 5);
  }
}

template <osl::Player P>
bool osl::eval::experimental::KingXBlockedBase::isBlocked(
  const NumEffectState &state,
  int diff)
{
  const Position pos = state.getKingPosition<P>();
  const int target_x = pos.x() + diff;
  for (int y = pos.y() - 1; y <= pos.y() + 1; ++y)
  {
    Position target(target_x, y);
    Piece p(state.getPieceAt(target));
    if ((!p.isEdge()) && ! p.isOnBoardByOwner<P>() &&
	!state.hasEffectBy<PlayerTraits<P>::opponent>(target))
    {
      return false;
    }
  }
  return true;
}

const osl::CArray<int,2> osl::eval::experimental::
KingXBlockedBase::eval(const osl::state::NumEffectState &state, const table_t& table)
{
  CArray<int,2> val = {{0,0}};
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  const int b = playerToIndex(BLACK), w = playerToIndex(WHITE);
  if (isBlocked<BLACK>(state, 1))
    val[b] += table[index<BLACK>(black_king, 1)];
  if (isBlocked<BLACK>(state, -1))
    val[b] += table[index<BLACK>(black_king, -1)];

  if (isBlocked<WHITE>(state, 1))
    val[w] -= table[index<WHITE>(white_king, 1)];
  if (isBlocked<WHITE>(state, -1))
    val[w] -= table[index<WHITE>(white_king, -1)];
  return val;
}

const osl::CArray<int,2> osl::eval::experimental::
KingXBlockedYBase::eval(const osl::state::NumEffectState &state,
			const table_t& table)
{
  CArray<int,2> val = {{0,0}};
  const Position black_king = state.getKingPosition<BLACK>();
  const Position white_king = state.getKingPosition<WHITE>();
  const int b = playerToIndex(BLACK), w = playerToIndex(WHITE);
  const bool black_r_blocked = KingXBlockedBase::isBlocked<BLACK>(state, 1);
  const bool black_l_blocked = KingXBlockedBase::isBlocked<BLACK>(state, -1);
  if (black_r_blocked)
    val[b] += table[index<BLACK>(black_king, 1)];
  if (black_l_blocked)
    val[b] += table[index<BLACK>(black_king, -1)];

  const bool white_r_blocked = KingXBlockedBase::isBlocked<WHITE>(state, 1);
  const bool white_l_blocked = KingXBlockedBase::isBlocked<WHITE>(state, -1);
  if (white_r_blocked)
    val[w] -= table[index<WHITE>(white_king, 1)];
  if (white_l_blocked)
    val[w] -= table[index<WHITE>(white_king, -1)];
  return val;
}

inline
std::pair<osl::CArray<int,2>,osl::CArray<int,2> > 
osl::eval::experimental::
KingXBlockedBase::evalWithUpdate(const NumEffectState &new_state, Move last_move,
				 const CArray<int,2>& last_value_o, const CArray<int,2>& last_value_e,
				 const table_t& table_o, const table_t& table_e)
{
  CArray<int,2> val_o = last_value_o;
  CArray<int,2> val_e = last_value_e;
  const Position black_king = new_state.getKingPosition<BLACK>();
  const Position white_king = new_state.getKingPosition<WHITE>();
  BoardMask mask = new_state.changedEffects();
  mask.set(last_move.from()); mask.set(last_move.to());
  if (mask.anyInRange(Board_Mask_Table3x3.mask(black_king))) 
  {
    const int b = playerToIndex(BLACK);
    val_o[b] = val_e[b]= 0;
    if (isBlocked<BLACK>(new_state, 1)) {
      val_o[b] += table_o[index<BLACK>(black_king, 1)];
      val_e[b] += table_e[index<BLACK>(black_king, 1)];
    }
    if (isBlocked<BLACK>(new_state, -1)) {
      val_o[b] += table_o[index<BLACK>(black_king, -1)];
      val_e[b] += table_e[index<BLACK>(black_king, -1)];
    }
  }
  if (mask.anyInRange(Board_Mask_Table3x3.mask(white_king)))
  {
    const int w = playerToIndex(WHITE);
    val_o[w] = val_e[w]= 0;
    if (isBlocked<WHITE>(new_state, 1)) {
      val_o[w] -= table_o[index<WHITE>(white_king, 1)];
      val_e[w] -= table_e[index<WHITE>(white_king, 1)];
    }
    if (isBlocked<WHITE>(new_state, -1)) {
      val_o[w] -= table_o[index<WHITE>(white_king, -1)];
      val_e[w] -= table_e[index<WHITE>(white_king, -1)];
    }
  }
  return std::make_pair(val_o, val_e);
}

template <int Sign>
inline
void osl::eval::experimental::
KingXBlockedYBase::adjust(int index, int index_y, CArray<int,EvalStages> &out)
{
  out[0] += Sign * KingXBlocked<0>::table[index];
  out[0] += Sign * KingXBlockedY<0>::table[index_y];
  out[1] += Sign * KingXBlocked<1>::table[index];
  out[1] += Sign * KingXBlockedY<1>::table[index_y];
  out[EndgameIndex] += Sign * KingXBlocked<2>::table[index];
  out[EndgameIndex] += Sign * KingXBlockedY<2>::table[index_y];
}


inline
void
osl::eval::experimental::
KingXBlockedYBase::evalWithUpdateBang(const NumEffectState &new_state,
				      Move last_move,
				      EvalStagePair& values)
{
  const Position black_king = new_state.getKingPosition<BLACK>();
  const Position white_king = new_state.getKingPosition<WHITE>();
  BoardMask mask = new_state.changedEffects();
  mask.set(last_move.from()); mask.set(last_move.to());
  if (mask.anyInRange(Board_Mask_Table3x3.mask(black_king))) 
  {
    values[BLACK].fill(0);
    const bool black_r_blocked = KingXBlockedBase::isBlocked<BLACK>(new_state, 1);
    const bool black_l_blocked = KingXBlockedBase::isBlocked<BLACK>(new_state, -1);
    if (black_r_blocked) {
      adjust<1>(KingXBlockedBase::index<BLACK>(black_king, 1),
		index<BLACK>(black_king, 1),
		values[BLACK]);
    }
    if (black_l_blocked) {
      adjust<1>(KingXBlockedBase::index<BLACK>(black_king, -1),
		index<BLACK>(black_king, -1),
		values[BLACK]);
    }
    if (black_r_blocked && black_l_blocked)
    {
      KingXBothBlocked::adjust<1>(KingXBothBlocked::index(black_king),
				  KingXBothBlocked::indexY<BLACK>(black_king),
				  values[BLACK]);
    }
  }
  if (mask.anyInRange(Board_Mask_Table3x3.mask(white_king)))
  {
    values[WHITE].fill(0);
    const bool white_r_blocked = KingXBlockedBase::isBlocked<WHITE>(new_state, 1);
    const bool white_l_blocked = KingXBlockedBase::isBlocked<WHITE>(new_state, -1);
    if (white_r_blocked) {
      adjust<-1>(KingXBlockedBase::index<WHITE>(white_king, 1),
		 index<WHITE>(white_king, 1),
		 values[WHITE]);
    }
    if (white_l_blocked) {
      adjust<-1>(KingXBlockedBase::index<WHITE>(white_king, -1),
		 index<WHITE>(white_king, -1),
		 values[WHITE]);
    }
    if (white_r_blocked && white_l_blocked)
    {
      KingXBothBlocked::adjust<-1>(KingXBothBlocked::index(white_king),
				  KingXBothBlocked::indexY<WHITE>(white_king),
				  values[WHITE]);
    }
  }
}

template <osl::Player P> inline
int osl::eval::experimental::KingXBlockedYBase::index(
  Position king, int diff)
{
  const int king_x = king.x();
  if (P == BLACK)
  {
    const int king_y = king.y();
    const int target_x = (king_x > 5) ? 10 - king_x : king_x;
    int x_diff = diff;
    if (king_x >= 6)
      x_diff = -x_diff;
    return (target_x - 1 + (x_diff == 1 ? 0 : 5)) * 9 + king_y - 1;
  }
  else
  {
    const int king_y = 10 - king.y();
    const int target_x = (king_x > 5) ? 10 - king_x : king_x;
    int x_diff = diff;
    if (king_x >= 5)
      x_diff = -x_diff;
    return (target_x - 1 + (x_diff == 1 ? 0 : 5)) * 9 + king_y - 1;
  }
}

template <int Stage>
osl::misc::CArray<int, 10> osl::eval::experimental::KingXBlocked<Stage>::table;
template <int Stage>
osl::misc::CArray<int, 90> osl::eval::experimental::KingXBlockedY<Stage>::table;

template <int Stage>
void osl::eval::experimental::
KingXBlocked<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < table.size(); ++i)
  {
    table[i] = weights.value(i);
  }
}
void
osl::eval::experimental::
KingXBlockedBoth::evalWithUpdateBang(const NumEffectState &new_state, Move last_move,
				     EvalStagePair& last_values)
{
  KingXBlockedYBase::evalWithUpdateBang
    (new_state, last_move, last_values);
}

template <int Stage>
void osl::eval::experimental::
KingXBlockedY<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < table.size(); ++i)
  {
    table[i] = weights.value(i);
  }
}


osl::misc::CArray<osl::misc::CArray<int, 80>,osl::NStages> osl::eval::experimental::KingXBlocked3::table;
osl::misc::CArray<osl::misc::CArray<int, 720>,osl::NStages> osl::eval::experimental::KingXBlocked3::y_table;

void osl::eval::experimental::KingXBlocked3::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

void osl::eval::experimental::KingXBlocked3Y::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    KingXBlocked3::y_table[0][i] = weights.value(i);
    KingXBlocked3::y_table[1][i] = weights.value(i + ONE_DIM);
    KingXBlocked3::y_table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
KingXBlocked3::eval(const NumEffectState &state)
{
  CArray<int, EvalStages> result;
  result.fill(0);
  King8Info black = state.king8Info(BLACK);
  if ((black.liberty() & (DirectionTraits<UL>::mask |
			  DirectionTraits<L>::mask |
			  DirectionTraits<DL>::mask)) == 0) 
  {
    adjust<1>(
      index<BLACK>(state.getKingPosition<BLACK>(),
		   true,
		   (black.liberty() & DirectionTraits<U>::mask) == 0,
		   (black.liberty() & DirectionTraits<UR>::mask) == 0,
		   (black.liberty() & DirectionTraits<R>::mask) == 0),
      indexY<BLACK>(state.getKingPosition<BLACK>(),
		    true,
		    (black.liberty() & DirectionTraits<U>::mask) == 0,
		    (black.liberty() & DirectionTraits<UR>::mask) == 0,
		    (black.liberty() & DirectionTraits<R>::mask) == 0),
      result);
  }
  if ((black.liberty() & (DirectionTraits<UR>::mask |
			  DirectionTraits<R>::mask |
			  DirectionTraits<DR>::mask)) == 0)
  {
    adjust<1>(
      index<BLACK>(state.getKingPosition<BLACK>(),
		   false,
		   (black.liberty() & DirectionTraits<U>::mask) == 0,
		   (black.liberty() & DirectionTraits<UL>::mask) == 0,
		   (black.liberty() & DirectionTraits<L>::mask) == 0),
      indexY<BLACK>(state.getKingPosition<BLACK>(),
		    false,
		    (black.liberty() & DirectionTraits<U>::mask) == 0,
		    (black.liberty() & DirectionTraits<UL>::mask) == 0,
		    (black.liberty() & DirectionTraits<L>::mask) == 0),
      result);
  }
  King8Info white = state.king8Info(WHITE);
  if ((white.liberty() & (DirectionTraits<UL>::mask |
			  DirectionTraits<L>::mask |
			  DirectionTraits<DL>::mask)) == 0)
  {
    adjust<-1>(
      index<WHITE>(state.getKingPosition<WHITE>(),
		   true,
		   (white.liberty() & DirectionTraits<U>::mask) == 0,
		   (white.liberty() & DirectionTraits<UR>::mask) == 0,
		   (white.liberty() & DirectionTraits<R>::mask) == 0),
      indexY<WHITE>(state.getKingPosition<WHITE>(),
		    true,
		    (white.liberty() & DirectionTraits<U>::mask) == 0,
		    (white.liberty() & DirectionTraits<UR>::mask) == 0,
		    (white.liberty() & DirectionTraits<R>::mask) == 0),
      result);
  }
  if ((white.liberty() & (DirectionTraits<UR>::mask |
			  DirectionTraits<R>::mask |
			  DirectionTraits<DR>::mask)) == 0)
  {
    adjust<-1>(
      index<WHITE>(state.getKingPosition<WHITE>(),
		   false,
		   (white.liberty() & DirectionTraits<U>::mask) == 0,
		   (white.liberty() & DirectionTraits<UL>::mask) == 0,
		   (white.liberty() & DirectionTraits<L>::mask) == 0),
      indexY<WHITE>(state.getKingPosition<WHITE>(),
		    false,
		    (white.liberty() & DirectionTraits<U>::mask) == 0,
		    (white.liberty() & DirectionTraits<UL>::mask) == 0,
		    (white.liberty() & DirectionTraits<L>::mask) == 0),
      result);
  }
  return result;
}


template <int Stage>
osl::misc::CArray<int, 4> osl::eval::experimental::AnagumaEmpty<Stage>::table;

template <int Stage>
void osl::eval::experimental::
AnagumaEmpty<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < table.size(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <int Stage>
int osl::eval::experimental::AnagumaEmpty<Stage>::index(
  Position king, Position target)
{
  return std::abs(king.x() - target.x()) + std::abs(king.y() - target.y()) * 2;
}

template <int Stage>
template <osl::Player Defense>
int osl::eval::experimental::AnagumaEmpty<Stage>::evalOne(const NumEffectState &state)
{
  int result = 0;
  const Position king = state.getKingPosition<Defense>();
  if ((king.x() == 1 || king.x() == 9) &&
      ((Defense == BLACK && king.y() == 9) ||
       (Defense == WHITE && king.y() == 1)))
  {
    const int x = (king.x() == 1 ? 2 : 8);
    const int y = (Defense == BLACK ? 8 : 2);
    if (state.getPieceAt(Position(king.x(), y)).isEmpty())
      result +=
	PlayerTraits<Defense>::offsetMul * table[index(king, Position(king.x(), y))];
    if (state.getPieceAt(Position(x, y)).isEmpty())
      result +=
	PlayerTraits<Defense>::offsetMul * table[index(king, Position(x, y))];
    if (state.getPieceAt(Position(x, king.y())).isEmpty())
      result +=
	PlayerTraits<Defense>::offsetMul * table[index(king, Position(x, king.y()))];
  }
  return result;
}

template <int Stage>
int osl::eval::experimental::
AnagumaEmpty<Stage>::eval(const osl::state::NumEffectState &state)
{
  return evalOne<BLACK>(state) + evalOne<WHITE>(state);
}



namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class King8EffectEmptyPosition<true>;
      template class King8EffectEmptyPosition<false>;
      template class King8EffectDefensePosition<true>;
      template class King8EffectDefensePosition<false>;
      template class KingXBlocked<0>;
      template class KingXBlocked<1>;
      template class KingXBlocked<2>;
      template class KingXBlockedY<0>;
      template class KingXBlockedY<1>;
      template class KingXBlockedY<2>;
      template class AnagumaEmpty<0>;
      template class AnagumaEmpty<1>;
      template class AnagumaEmpty<2>;
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
