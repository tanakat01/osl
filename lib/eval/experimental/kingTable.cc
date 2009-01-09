#include "osl/eval/experimental/kingTable.h"

osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelativeOpening::attack_table;
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelativeOpening::defense_table;
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelativeEnding::attack_table;
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelativeEnding::defense_table;

void osl::eval::experimental::
KingPieceRelative::setUp(const Weights &weights, table_t& attack_table, table_t& defense_table)
{
  attack_table.fill(0);
  defense_table.fill(0);
  for (int i = PTYPE_PIECE_MIN; i <= PTYPE_MAX; ++i)
  {
    for (int y = 0; y <= 16; ++y)
    {
      for (int x = 0; x <= 8; ++x)
      {
	const int distance = x * 17 + y;
	attack_table[i][distance] =
	  weights.value((i - PTYPE_PIECE_MIN) * 17 * 9 + distance);
	defense_table[i][distance] =
	  weights.value((i - PTYPE_PIECE_MIN) * 17 * 9 + distance + TABLE_DIM);
      }
    }
  }
}

int osl::eval::experimental::
KingPieceRelative::eval(const NumEffectState &state, const table_t& attack_table, const table_t& defense_table)
{
  int value = 0;
  const Position b_king = state.getKingPosition(BLACK);
  const Position w_king = state.getKingPosition(WHITE);
  for (int i = 0; i < osl::Piece::SIZE; ++i)
  {
    const osl::Piece piece = state.getPieceOf(i);
    if (!piece.isOnBoard())
      continue;
    const Ptype ptype = piece.ptype();
    const Position position = piece.position();
    if (piece.owner() == BLACK)
    {
      const int attack_index = index(state, BLACK,position, w_king);
      const int defense_index = index(state, BLACK,position, b_king);
      value += attack_table[ptype][attack_index];
      value += defense_table[ptype][defense_index];
    }
    else
    {
      const int attack_index = index(state, WHITE,position, b_king);
      const int defense_index = index(state, WHITE,position, w_king);
      value -= attack_table[ptype][attack_index];
      value -= defense_table[ptype][defense_index];
    }
  }
  return value;
}

int osl::eval::experimental::
KingPieceRelative::evalWithUpdate(const NumEffectState &state,
				  Move moved, int last_value,
				  const table_t& attack_table, const table_t& defense_table)
{
  if (moved.isPass())
    return last_value;

  if (moved.ptype() == osl::KING)
  {
    return eval(state, attack_table, defense_table);
  }

  int value = last_value;
  if (!moved.isDrop())
  {
    const PtypeO ptypeO = moved.oldPtypeO();
    const int attack_index = index(state, ptypeO, moved.from(), false);
    const int defense_index = index(state,ptypeO, moved.from(), true);
    if (moved.player() == BLACK)
    {
      value -= attack_table[moved.oldPtype()][attack_index];
      value -= defense_table[moved.oldPtype()][defense_index];
    }
    else
    {
      value += attack_table[moved.oldPtype()][attack_index];
      value += defense_table[moved.oldPtype()][defense_index];
    }
  }
  {
    const int attack_index = index(state, moved.ptypeO(), moved.to(), false);
    const int defense_index = index(state, moved.ptypeO(), moved.to(), true);
    if (moved.player() == BLACK)
    {
      value += attack_table[moved.ptype()][attack_index];
      value += defense_table[moved.ptype()][defense_index];
    }
    else
    {
      value -= attack_table[moved.ptype()][attack_index];
      value -= defense_table[moved.ptype()][defense_index];
    }
  }
  const Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    const PtypeO ptypeO = moved.capturePtypeO();
    const int attack_index = index(state, ptypeO, moved.to(), false);
    const int defense_index = index(state,ptypeO, moved.to(), true);
    if (moved.player() == BLACK)
    {
      value += attack_table[captured][attack_index];
      value += defense_table[captured][defense_index];
    }
    else
    {
      value -= attack_table[captured][attack_index];
      value -= defense_table[captured][defense_index];
    }
  }
  return value;
}

std::pair<int,int> osl::eval::experimental::
KingPieceRelative::eval(const NumEffectState &state, const table_t& attack_o, const table_t& defense_o,
			const table_t& attack_e, const table_t& defense_e)
{
  std::pair<int,int> value(0,0);
  const Position kb = state.getKingPosition<BLACK>();
  const Position kw = state.getKingPosition<WHITE>();
  for (int i = 0; i < osl::Piece::SIZE; ++i)
  {
    const osl::Piece piece = state.getPieceOf(i);
    if (!piece.isOnBoard())
      continue;
    const Ptype ptype = piece.ptype();
    const Position position = piece.position();
    if (piece.owner() == BLACK)
    {
      const int attack_index = index(state,  BLACK, position, kw);
      const int defense_index = index(state, BLACK, position, kb);
      value.first += attack_o[ptype][attack_index];
      value.first += defense_o[ptype][defense_index];
      value.second += attack_e[ptype][attack_index];
      value.second += defense_e[ptype][defense_index];
    }
    else
    {
      const int attack_index = index(state,  WHITE, position, kb);
      const int defense_index = index(state, WHITE, position, kw);
      value.first -= attack_o[ptype][attack_index];
      value.first -= defense_o[ptype][defense_index];
      value.second -= attack_e[ptype][attack_index];
      value.second -= defense_e[ptype][defense_index];
    }
  }
  return value;
}

