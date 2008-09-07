#include "osl/eval/experimental/kingTable.h"

template <int N>
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelative<N>::attack_table;
template <int N>
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelative<N>::defense_table;

template <int N>
void osl::eval::experimental::
KingPieceRelative<N>::setUp(const Weights &weights)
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

template <int N>
int osl::eval::experimental::
KingPieceRelative<N>::eval(const NumEffectState &state) const
{
  int value = 0;
  for (int i = 0; i < osl::Piece::SIZE; ++i)
  {
    const osl::Piece piece = state.getPieceOf(i);
    if (!piece.isOnBoard())
      continue;
    const Ptype ptype = piece.ptype();
    const int attack_index = index(state, piece, false);
    const int defense_index = index(state, piece, true);
    if (piece.owner() == BLACK)
    {
      value += attack_table[ptype][attack_index];
      value += defense_table[ptype][defense_index];
    }
    else
    {
      value -= attack_table[ptype][attack_index];
      value -= defense_table[ptype][defense_index];
    }
  }
  return value;
}

template <int N>
int osl::eval::experimental::
KingPieceRelative<N>::evalWithUpdate(const NumEffectState &state,
				     Move moved, int last_value) const
{
  if (moved.isPass())
    return last_value;

  if (moved.ptype() == osl::KING)
  {
    return eval(state);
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
  attack_effect = std::min(255, attack_count);
  defense_effect = std::min(255, defense_count);
  PieceMask attack_mask = mask & state.getOnBoardMask(Attack);
  attack_piece = std::min(16,  attack_mask.countBit());
  PieceMask defense_mask = mask & state.getOnBoardMask(alt(Attack));
  defense_piece = std::min(16,  defense_mask.countBit());
}

int osl::eval::experimental::King25EffectBoth::index(int effect, int piece_count)
{
  return effect + 128 * piece_count;
}

int osl::eval::experimental::King25EffectBoth::eval(
  const NumEffectState &state,
  int black_attack_effect, int black_attack_piece,
  int white_attack_effect, int white_attack_piece,
  int black_defense_effect, int black_defense_piece,
  int white_defense_effect, int white_defense_piece)
{
  return attack_table[index(black_attack_effect, black_attack_piece)] -
    attack_table[index(white_attack_effect, white_attack_piece)] +
    defense_table[index(black_defense_effect, black_defense_piece)] -
    defense_table[index(white_defense_effect, white_defense_piece)];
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

int osl::eval::experimental::King25EffectY::index(int king_y,
						  int effect, int piece_count)
{
  return effect + 128 * piece_count + (king_y - 1) * 128 * 17;
}

int osl::eval::experimental::King25EffectY::eval(
  const osl::state::NumEffectState &state,
  int black_attack_effect, int black_attack_piece,
  int white_attack_effect, int white_attack_piece,
  int black_defense_effect, int black_defense_piece,
  int white_defense_effect, int white_defense_piece)
{
  return attack_table[index(10 - state.getKingPosition<WHITE>().y(),
			    black_attack_effect, black_attack_piece)] -
    attack_table[index(state.getKingPosition<BLACK>().y(),
		       white_attack_effect, white_attack_piece)] +
    defense_table[index(state.getKingPosition<BLACK>().y(),
			black_defense_effect, black_defense_piece)] -
    defense_table[index(10 - state.getKingPosition<WHITE>().y(),
			white_defense_effect, white_defense_piece)];
}



template <bool Opening>
osl::misc::CArray<int, 15>
osl::eval::experimental::King25EmptyPositionNoEffect<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
King25EmptyPositionNoEffect<Opening>::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
template <osl::Player defense>
int
 osl::eval::experimental::
King25EmptyPositionNoEffect<Opening>::evalOne(const NumEffectState &state)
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

template <bool Opening>
int osl::eval::experimental::
King25EmptyPositionNoEffect<Opening>::eval(const NumEffectState &state)
{
  return evalOne<BLACK>(state) + evalOne<WHITE>(state);
}



template <bool Opening>
osl::misc::CArray<int, 5 * 3 * 9 * 3>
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
int osl::eval::experimental::King25EffectEach<Opening>::index(
  const NumEffectState &state, Position king,
  Position target)
{
  const Piece piece = state.getPieceAt(target);
  // [0, 2]
  const int rel_x = std::abs(king.x() - target.x());
  // [-2, +2]
  const int rel_y = (target.y() - king.y()) * (Defense == BLACK ? 1 : -1);
  // [-4, 4]
  const int absolute_diff = state.countEffect(Defense, target) -
    state.countEffect(PlayerTraits<Defense>::opponent, target);
  const int effect = std::max(-4, std::min(4, absolute_diff));
  int piece_owner;
  if (piece.isEmpty())
    piece_owner = 0;
  else if (piece.owner() == Defense)
    piece_owner = 1;
  else
    piece_owner = 2;

  int val = rel_y + 2 + rel_x * 5 + (effect + 4) * 5 * 3 +
    piece_owner * 5 * 3 * 9;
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



namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template class KingPieceRelative<0>;
      template class KingPieceRelative<1>;
      template class King25EmptyPositionNoEffect<true>;
      template class King25EmptyPositionNoEffect<false>;
      template class King25EffectEach<true>;
      template class King25EffectEach<false>;
      template class King25EmptyAbs<true>;
      template class King25EmptyAbs<false>;

      template void King25EffectBoth::countEffectAndPiecesBoth<BLACK>(const NumEffectState&, int&, int&, int&, int&);
      template void King25EffectBoth::countEffectAndPiecesBoth<WHITE>(const NumEffectState&, int&, int&, int&, int&);
    }
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