std::pair<int,int> osl::eval::experimental::
KingPieceRelative::evalWithUpdate(const NumEffectState &state,
				  Move moved, int last_o,
				  const table_t& attack_o, const table_t& defense_o,
				  int last_e,
				  const table_t& attack_e, const table_t& defense_e)
{
  std::pair<int,int> value(last_o, last_e);
  if (moved.isPass())
    return value;

  if (moved.ptype() == osl::KING)
  {
    return eval(state, attack_o, defense_o, attack_e, defense_e);
  }
  if (moved.player() == BLACK)
    return evalWithUpdateMain<BLACK>(state, moved, 
				     last_o, attack_o, defense_o,
				     last_e, attack_e, defense_e);
  else
    return evalWithUpdateMain<WHITE>(state, moved, 
				     last_o, attack_o, defense_o,
				     last_e, attack_e, defense_e);
}
template <osl::Player P>
std::pair<int,int> osl::eval::experimental::
KingPieceRelative::evalWithUpdateMain(const NumEffectState &state,
				      Move moved, int last_o,
				      const table_t& attack_o, const table_t& defense_o,
				      int last_e,
				      const table_t& attack_e, const table_t& defense_e)
{
  assert(P == moved.player());
  std::pair<int,int> value(last_o, last_e);
  if (!moved.isDrop())
  {
    const int attack_index = index(state, P, moved.from(), false);
    const int defense_index = index(state,P, moved.from(), true);
    if (P == BLACK)
    {
      value.first -= attack_o[moved.oldPtype()][attack_index];
      value.first -= defense_o[moved.oldPtype()][defense_index];
      value.second -= attack_e[moved.oldPtype()][attack_index];
      value.second -= defense_e[moved.oldPtype()][defense_index];
    }
    else
    {
      value.first += attack_o[moved.oldPtype()][attack_index];
      value.first += defense_o[moved.oldPtype()][defense_index];
      value.second += attack_e[moved.oldPtype()][attack_index];
      value.second += defense_e[moved.oldPtype()][defense_index];
    }
  }
  {
    const int attack_index = index(state,  P, moved.to(), false);
    const int defense_index = index(state, P, moved.to(), true);
    if (P == BLACK)
    {
      value.first += attack_o[moved.ptype()][attack_index];
      value.first += defense_o[moved.ptype()][defense_index];
      value.second += attack_e[moved.ptype()][attack_index];
      value.second += defense_e[moved.ptype()][defense_index];
    }
    else
    {
      value.first -= attack_o[moved.ptype()][attack_index];
      value.first -= defense_o[moved.ptype()][defense_index];
      value.second -= attack_e[moved.ptype()][attack_index];
      value.second -= defense_e[moved.ptype()][defense_index];
    }
  }
  const Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    const int attack_index = index(state, alt(P), moved.to(), false);
    const int defense_index = index(state,alt(P), moved.to(), true);
    if (P == BLACK)
    {
      value.first += attack_o[captured][attack_index];
      value.first += defense_o[captured][defense_index];
      value.second += attack_e[captured][attack_index];
      value.second += defense_e[captured][defense_index];
    }
    else
    {
      value.first -= attack_o[captured][attack_index];
      value.first -= defense_o[captured][defense_index];
      value.second -= attack_e[captured][attack_index];
      value.second -= defense_e[captured][defense_index];
    }
  }
  return value;
}


osl::misc::CArray<int, osl::eval::experimental::KingPieceRelativeNoSupport::ONE_DIM> osl::eval::experimental::KingPieceRelativeNoSupport::opening_table;
osl::misc::CArray<int, osl::eval::experimental::KingPieceRelativeNoSupport::ONE_DIM> osl::eval::experimental::KingPieceRelativeNoSupport::ending_table;

void osl::eval::experimental::
KingPieceRelativeNoSupport::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
KingPieceRelativeNoSupport::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  const CArray<Position, 2> kings = {{ 
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  PieceMask black = (~state.effectedMask(BLACK)) & state.getOnBoardMask(BLACK);
  black.reset(state.getKingPiece<BLACK>().number());
  while (black.any())
  {
    const Piece piece = state.getPieceOf(black.takeOneBit());
    const int index_attack = index(BLACK, kings[PlayerTraits<WHITE>::index],
				   piece);
    const int index_defense = index(BLACK, kings[PlayerTraits<BLACK>::index],
				    piece) + ONE_DIM / 2;
    const int opening = opening_table[index_attack] + opening_table[index_defense];
    const int ending = ending_table[index_attack] + ending_table[index_defense];
    result[0] += opening;
    result[1] += ending;
  }
  PieceMask white = (~state.effectedMask(WHITE)) & state.getOnBoardMask(WHITE);
  white.reset(state.getKingPiece<WHITE>().number());
  while (white.any())
  {
    const Piece piece = state.getPieceOf(white.takeOneBit());
    const int index_attack = index(WHITE, kings[PlayerTraits<BLACK>::index],
				   piece);
    const int index_defense = index(WHITE, kings[PlayerTraits<WHITE>::index],
				    piece) + ONE_DIM / 2;
    const int opening = opening_table[index_attack] + opening_table[index_defense];
    const int ending = ending_table[index_attack] + ending_table[index_defense];
    result[0] -= opening;
    result[1] -= ending;
  }
  return result;
}

osl::misc::CArray<int, 2> osl::eval::experimental::
KingPieceRelativeNoSupport::evalWithUpdate(
  const NumEffectState &state,
  Move moved,
  const CArray<PieceMask, 2> &effected_mask,
  const CArray<int, 2> &last_values)
{
  if (moved.ptype() == KING)
    return eval(state);

  const CArray<PieceMask, 2> new_mask = {{
      state.effectedMask(BLACK),
      state.effectedMask(WHITE)
    }};
  const CArray<Position, 2> kings = {{ 
      state.getKingPosition<BLACK>(),
      state.getKingPosition<WHITE>(),
    }};

  CArray<int, 2> result = last_values;
  const Piece p = state.getPieceAt(moved.to());
  if (!moved.isDrop())
  {
    if (!effected_mask[p.owner()].test(p.number()))
    {
      const int index_attack =
	index(p.owner(), kings[alt(p.owner())],
	      moved.oldPtype(), moved.from());
      const int index_defense =
	index(p.owner(), kings[p.owner()], moved.oldPtype(),
	      moved.from()) + ONE_DIM / 2;
      if (p.owner() == BLACK)
      {
	result[0] -=
	  (opening_table[index_attack] + opening_table[index_defense]);
	result[1] -=
	  (ending_table[index_attack] + ending_table[index_defense]);
      }
      else
      {
	result[0] +=
	  (opening_table[index_attack] + opening_table[index_defense]);
	result[1] +=
	  (ending_table[index_attack] + ending_table[index_defense]);
      }
    }
  }
  const Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    PieceMask captured_mask =
      effected_mask[moved.player()] & (~state.getOnBoardMask(BLACK)) &
      (~state.getOnBoardMask(WHITE));
    
    if (!effected_mask[alt(moved.player())].test(captured_mask.takeOneBit()))
    {
      const int index_attack =
	index(alt(p.owner()), kings[p.owner()],
	      captured, moved.to());
      const int index_defense =
	index(alt(p.owner()), kings[alt(p.owner())], captured,
	      moved.to()) + ONE_DIM / 2;
      if (p.owner() == BLACK)
      {
	result[0] +=
	  (opening_table[index_attack] + opening_table[index_defense]);
	result[1] +=
	  (ending_table[index_attack] + ending_table[index_defense]);
      }
      else
      {
	result[0] -=
	  (opening_table[index_attack] + opening_table[index_defense]);
	result[1] -=
	  (ending_table[index_attack] + ending_table[index_defense]);
      }
    }
  }
  if (!new_mask[p.owner()].test(p.number()))
  {
    const int index_attack =
      index(p.owner(), kings[alt(p.owner())],
	    moved.ptype(), moved.to());
    const int index_defense =
      index(p.owner(), kings[p.owner()], moved.ptype(),
	    moved.to()) + ONE_DIM / 2;
    if (p.owner() == BLACK)
    {
      result[0] +=
	(opening_table[index_attack] + opening_table[index_defense]);
      result[1] +=
	(ending_table[index_attack] + ending_table[index_defense]);
    }
    else
    {
      result[0] -=
	(opening_table[index_attack] + opening_table[index_defense]);
      result[1] -=
	(ending_table[index_attack] + ending_table[index_defense]);
    }
  }
  // old 0, new, 1
  PieceMask black_old = (~effected_mask[0]) & new_mask[0] & state.getOnBoardMask(BLACK);
  black_old.reset(p.number());
  while (black_old.any())
  {
    const Piece piece = state.getPieceOf(black_old.takeOneBit());
    const int index_attack =
      index(BLACK, kings[PlayerTraits<WHITE>::index], piece);
    const int index_defense =
      index(BLACK, kings[PlayerTraits<BLACK>::index], piece) + ONE_DIM / 2;
    result[0] -=
      (opening_table[index_attack] + opening_table[index_defense]);
    result[1] -=
      (ending_table[index_attack] + ending_table[index_defense]);
  }
  // old 1, new 0
  PieceMask black_new = effected_mask[0] & (~new_mask[0]) & state.getOnBoardMask(BLACK);
  black_new.reset(p.number());
  while (black_new.any())
  {
    const Piece piece = state.getPieceOf(black_new.takeOneBit());
    const int index_attack =
      index(BLACK, kings[PlayerTraits<WHITE>::index], piece);
    const int index_defense =
      index(BLACK, kings[PlayerTraits<BLACK>::index], piece) + ONE_DIM / 2;
    result[0] +=
      (opening_table[index_attack] + opening_table[index_defense]);
    result[1] +=
      (ending_table[index_attack] + ending_table[index_defense]);
  }

  // old 0, new, 1
  PieceMask white_old = (~effected_mask[1]) & new_mask[1] & state.getOnBoardMask(WHITE);
  white_old.reset(p.number());
  while (white_old.any())
  {
    const Piece piece = state.getPieceOf(white_old.takeOneBit());
    const int index_attack =
      index(WHITE, kings[PlayerTraits<BLACK>::index], piece);
    const int index_defense =
      index(WHITE, kings[PlayerTraits<WHITE>::index], piece) + ONE_DIM / 2;
    result[0] +=
      (opening_table[index_attack] + opening_table[index_defense]);
    result[1] +=
      (ending_table[index_attack] + ending_table[index_defense]);
  }
  // old 1, new 0
  PieceMask white_new = effected_mask[1] & (~new_mask[1]) & state.getOnBoardMask(WHITE);
  white_new.reset(p.number());
  while (white_new.any())
  {
    const Piece piece = state.getPieceOf(white_new.takeOneBit());
    const int index_attack =
      index(WHITE, kings[PlayerTraits<BLACK>::index], piece);
    const int index_defense =
      index(WHITE, kings[PlayerTraits<WHITE>::index], piece) + ONE_DIM / 2;
    result[0] -=
      (opening_table[index_attack] + opening_table[index_defense]);
    result[1] -=
      (ending_table[index_attack] + ending_table[index_defense]);
  }

  return result;
}


osl::misc::CArray<int, 2592> osl::eval::experimental::PtypeYY::opening_table;
osl::misc::CArray<int, 2592> osl::eval::experimental::PtypeYY::ending_table;

void osl::eval::experimental::PtypeYY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
PtypeYY::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  const CArray<Position,2> kings = {{ 
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  for (int i = 0; i < Piece::SIZE; ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (!p.isOnBoard())
      continue;
    const int black_index = index<BLACK>(p, kings[BLACK]);
    const int white_index = index<WHITE>(p, kings[WHITE]);
    result[0] += (opening_table[black_index] - opening_table[white_index]);
    result[1] += (ending_table[black_index] - ending_table[white_index]);
  }

  return result;
}

osl::misc::CArray<int, 2> osl::eval::experimental::PtypeYY::evalWithUpdate(
  const NumEffectState& state,
  Move moved,
  const CArray<int, 2> &last_values)
{
  if (moved.ptype() == KING && moved.to().y() != moved.from().y())
  {
    return eval(state);
  }
  CArray<int, 2> result = last_values;
  if (!moved.isDrop())
  {
    const int index_black = index<BLACK>(moved.oldPtypeO(), moved.from(),
					 state.getKingPosition<BLACK>());
    const int index_white = index<WHITE>(moved.oldPtypeO(), moved.from(),
					 state.getKingPosition<WHITE>());
    result[0] -= ((opening_table[index_black] - opening_table[index_white]) *
		  (moved.player() == BLACK ? 1 : 1));
    result[1] -= ((ending_table[index_black] - ending_table[index_white]) *
		  (moved.player() == BLACK ? 1 : 1));
  }
  Ptype captured = moved.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    const PtypeO ptypeO = newPtypeO(alt(moved.player()), captured);
    const int index_black = index<BLACK>(ptypeO, moved.to(),
					 state.getKingPosition<BLACK>());
    const int index_white = index<WHITE>(ptypeO, moved.to(),
					 state.getKingPosition<WHITE>());
    result[0] -= ((opening_table[index_black] - opening_table[index_white]) *
		  (moved.player() == BLACK ? 1 : 1));
    result[1] -= ((ending_table[index_black] - ending_table[index_white]) *
		  (moved.player() == BLACK ? 1 : 1));
  }

  {
    const int index_black = index<BLACK>(moved.ptypeO(), moved.to(),
					 state.getKingPosition<BLACK>());
    const int index_white = index<WHITE>(moved.ptypeO(), moved.to(),
					 state.getKingPosition<WHITE>());
    result[0] += ((opening_table[index_black] - opening_table[index_white]) *
		  (moved.player() == BLACK ? 1 : 1));
    result[1] += ((ending_table[index_black] - ending_table[index_white]) *
		  (moved.player() == BLACK ? 1 : 1));
  }
  return result;
}


osl::misc::CArray<int, osl::eval::experimental::King25Effect::DIM>
osl::eval::experimental::King25Effect::table;

void osl::eval::experimental::
King25Effect::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

void osl::eval::experimental::King25Effect::countEffectAndPieces(
  const osl::state::NumEffectState &state,
  const osl::Player attack,
  int &effect,
  int &piece)
{
  const Position king = state.getKingPosition(alt(attack));
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);

  PieceMask mask;
  int count = 0;
  for (int y = min_y; y <= max_y; ++y)
  {
    for (int x = min_x; x <= max_x; ++x)
    {
      const Position target(x, y);
      count += state.countEffect(attack, target);
      mask = mask | state.getEffect(target);
    }
  }
  effect = std::min(255, count);
  mask = mask & state.getOnBoardMask(attack);
  piece = std::min(16,  mask.countBit());
}

int osl::eval::experimental::King25Effect::index(int effect, int piece_count)
{
  return effect + 128 * piece_count;
}

int osl::eval::experimental::King25Effect::eval(
  const osl::state::NumEffectState &state)
{
  int black_effect, black_piece, white_effect, white_piece;
  countEffectAndPieces(state, osl::BLACK, black_effect, black_piece);
  countEffectAndPieces(state, osl::WHITE, white_effect, white_piece);
  return table[index(black_effect, black_piece)] - table[index(white_effect, white_piece)];
}



osl::misc::CArray<int, osl::eval::experimental::King25EffectBoth::DIM/2>
osl::eval::experimental::King25EffectBoth::attack_table;
osl::misc::CArray<int, osl::eval::experimental::King25EffectBoth::DIM/2>
osl::eval::experimental::King25EffectBoth::defense_table;

void osl::eval::experimental::
King25EffectBoth::setUp(const Weights &weights)
{
  attack_table.fill(0);
  defense_table.fill(0);
  for (size_t i = 0; i < DIM/2; ++i)
  {
    attack_table[i] = weights.value(i);
    defense_table[i] = weights.value(i+DIM/2);
  }
}

template <osl::Player Attack>
void
 osl::eval::experimental::King25EffectBoth::countEffectAndPiecesBoth(
  const osl::state::NumEffectState &state,
  int &attack_effect,
  int &attack_piece,
  int &defense_effect,
  int &defense_piece)
{
  const Position king = state.getKingPosition(alt(Attack));
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);

  PieceMask mask;
  int attack_count = 0;
  int defense_count = 0;
  for (int y = min_y; y <= max_y; ++y)
  {
    for (int x = min_x; x <= max_x; ++x)
    {
      const Position target(x, y);
      attack_count += state.countEffect(Attack, target);
      defense_count += state.countEffect(alt(Attack), target);
      mask = mask | state.getEffect(target);
    }
  }
  attack_effect = std::min(127, attack_count);
  defense_effect = std::min(127, defense_count);
  PieceMask attack_mask = mask & state.getOnBoardMask(Attack);
  attack_piece = std::min(16,  attack_mask.countBit());
  PieceMask defense_mask = mask & state.getOnBoardMask(alt(Attack));
  defense_piece = std::min(16,  defense_mask.countBit());
}


osl::misc::CArray<int, osl::eval::experimental::King25EffectY::DIM/2>
osl::eval::experimental::King25EffectY::attack_table;
osl::misc::CArray<int, osl::eval::experimental::King25EffectY::DIM/2>
osl::eval::experimental::King25EffectY::defense_table;

void osl::eval::experimental::
King25EffectY::setUp(const Weights &weights)
{
  attack_table.fill(0);
  defense_table.fill(0);
  for (size_t i = 0; i < DIM/2; ++i)
  {
    attack_table[i] = weights.value(i);
    defense_table[i] = weights.value(i+DIM/2);
  }
}



void osl::eval::experimental::
King25EmptyPositionNoEffect::setUpBase(const Weights &weights, CArray<int, 15>& table)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <osl::Player defense>
int osl::eval::experimental::
King25EmptyPositionNoEffect::evalOne(const NumEffectState &state, const CArray<int, 15>& table)
{
  int result = 0;
  const Piece king_piece = state.getKingPiece<defense>();
  const Position king = king_piece.position();
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);

  PieceMask pieces=state.getOnBoardMask(defense);
  pieces.reset(king_piece.number());

  for (int x = min_x; x <= max_x; ++x)
  {
    for (int y = min_y; y <= max_y; ++y)
    {
      Position target(x, y);
      if (state.getPieceAt(target).isEmpty()
	  && ! /*state.hasEffectNotBy(defense, king_piece, target)*/
	  (pieces & state.getEffect(target)).any())
      {
	if (defense == BLACK)
	  result += table[index(x - king.x(), y - king.y())];
	else
	  result -= table[index(king.x() - x, king.y() - y)];
      }
    }
  }
  return result;
}

template <osl::Player defense>
std::pair<int,int> osl::eval::experimental::
King25EmptyPositionNoEffect::evalOne(const NumEffectState &state, 
				     const CArray<int, 15>& opening, const CArray<int, 15>& ending)
{
  int result_o = 0, result_e = 0;
  const Piece king_piece = state.getKingPiece<defense>();
  const Position king = king_piece.position();
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);

  PieceMask pieces=state.getOnBoardMask(defense);
  pieces.reset(king_piece.number());

  for (int x = min_x; x <= max_x; ++x)
  {
    for (int y = min_y; y <= max_y; ++y)
    {
      Position target(x, y);
      if (state.getPieceAt(target).isEmpty()
	  && ! /*state.hasEffectNotBy(defense, king_piece, target)*/
	  (pieces & state.getEffect(target)).any())
      {
	if (defense == BLACK) 
	{
	  result_o += opening[index(x - king.x(), y - king.y())];
	  result_e += ending[index(x - king.x(), y - king.y())];
	}
	else
	{
	  result_o -= opening[index(king.x() - x, king.y() - y)];
	  result_e -= ending[index(king.x() - x, king.y() - y)];
	}
      }
    }
  }
  return std::make_pair(result_o, result_e);
}

std::pair<osl::CArray<int,2>, osl::CArray<int,2> > osl::eval::experimental::
King25EmptyPositionNoEffect::eval(const NumEffectState &state, 
				  const CArray<int, 15>& opening, const CArray<int, 15>& ending)
{
  std::pair<int,int> b = evalOne<BLACK>(state, opening, ending);
  std::pair<int,int> w = evalOne<WHITE>(state, opening, ending);
  CArray<int,2> result_o = {{ b.first, w.first }};
  CArray<int,2> result_e = {{ b.second, w.second }};
  return std::make_pair(result_o, result_e);
}

std::pair<osl::CArray<int,2>, osl::CArray<int,2> > osl::eval::experimental::
King25EmptyPositionNoEffect::evalWithUpdate(const NumEffectState &state, Move last_move,
					    const CArray<int, 15>& opening, const CArray<int, 15>& ending,
					    const CArray<int, 2>& last_opening_value, 
					    const CArray<int, 2>& last_ending_value)
{
  BoardMask mb = state.changedEffects(BLACK), mw = state.changedEffects(WHITE);
  mb.set(Position(last_move.to())); mb.set(Position(last_move.from()));
  mw.set(Position(last_move.to())); mw.set(Position(last_move.from()));
  const Position kb = state.getKingPosition<BLACK>(), kw = state.getKingPosition<WHITE>();
  const bool update_black = mb.anyInRange(Board_Mask_Table5x5.mask(kb));
  const bool update_white = mw.anyInRange(Board_Mask_Table5x5.mask(kw));
  std::pair<int,int> b = update_black 
    ? evalOne<BLACK>(state, opening, ending)
    : std::make_pair(last_opening_value[0], last_ending_value[0]);
  std::pair<int,int> w = update_white
    ? evalOne<WHITE>(state, opening, ending)
    : std::make_pair(last_opening_value[1], last_ending_value[1]);
  CArray<int,2> result_o = {{ b.first, w.first }};
  CArray<int,2> result_e = {{ b.second, w.second }};
  return std::make_pair(result_o, result_e);
}


osl::misc::CArray<int, 15>
osl::eval::experimental::King25EmptyPositionNoEffectOpening::table;
osl::misc::CArray<int, 15>
osl::eval::experimental::King25EmptyPositionNoEffectEnding::table;

const osl::CArray<int,2> osl::eval::experimental::
King25EmptyPositionNoEffectOpening::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{ evalOne<BLACK>(state, table), evalOne<WHITE>(state, table) }};
  return result;
}

const osl::CArray<int,2> osl::eval::experimental::
King25EmptyPositionNoEffectEnding::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{ evalOne<BLACK>(state, table), evalOne<WHITE>(state, table) }};
  return result;
}



template <bool Opening>
osl::misc::CArray<int, 5 * 3 * 8 * 3>
osl::eval::experimental::King25EffectEach<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
King25EffectEach<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
template <osl::Player Defense>
osl::eval::experimental::EffectState
osl::eval::experimental::King25EffectEach<Opening>::effectState(
  const NumEffectState &state,
  Position target)
{
  if (!state.hasEffectBy(PlayerTraits<Defense>::opponent, target))
  {
    return static_cast<EffectState>(std::min(2, state.countEffect(Defense, target)));
  }
  const int diff = state.countEffect(Defense, target) -
    state.countEffect(PlayerTraits<Defense>::opponent, target);
  return static_cast<EffectState>(std::max(-2, std::min(2, diff)) + ATTACK_DIFF_0);
}

template <bool Opening>
template <osl::Player Defense>
int osl::eval::experimental::King25EffectEach<Opening>::index(
  const NumEffectState &state, Position king,
  Position target)
{
  const Piece piece = state.getPieceAt(target);
  // [0, 2]
  const int rel_x = std::abs(king.x() - target.x());
  // [-2, +2]
  const int rel_y = (target.y() - king.y()) * (Defense == BLACK ? 1 : -1);
  int piece_owner;
  if (piece.isEmpty())
    piece_owner = 0;
  else if (piece.owner() == Defense)
    piece_owner = 1;
  else
    piece_owner = 2;

  int val = rel_y + 2 + rel_x * 5 +
    effectState<Defense>(state, target) * 5 * 3 +
    piece_owner * 5 * 3 * 8;
  return val;
}

template <bool Opening>
template <osl::Player Defense>
int osl::eval::experimental::King25EffectEach<Opening>::evalOne(
  const NumEffectState &state)
{
  int result = 0;
  const Position king = state.getKingPosition<Defense>();
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);
  for (int x = min_x; x <= max_x; ++x)
  {
    for (int y = min_y; y <= max_y; ++y)
    {
      Position target(x, y);
      result += table[index<Defense>(state, king, target)];
    }
  }
  if (Defense == BLACK)
    return result;
  else
    return -result;
}

template <bool Opening>
int osl::eval::experimental::
King25EffectEach<Opening>::eval(const NumEffectState &state)
{
  return evalOne<BLACK>(state) + evalOne<WHITE>(state);
}

osl::misc::CArray<int, 5 * 3 * 8 * 3>
osl::eval::experimental::King25EffectEachBoth::opening_table;
osl::misc::CArray<int, 5 * 3 * 8 * 3>
osl::eval::experimental::King25EffectEachBoth::ending_table;
osl::misc::CArray<int, 3000>
osl::eval::experimental::King25EffectEachBoth::opening_x_table;
osl::misc::CArray<int, 3000>
osl::eval::experimental::King25EffectEachBoth::ending_x_table;
osl::misc::CArray<int, 3240>
osl::eval::experimental::King25EffectEachBoth::opening_y_table;
osl::misc::CArray<int, 3240>
osl::eval::experimental::King25EffectEachBoth::ending_y_table;
osl::misc::CArray<int, 27000>
osl::eval::experimental::King25EffectEachBoth::opening_xy_table;
osl::misc::CArray<int, 27000>
osl::eval::experimental::King25EffectEachBoth::ending_xy_table;
osl::misc::CArray<int, 256>
osl::eval::experimental::King25EffectEachBoth::effect_state_table;

void osl::eval::experimental::
King25EffectEachBothOpening::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    King25EffectEachBoth::opening_table[i] = weights.value(i);
  }
}

void osl::eval::experimental::
King25EffectEachBothEnding::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    King25EffectEachBoth::ending_table[i] = weights.value(i);
  }
}
void osl::eval::experimental::
King25EffectEachXY::setUp(const Weights &weights)
{
  for(int rel_y_2=0;rel_y_2<5;rel_y_2++)
    for(int x_diff_2=0;x_diff_2<5;x_diff_2++)
      for(int es=0;es<8;es++)
	for(int po=0;po<3;po++)
	  for(int king_x_1=0;king_x_1<5;king_x_1++){
	    int oldIndex=(rel_y_2+x_diff_2*5+es*5*5+po*5*5*8)*5+king_x_1;
	    int newIndex=po+3*(es+8*(rel_y_2+5*(x_diff_2+5*king_x_1)));
	    King25EffectEachBoth::opening_x_table[newIndex] = weights.value(oldIndex);
	    King25EffectEachBoth::ending_x_table[newIndex] = weights.value(oldIndex + X_DIM);
	  }
  for(int rel_y_2=0;rel_y_2<5;rel_y_2++)
    for(int rel_x=0;rel_x<3;rel_x++)
      for(int es=0;es<8;es++)
	for(int po=0;po<3;po++)
	  for(int king_y_1=0;king_y_1<9;king_y_1++){
	    int oldIndex=(rel_y_2+rel_x*5+es*5*3+po*5*3*8)*9+king_y_1;
	    int newIndex=po+3*(es+8*(rel_y_2+5*(rel_x+3*king_y_1)));
	    King25EffectEachBoth::opening_y_table[newIndex] = weights.value(oldIndex+ X_DIM * 2)+King25EffectEachBoth::opening_table[oldIndex/9];
	    King25EffectEachBoth::ending_y_table[newIndex] = weights.value(oldIndex + X_DIM * 2 + Y_DIM)+King25EffectEachBoth::ending_table[oldIndex/9];
	  }
  for(int d_effect=0;d_effect<16;d_effect++){
    for(int a_effect=0;a_effect<16;a_effect++){
      if(a_effect==0){
	King25EffectEachBoth::effect_state_table[a_effect*16+d_effect]=3*(std::min(2, d_effect));
      }
      else{
	int diff=d_effect-a_effect;
	King25EffectEachBoth::effect_state_table[a_effect*16+d_effect]=
	  3*(std::max(-2, std::min(2, diff)) + ATTACK_DIFF_0);
      }
    }
  }
}

void osl::eval::experimental::
King25EffectEachKXY::setUp(const Weights &weights)
{
  for(int rel_y_2=0;rel_y_2<5;rel_y_2++)
    for(int x_diff_2=0;x_diff_2<5;x_diff_2++)
      for(int es=0;es<8;es++)
	for(int po=0;po<3;po++)
	  for(int king_x_1=0;king_x_1<5;king_x_1++)
	    for (int king_y_1=0;king_y_1<9;king_y_1++) {
	      int oldIndex=((rel_y_2+x_diff_2*5+es*5*5+po*5*5*8)*9+king_y_1)*5 + king_x_1;
	      int newIndex=po+3*(es+8*(rel_y_2+5*(x_diff_2+5*(king_x_1+5*king_y_1))));
	      King25EffectEachBoth::opening_xy_table[newIndex] = weights.value(oldIndex);
	      King25EffectEachBoth::ending_xy_table[newIndex] = weights.value(oldIndex + ONE_DIM);
	  }
}

template <osl::Player Defense>
int
osl::eval::experimental::King25EffectEachBoth::effectStateIndex3(
  const NumEffectState &state, Position target)
{
  NumBitmapEffect effect=state.getEffect(target);
  const int d_effect=effect.countEffect(Defense);
  const int a_effect=effect.countEffect(PlayerTraits<Defense>::opponent);
  return effect_state_table[a_effect*16+d_effect];
}

template <osl::Player Defense>
void osl::eval::experimental::King25EffectEachBoth::index(
  const NumEffectState &state, Position king,
  Position target, int &index_x, int &index_y, int &index_xy,
  int rel_x, int rel_y, int king_x, int king_y, int x_diff)
{
  const Piece piece = state.getPieceAt(target);
  // piece_owner: 0 - empty, 1 - defense, 2 - attack
  int piece_owner;
  PtypeO ptypeO=piece.ptypeO();
  if(Defense==BLACK){
    piece_owner=((ptypeO+14)>>4)|(((unsigned int)ptypeO>>30)&0x2);
  }
  else{
    piece_owner=(((ptypeO+14)>>3)&0x2)|((unsigned int)ptypeO>>31);
  }

  int effect_state_index = effectStateIndex3<Defense>(state, target);

  index_y=piece_owner+effect_state_index+3*(8*((rel_y+2)+5*(rel_x+3*(king_y-1))));
  index_x=piece_owner+effect_state_index+3*(8*((rel_y+2)+5*((x_diff+2)+5*(king_x-1))));
  index_xy=piece_owner+effect_state_index+3*(8*((rel_y+2)+5*((x_diff+2)+5*(king_x-1+5*(king_y-1)))));
}

template <osl::Player Defense>
void osl::eval::experimental::King25EffectEachBoth::evalOne(
  const NumEffectState &state, int &opening, int &ending)
{
  opening = ending = 0;
  const Position king = state.getKingPosition<Defense>();
  const int min_dx = std::max(1, king.x() - 2)-king.x();
  const int max_dx = std::min(9, king.x() + 2)-king.x();
  const int min_dy = std::max(1, king.y() - 2)-king.y();
  const int max_dy = std::min(9, king.y() + 2)-king.y();
  const int king_x = (king.x() > 5 ? 10 - king.x() : king.x());
  const int king_y = (Defense == BLACK ? king.y() : 10 - king.y());
  if ((Defense == BLACK && king.x() >= 6) ||
      (Defense == WHITE && king.x() >= 5)){
    for (int dx = min_dx; dx <= max_dx; ++dx)
      {
	// [0, 2]
	const int rel_x = std::abs(dx);
	// [-2, 2]
	int x_diff = dx;
	for (int dy = min_dy; dy <= max_dy; ++dy)
	  {
	    const Position target(king.x()+dx, king.y()+dy);
	    // [-2, +2]
	    const int rel_y = dy * (Defense == BLACK ? 1 : -1);
	    int index_x, index_y, index_xy;
	    index<Defense>(state, king, target, index_x, index_y, index_xy,
			   rel_x, rel_y,king_x,king_y,x_diff);
	    opening += opening_x_table[index_x] + opening_y_table[index_y] +
	      opening_xy_table[index_xy];
	    ending += ending_x_table[index_x] + ending_y_table[index_y] +
	      ending_xy_table[index_xy];
	  }
      }
  }
  else {
    for (int dx = min_dx; dx <= max_dx; ++dx)
      {
	// [0, 2]
	const int rel_x = std::abs(dx);
	// [-2, 2]
	int x_diff = -dx;
	for (int dy = min_dy; dy <= max_dy; ++dy)
	  {
	    const Position target(king.x()+dx, king.y()+dy);
	    // [-2, +2]
	    const int rel_y = dy * (Defense == BLACK ? 1 : -1);
	    int index_x, index_y, index_xy;
	    index<Defense>(state, king, target, index_x, index_y, index_xy,
			   rel_x, rel_y,king_x,king_y,x_diff);
	    opening += opening_x_table[index_x] + opening_y_table[index_y] +
	      opening_xy_table[index_xy];
	    ending += ending_x_table[index_x] + ending_y_table[index_y] +
	      ending_xy_table[index_xy];
	  }
      }
  }
  if (Defense != BLACK)
    {
      opening = -opening;
      ending = -ending;
    }
}

void osl::eval::experimental::
King25EffectEachBoth::eval(const NumEffectState &state,
			   CArray<int, 2> &opening,
			   CArray<int, 2> &ending)
{
  evalOne<BLACK>(state, opening[0], ending[0]);
  evalOne<WHITE>(state, opening[1], ending[1]);
}

void
osl::eval::experimental::King25EffectEachBoth::evalWithUpdate(
  const NumEffectState &state, Move last_move,
  CArray<int, 2> &opening, CArray<int, 2> &ending)
{
  BoardMask mb = state.changedEffects(BLACK), mw = state.changedEffects(WHITE);
  mb.set(Position(last_move.to())); mb.set(Position(last_move.from()));
  mw.set(Position(last_move.to())); mw.set(Position(last_move.from()));
  const Position kb = state.getKingPosition<BLACK>(), kw = state.getKingPosition<WHITE>();
  const bool update_black = mb.anyInRange(Board_Mask_Table5x5.mask(kb)) ||
    mw.anyInRange(Board_Mask_Table5x5.mask(kb));
  const bool update_white = mw.anyInRange(Board_Mask_Table5x5.mask(kw)) ||
    mb.anyInRange(Board_Mask_Table5x5.mask(kw));
  if (update_black)
  {
    evalOne<BLACK>(state, opening[0], ending[0]);
  }
  if (update_white)
  {
    evalOne<WHITE>(state, opening[1], ending[1]);
  }
}


template <bool Opening>
osl::misc::CArray<int, 1125> osl::eval::experimental::King25EmptyAbs<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
King25EmptyAbs<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
template <osl::Player player>
int osl::eval::experimental::King25EmptyAbs<Opening>::index(Position king,
							    Position target)
{
  int x, target_x;
  if ((player == BLACK && king.x() >= 6) ||
      (player == WHITE && king.x() >= 5))
  {
    x = 10 - king.x();
    target_x = 10 - target.x();
  }
  else
  {
    x = king.x();
    target_x = target.x();
  }
  const int y = (player == BLACK ? king.y() : 10 - king.y());
  const int target_y = (player == BLACK ? target.y() : 10 - target.y());

  return target_y - y + 2 + (target_x - x + 2 ) * 5 + (y - 1) * 5 * 5
    + (x - 1) * 5 * 5 * 9;
}

template <bool Opening>
template <osl::Player Defense>
int osl::eval::experimental::King25EmptyAbs<Opening>::evalOne(
  const osl::state::NumEffectState &state)
{
  int result = 0;
  const Position king = state.getKingPosition<Defense>();
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);
  for (int x = min_x; x <= max_x; ++x)
  {
    for (int y = min_y; y <= max_y; ++y)
    {
      Position target(x, y);
      if (target.isOnBoard() && state.getPieceAt(target).isEmpty())
      {
	result += table[index<Defense>(king, target)];
      }
    }
  }
  if (Defense == BLACK)
    return result;
  else
    return -result;
}

template <bool Opening>
int osl::eval::experimental::King25EmptyAbs<Opening>::eval(
  const osl::state::NumEffectState &state)
{
  return evalOne<BLACK>(state) + evalOne<WHITE>(state);
}

template <bool Opening>
int osl::eval::experimental::King25EmptyAbs<Opening>::evalWithUpdate(
  const osl::state::NumEffectState &state, osl::Move moved,
  int last_value)
{
  if (moved.ptype() == osl::KING)
  {
    return eval(state);
  }
  const osl::Position self_king = state.getKingPosition(moved.player());
  const osl::Position opp_king = state.getKingPosition(alt(moved.player()));
  int result = last_value;

  if (!moved.isDrop())
  {
    const Position from = moved.from();
    if (std::abs(self_king.x() - moved.from().x()) <= 2 &&
	std::abs(self_king.y() - moved.from().y()) <= 2)
    {
      result += table[index(self_king, moved.from(), moved.player())] *
	(moved.player() == BLACK ? 1 : -1);
    }

    if (std::abs(opp_king.x() - moved.from().x()) <= 2 &&
	std::abs(opp_king.y() - moved.from().y()) <= 2)
    {
      result -= table[index(opp_king, moved.from(), alt(moved.player()))] *
	(moved.player() == BLACK ? 1 : -1);
    }
  }

  Ptype captured = moved.capturePtype();
  if (captured == PTYPE_EMPTY)
  {
    const Position to = moved.to();
    if (std::abs(self_king.x() - moved.to().x()) <= 2 &&
	std::abs(self_king.y() - moved.to().y()) <= 2)
    {
      result -= table[index(self_king, moved.to(), moved.player())] *
	(moved.player() == BLACK ? 1 : -1);
    }
    if (std::abs(opp_king.x() - moved.to().x()) <= 2 &&
	std::abs(opp_king.y() - moved.to().y()) <= 2)
    {
      result += table[index(opp_king, moved.to(), alt(moved.player()))] *
	(moved.player() == BLACK ? 1 : -1);
    }
  }
  return result;

}

osl::misc::CArray<int, 3072> osl::eval::experimental::King3Pieces::opening_table;
osl::misc::CArray<int, 3072> osl::eval::experimental::King3Pieces::ending_table;
osl::misc::CArray<int, 15360> osl::eval::experimental::King3Pieces::opening_x_table;
osl::misc::CArray<int, 15360> osl::eval::experimental::King3Pieces::ending_x_table;
osl::misc::CArray<int, 27648> osl::eval::experimental::King3Pieces::opening_y_table;
osl::misc::CArray<int, 27648> osl::eval::experimental::King3Pieces::ending_y_table;

void osl::eval::experimental::King3Pieces::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::King3PiecesXY::setUp(const Weights &weights)
{
  for (int i = 0; i < X_DIM; ++i)
  {
    King3Pieces::opening_x_table[i] = weights.value(i);
    King3Pieces::ending_x_table[i] = weights.value(i + ONE_DIM);
  }
  for (int i = 0; i < Y_DIM; ++i)
  {
    King3Pieces::opening_y_table[i] = weights.value(i + X_DIM);
    King3Pieces::ending_y_table[i] = weights.value(i + ONE_DIM + X_DIM);
  }
}

template <osl::Player King>
void osl::eval::experimental::King3Pieces::evalOne(const NumEffectState &state,
						   CArray<int, 2> &result)
{
  const Position king = state.getKingPosition<King>();
  const int vertical_index =
    index<King, VERTICAL>(
      state.getPieceAt(king + DirectionPlayerTraits<U, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<D, King>::offset()).ptypeO());
  const int vertical_index_x =
    indexX<King, VERTICAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<U, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<D, King>::offset()).ptypeO());
  const int vertical_index_y =
    indexY<King, VERTICAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<U, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<D, King>::offset()).ptypeO());
  const int horizontal_index =
    index<King, HORIZONTAL>(
      state.getPieceAt(king + DirectionPlayerTraits<L, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<R, King>::offset()).ptypeO());
  const int horizontal_index_x =
    indexX<King, HORIZONTAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<L, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<R, King>::offset()).ptypeO());
  const int horizontal_index_y =
    indexY<King, HORIZONTAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<L, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<R, King>::offset()).ptypeO());
  const int diagonal_index1 =
    index<King, DIAGONAL>(
      state.getPieceAt(king + DirectionPlayerTraits<UL, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<DR, King>::offset()).ptypeO());
  const int diagonal_index2 =
    index<King, DIAGONAL>(
      state.getPieceAt(king + DirectionPlayerTraits<UR, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<DL, King>::offset()).ptypeO());
  const int diagonal_index1_x =
    indexX<King, DIAGONAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<UL, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<DR, King>::offset()).ptypeO());
  const int diagonal_index2_x=
    indexX<King, DIAGONAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<UR, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<DL, King>::offset()).ptypeO());
  const int diagonal_index1_y =
    indexY<King, DIAGONAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<UL, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<DR, King>::offset()).ptypeO());
  const int diagonal_index2_y =
    indexY<King, DIAGONAL>(
      king,
      state.getPieceAt(king + DirectionPlayerTraits<UR, King>::offset()).ptypeO(),
      state.getPieceAt(king + DirectionPlayerTraits<DL, King>::offset()).ptypeO());
  const int opening_value =
    opening_table[vertical_index] + opening_table[horizontal_index] +
    opening_table[diagonal_index1] + opening_table[diagonal_index2] +
    opening_x_table[vertical_index_x] + opening_x_table[horizontal_index_x] +
    opening_x_table[diagonal_index1_x] + opening_x_table[diagonal_index2_x] +
    opening_y_table[vertical_index_y] + opening_y_table[horizontal_index_y] +
    opening_y_table[diagonal_index1_y] + opening_y_table[diagonal_index2_y];
  const int ending_value =
    ending_table[vertical_index] + ending_table[horizontal_index] +
    ending_table[diagonal_index1] + ending_table[diagonal_index2] +
    ending_x_table[vertical_index_x] + ending_x_table[horizontal_index_x] +
    ending_x_table[diagonal_index1_x] + ending_x_table[diagonal_index2_x] +
    ending_y_table[vertical_index_y] + ending_y_table[horizontal_index_y] +
    ending_y_table[diagonal_index1_y] + ending_y_table[diagonal_index2_y];
  if (King == BLACK)
  {
    result[0] += opening_value;
    result[1] += ending_value;
  }
  else
  {
    result[0] -= opening_value;
    result[1] -= ending_value;
  }
}

osl::misc::CArray<int, 2>
osl::eval::experimental::King3Pieces::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
  evalOne<BLACK>(state, result);
  evalOne<WHITE>(state, result);
  return result;
}

osl::misc::CArray<int, 2>
osl::eval::experimental::King3Pieces::evalWithUpdate(
  const NumEffectState &state,
  Move last_move,
  const CArray<int, 2> &last_value)
{
  const CArray<Position,2> kings = {{ 
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  if ((std::abs(last_move.to().x() - kings[0].x()) <= 1 &&
       std::abs(last_move.to().y() - kings[0].y()) <= 1) ||
      (std::abs(last_move.to().x() - kings[1].x()) <= 1 &&
       std::abs(last_move.to().y() - kings[1].y()) <= 1))
    return eval(state);
  if (!last_move.isDrop())
  {
    if ((std::abs(last_move.from().x() - kings[0].x()) <= 1 &&
	 std::abs(last_move.from().y() - kings[0].y()) <= 1) ||
	(std::abs(last_move.from().x() - kings[1].x()) <= 1 &&
	 std::abs(last_move.from().y() - kings[1].y()) <= 1))
      return eval(state);
  }
  return last_value;
}



template <int N>
osl::misc::CArray<int, 17 * 128> osl::eval::experimental::King25EffectCount<N>::table;
template <int N>
osl::misc::CArray<int, 17 * 128 * 9> osl::eval::experimental::King25EffectCountY<N>::table;


namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class King25EffectEach<true>;
      template class King25EffectEach<false>;
      template class King25EmptyAbs<true>;
      template class King25EmptyAbs<false>;

      template void King25EffectBoth::countEffectAndPiecesBoth<BLACK>(const NumEffectState&, int&, int&, int&, int&);
      template void King25EffectBoth::countEffectAndPiecesBoth<WHITE>(const NumEffectState&, int&, int&, int&, int&);

      template class King25EffectCount<0>;
      template class King25EffectCount<1>;
      template class King25EffectCount<2>;

      template class King25EffectCountY<0>;
      template class King25EffectCountY<1>;
      template class King25EffectCountY<2>;
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
