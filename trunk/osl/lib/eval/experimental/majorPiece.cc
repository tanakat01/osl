#include "osl/eval/experimental/majorPiece.h"

template <bool Opening, osl::Ptype MajorBasic>
osl::misc::CArray<int, 18>
osl::eval::experimental::MajorY<Opening, MajorBasic>::table;

template <bool Opening, osl::Ptype MajorBasic>
void osl::eval::experimental::
MajorY<Opening, MajorBasic>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}


template <bool Opening>
int osl::eval::experimental::RookPawn<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
RookPawn<Opening>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}

template <bool Opening>
int osl::eval::experimental::RookPawn<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard() && !piece.position().canPromote(piece.owner()) &&
	!state.isPawnMaskSet(piece.owner(), piece.position().x()))
    {
      if (piece.owner() == BLACK)
	result += weight;
      else
	result -= weight;
    }
  }
  return result;
}


osl::misc::CArray<osl::misc::CArray<int, 180>,osl::NStages> osl::eval::experimental::RookPawnY::table;
osl::misc::CArray<osl::misc::CArray<int, 1620>,osl::NStages> osl::eval::experimental::
RookPawnY::y_attack_table;
osl::misc::CArray<osl::misc::CArray<int, 1620>,osl::NStages> osl::eval::experimental::
RookPawnY::y_defense_table;

void osl::eval::experimental::
RookPawnYX::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    RookPawnY::y_attack_table[0][i] = weights.value(i);
    RookPawnY::y_defense_table[0][i] = weights.value(i + ONE_DIM);
    RookPawnY::y_attack_table[1][i] = weights.value(i + ONE_DIM * 2);
    RookPawnY::y_defense_table[1][i] = weights.value(i + ONE_DIM * 3);
    RookPawnY::y_attack_table[2][i] = weights.value(i + ONE_DIM * EndgameIndex * 2);
    RookPawnY::y_defense_table[2][i] = weights.value(i + ONE_DIM * EndgameIndex * 2 + ONE_DIM);
  }
}


void osl::eval::experimental::
RookPawnY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
RookPawnY::eval(const NumEffectState &state,
		const CArray2d<int, 2, 9> &pawns)
{
  CArray<int, osl::EvalStages> result; result.fill(0);
  const CArray<Position,2> kings = {{
    state.getKingPosition<BLACK>(),
    state.getKingPosition<WHITE>(),
  }};
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard())
    {
      if (piece.owner() == BLACK)
      {
	const int pawn_y =
	  pawns[PlayerTraits<BLACK>::index][piece.position().x() - 1];
	result[0] +=
	  table[0][index(piece, pawn_y)] +
	  y_attack_table[0][indexY(kings[WHITE], piece, pawn_y)] +
	  y_defense_table[0][indexY(kings[BLACK], piece, pawn_y)];
	result[1] +=
	  table[1][index(piece, pawn_y)] +
	  y_attack_table[1][indexY(kings[WHITE], piece, pawn_y)] +
	  y_defense_table[1][indexY(kings[BLACK], piece, pawn_y)];
	result[2] +=
	  table[2][index(piece, pawn_y)] +
	  y_attack_table[2][indexY(kings[WHITE], piece, pawn_y)] +
	  y_defense_table[2][indexY(kings[BLACK], piece, pawn_y)];
      }
      else
      {
	int y = pawns[PlayerTraits<WHITE>::index][piece.position().x() - 1];
	if (y != 0)
	  y = 10 - y;
	result[0] -=
	  (table[0][index(piece, y)] +
	   y_attack_table[0][indexY(kings[BLACK], piece, y)] +
	   y_defense_table[0][indexY(kings[WHITE], piece, y)]);
	result[1] -=
	  (table[1][index(piece, y)] +
	   y_attack_table[1][indexY(kings[BLACK], piece, y)] +
	   y_defense_table[1][indexY(kings[WHITE], piece, y)]);
	result[2] -=
	  (table[2][index(piece, y)] +
	   y_attack_table[2][indexY(kings[BLACK], piece, y)] +
	   y_defense_table[2][indexY(kings[WHITE], piece, y)]);
      }
    }
  }
  return result;
}


template <int Stage>
int osl::eval::experimental::AllMajor<Stage>::weight;

template <int Stage>
void osl::eval::experimental::
AllMajor<Stage>::setUp(const Weights &weights)
{
  weight = weights.value(0);
}


template <bool Opening>
osl::misc::CArray<int, 32> osl::eval::experimental::MajorGoldSilverAttacked<Opening>::table;

template <bool Opening>
void osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

template <bool Opening>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::index(
  const NumEffectState &state, Piece piece)
{
  return piece.ptype() + (state.getTurn() == piece.owner() ? 0 : PTYPE_SIZE);
}

template <bool Opening>
template <osl::Ptype PTYPE>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::evalOne(const NumEffectState &state)
{
  int result = 0;
  for (int i = PtypeTraits<PTYPE>::indexMin;
       i < PtypeTraits<PTYPE>::indexLimit;
       ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.isOnBoard() &&
	state.hasEffectBy(alt(piece.owner()), piece.position()))
    {
      const int weight = table[index(state, piece)];
      if (piece.owner() == BLACK)
	result += weight;
      else
	result -= weight;
    }
  }
  return result;
}

template <bool Opening>
int osl::eval::experimental::
MajorGoldSilverAttacked<Opening>::eval(const NumEffectState &state)
{
  int result = 0;
  result += evalOne<ROOK>(state);
  result += evalOne<BISHOP>(state);
  result += evalOne<GOLD>(state);
  result += evalOne<SILVER>(state);

  return result;
}

osl::misc::CArray<osl::misc::CArray<int, 612>,3> osl::eval::experimental::RookEffectBase::attack_table;
osl::misc::CArray<osl::misc::CArray<int, 612>,3> osl::eval::experimental::RookEffectBase::defense_table;
osl::misc::CArray<osl::misc::CArray<int, 32>,3> osl::eval::experimental::RookEffectBase::piece_table;
osl::misc::CArray<osl::misc::CArray<int, 19584>,3> osl::eval::experimental::RookEffectBase::piece_attack_table;
osl::misc::CArray<osl::misc::CArray<int, 19584>,3> osl::eval::experimental::RookEffectBase::piece_defense_table;

template <osl::Player Owner>
inline
void osl::eval::experimental::RookEffectBase::evalOne(
  const NumEffectState &state,
  const Piece rook,
  const Offset dir,
  Position alt_king, Position self_king,
  int dy,
  CArray<int, EvalStages> &result)
{
  assert((dir.dy()==0) == (dy==0));
  Position pos = rook.position() + dir;
  Piece p;
  const bool horizontal = (dy == 0);
  for (; (p=state.getPieceAt(pos)).isEmpty();
       pos += dir)
  {
    const int attack_index = index(Owner, alt_king, pos, dy == 0,
				   rook.isPromoted());
    const int defense_index =
      index(Owner, self_king, pos, dy == 0, rook.isPromoted());
    CArray<int, EvalStages> val = {{
      attack_table[0][attack_index] + defense_table[0][defense_index],
      attack_table[1][attack_index] + defense_table[1][defense_index],
      attack_table[2][attack_index] + defense_table[2][defense_index]
    }};
    for (int i=0; i<EvalStages; ++i)
      result[i] += (Owner == BLACK ? val[i] : -val[i]);
  }
  int index, index_attack, index_defense;
  assert(p == state.getPieceAt(pos));
  if (p.isPiece())
  {
    PtypeO ptypeO = p.ptypeO();
    if (Owner == BLACK)
    {
      index = ptypeO - PTYPEO_MIN;
    }
    else
    {
      index = newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO)) - PTYPEO_MIN;
    }
    index_attack = indexPieceRelative<Owner>(pos, alt_king, ptypeO,
					     horizontal, rook.isPromoted());
    index_defense = indexPieceRelative<Owner>(pos, self_king, ptypeO,
					      horizontal, rook.isPromoted());
  }
  else
  {
    index = PTYPEO_EDGE - PTYPEO_MIN;
    index_defense = index_attack =
      0 + 0 + (PTYPEO_EDGE - PTYPEO_MIN) * 17 * 9 +
      (horizontal ? 4896 : 0) + (rook.isPromoted() ? 9792 : 0) + 0;
  }
  CArray<int, EvalStages> val = {{
    piece_table[0][index] + piece_attack_table[0][index_attack] +
    piece_defense_table[0][index_defense],
    piece_table[1][index] + piece_attack_table[1][index_attack] +
    piece_defense_table[1][index_defense],
    piece_table[2][index] + piece_attack_table[2][index_attack] +
    piece_defense_table[2][index_defense]
  }};
  for (int i=0; i<EvalStages; ++i)
    result[i] += (Owner == BLACK) ? val[i] : -val[i];
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
RookEffectBase::eval(const NumEffectState &state)
{
  const CArray<Position,2> kings = {{ 
    state.getKingPosition(BLACK), 
    state.getKingPosition(WHITE), 
  }};
  CArray<int, EvalStages> result;
  result.fill(0);
  for (int i = PtypeTraits<ROOK>::indexMin; i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (! p.isOnBoard()) continue;
    if (p.owner() == BLACK)
    {
      evalOne<BLACK>(state, p, DirectionPlayerTraits<L,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], 0, result);
      evalOne<BLACK>(state, p, DirectionPlayerTraits<R,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], 0, result);
      evalOne<BLACK>(state, p, DirectionPlayerTraits<U,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], 1, result);
      evalOne<BLACK>(state, p, DirectionPlayerTraits<D,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], 1, result);
    }
    else 
    {
      evalOne<WHITE>(state, p, DirectionPlayerTraits<L,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], 0, result);
      evalOne<WHITE>(state, p, DirectionPlayerTraits<R,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], 0, result);
      evalOne<WHITE>(state, p, DirectionPlayerTraits<U,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], 1, result);
      evalOne<WHITE>(state, p, DirectionPlayerTraits<D,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], 1, result);
    }
  }
  return result;
}

template <int Stage>
void osl::eval::experimental::RookEffect<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    attack_table[Stage][i] = weights.value(i);
    defense_table[Stage][i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::RookEffectPiece::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 32; ++i)
  {
    RookEffectBase::piece_table[0][i] = weights.value(i);
    RookEffectBase::piece_table[1][i] = weights.value(i + 32);
    RookEffectBase::piece_table[2][i] = weights.value(i + 32*EndgameIndex);
  }
}

void osl::eval::experimental::
RookEffectPieceKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    piece_attack_table[0][i] = weights.value(i);
    piece_defense_table[0][i] = weights.value(i + ONE_DIM);
    piece_attack_table[1][i] = weights.value(i + ONE_DIM*2);
    piece_defense_table[1][i] = weights.value(i + ONE_DIM*3);
    piece_attack_table[2][i] = weights.value(i + ONE_DIM * EndgameIndex * 2);
    piece_defense_table[2][i] = weights.value(i + ONE_DIM * EndgameIndex * 2 + ONE_DIM);
  }
}



osl::misc::CArray<osl::misc::CArray<int, 256>,3> osl::eval::experimental::RookPromoteDefense::promote_defense_table;

void osl::eval::experimental::RookPromoteDefense::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    promote_defense_table[0][i] = weights.value(i);
    promote_defense_table[1][i] = weights.value(i + ONE_DIM);
    promote_defense_table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
RookPromoteDefense::eval(const NumEffectState &state)
{
  CArray<int, EvalStages> result; result.fill(0);
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece rook = state.getPieceOf(i);
    if (rook.isOnBoard() && !rook.isPromoted() &&
	!rook.position().canPromote(rook.owner()))
    {
      for (Position pos = Board_Table.nextPosition(rook.owner(),
						   rook.position(), U);
	   pos.isOnBoard();
	   pos = Board_Table.nextPosition(rook.owner(),
					  pos, U))
      {
	const Piece attacked = state.getPieceAt(pos);
	if (!attacked.isEmpty())
	{
	  if (attacked.owner() != rook.owner())
	  {
	    const NumBitmapEffect effect = state.getEffect(pos);
	    if (effect.countEffect(attacked.owner()) == 1)
	    {
	      PieceMask mask = effect & state.getOnBoardMask(attacked.owner());
	      const Piece effect_piece = state.getPieceOf(mask.takeOneBit());
	      const int index = attacked.ptype() * 16 + effect_piece.ptype();
	      if (rook.owner() == BLACK)
	      {
		result[0] += promote_defense_table[0][index];
		result[1] += promote_defense_table[1][index];
		result[EndgameIndex] += promote_defense_table[2][index];
	      }
	      else
	      {
		result[0] -= promote_defense_table[0][index];
		result[1] -= promote_defense_table[1][index];
		result[EndgameIndex] -= promote_defense_table[2][index];
	      }
	    }
	  }
	  break;
	}
      }
    }
  }
  return result;
}



osl::misc::CArray<osl::misc::CArray<int, 612>,3> osl::eval::experimental::BishopEffectBase::attack_table;
osl::misc::CArray<osl::misc::CArray<int, 612>,3> osl::eval::experimental::BishopEffectBase::defense_table;
osl::misc::CArray<osl::misc::CArray<int, 32>,3> osl::eval::experimental::BishopEffectBase::piece_table;
osl::misc::CArray<osl::misc::CArray<int, 19584>,3> osl::eval::experimental::BishopEffectBase::piece_attack_table;
osl::misc::CArray<osl::misc::CArray<int, 19584>,3> osl::eval::experimental::BishopEffectBase::piece_defense_table;

template <osl::Player Owner>
inline
void osl::eval::experimental::BishopEffectBase::evalOne(
  const NumEffectState &state,
  const Piece bishop,
  const Offset offset,
  Position alt_king, Position self_king, bool urdl,
  CArray<int, EvalStages> &result)
{
  Position pos = bishop.position() + offset;
  Piece p;
  for (;
       (p=state.getPieceAt(pos)).isEmpty();
       pos += offset)
  {
    const int attack_index = index(Owner, alt_king,
				   pos, urdl,
				   bishop.isPromoted());
    const int defense_index = index(Owner, self_king,
				    pos, urdl,
				    bishop.isPromoted());
    CArray<int, EvalStages> val = {{
      attack_table[0][attack_index] + defense_table[0][defense_index],
      attack_table[1][attack_index] + defense_table[1][defense_index],
      attack_table[2][attack_index] + defense_table[2][defense_index]
    }};
    for (int i=0; i<EvalStages; ++i)
      result[i] += (Owner == BLACK ? val[i] : -val[i]);
  }
  int index, index_attack, index_defense;
  assert(p == state.getPieceAt(pos));
  if (p.isPiece())
  {
    PtypeO ptypeO = p.ptypeO();
    if (Owner == BLACK)
    {
      index = ptypeO - PTYPEO_MIN;
    }
    else
    {
      index = newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO)) - PTYPEO_MIN;
    }
    index_attack = indexPieceRelative<Owner>(pos, alt_king, ptypeO,
					     urdl, bishop.isPromoted());
    index_defense = indexPieceRelative<Owner>(pos, self_king, ptypeO,
					      urdl, bishop.isPromoted());
  }
  else
  {
    index = PTYPEO_EDGE - PTYPEO_MIN;
    index_defense = index_attack =
      0 + 0 + (PTYPEO_EDGE - PTYPEO_MIN) * 17 * 9 +
      (urdl ? 4896 : 0) + (bishop.isPromoted() ? 9792 : 0) + 0;
  }
  CArray<int,EvalStages> val = {{
    piece_table[0][index] + piece_attack_table[0][index_attack] +
    piece_defense_table[0][index_defense],
    piece_table[1][index] + piece_attack_table[1][index_attack] +
    piece_defense_table[1][index_defense],
    piece_table[2][index] + piece_attack_table[2][index_attack] +
    piece_defense_table[2][index_defense]
  }};
  for (int i=0; i<EvalStages; ++i)
    result[i] += (Owner == BLACK) ? val[i] : -val[i];
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
BishopEffectBase::eval(const NumEffectState &state)
{
  const CArray<Position,2> kings = {{ 
    state.getKingPosition(BLACK), 
    state.getKingPosition(WHITE), 
  }};

  CArray<int, EvalStages> result;
  result.fill(0);
  for (int i = PtypeTraits<BISHOP>::indexMin; i < PtypeTraits<BISHOP>::indexLimit;
       ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (! p.isOnBoard()) continue;
    if (p.owner() == BLACK)
    {
      evalOne<BLACK>(state, p, DirectionPlayerTraits<UL,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], false, result);
      evalOne<BLACK>(state, p, DirectionPlayerTraits<UR,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], true, result);
      evalOne<BLACK>(state, p, DirectionPlayerTraits<DL,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], true, result);
      evalOne<BLACK>(state, p, DirectionPlayerTraits<DR,BLACK>::offset(),
		     kings[WHITE], kings[BLACK], false, result);
    }
    else
    {
      evalOne<WHITE>(state, p, DirectionPlayerTraits<UL,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], false, result);
      evalOne<WHITE>(state, p, DirectionPlayerTraits<UR,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], true, result);
      evalOne<WHITE>(state, p, DirectionPlayerTraits<DL,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], true, result);
      evalOne<WHITE>(state, p, DirectionPlayerTraits<DR,WHITE>::offset(),
		     kings[BLACK], kings[WHITE], false, result);
    }
  }
  return result;
}

template <int Stage>
void osl::eval::experimental::BishopEffect<Stage>::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    attack_table[Stage][i] = weights.value(i);
    defense_table[Stage][i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::BishopEffectPiece::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 32; ++i)
  {
    BishopEffectBase::piece_table[0][i] = weights.value(i);
    BishopEffectBase::piece_table[1][i] = weights.value(i + 32);
    BishopEffectBase::piece_table[2][i] = weights.value(i + 32*EndgameIndex);
  }
}


void osl::eval::experimental::
BishopEffectPieceKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    piece_attack_table[0][i] = weights.value(i);
    piece_defense_table[0][i] = weights.value(i + ONE_DIM);
    piece_attack_table[1][i] = weights.value(i + ONE_DIM * 2);
    piece_defense_table[1][i] = weights.value(i + ONE_DIM * 3);
    piece_attack_table[2][i] = weights.value(i + ONE_DIM * EndgameIndex * 2);
    piece_defense_table[2][i] = weights.value(i + ONE_DIM * EndgameIndex * 2 + ONE_DIM);
  }
}

osl::misc::CArray<osl::misc::CArray<int, 32>,3> osl::eval::experimental::BishopHead::table;
osl::misc::CArray<osl::misc::CArray<int, 4896>,3> osl::eval::experimental::BishopHead::king_table;


void osl::eval::experimental::BishopHead::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

void osl::eval::experimental::
BishopHeadKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    BishopHead::king_table[0][i] = weights.value(i);
    BishopHead::king_table[1][i] = weights.value(i + ONE_DIM);
    BishopHead::king_table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
BishopHead::eval(const NumEffectState &state)
{
  CArray<int, EvalStages> result; result.fill(0);
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit;
       ++i)
  {
    const Piece p = state.getPieceOf(i);
    if (p.isOnBoard() && !p.isPromoted())
    {
      const Position up = Board_Table.nextPosition(p.owner(), p.position(), U);
      if (up.isOnBoard() && !state.hasEffectBy(p.owner(), up))
      {
	const Position king = state.getKingPosition(p.owner());
	const PtypeO ptypeo = state.getPieceAt(up).ptypeO();
	const int idx = index(p.owner(), ptypeo);
	const int index_k = indexK(p.owner(), ptypeo,
				   std::abs(p.position().x() - king.x()),
				   p.position().y() - king.y());
	CArray<int, EvalStages> values = {{
	  table[0][idx] + king_table[0][index_k],
	  table[1][idx] + king_table[1][index_k],
	  table[2][idx] + king_table[2][index_k],
	}};
	if (p.owner() == BLACK)
	{
	  for (int i=0; i<EvalStages; ++i)
	    result[i] += values[i];
	}
	else
	{
	  for (int i=0; i<EvalStages; ++i)
	    result[i] -= values[i];
	}
      }
    }
  }
  return result;
}


osl::misc::CArray<osl::misc::CArray<int, 374544>,osl::NStages> osl::eval::experimental::KingRookBishop::table;

void osl::eval::experimental::KingRookBishop::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    table[0][i] = weights.value(i);
    table[1][i] = weights.value(i + ONE_DIM);
    table[2][i] = weights.value(i + ONE_DIM*EndgameIndex);
  }
}

osl::misc::CArray<int, osl::EvalStages> osl::eval::experimental::
KingRookBishop::eval(const NumEffectState &state)
{
  CArray<int, EvalStages> result; result.fill(0);
  const CArray<Position,2> kings = {{
      state.getKingPosition(BLACK),
      state.getKingPosition(WHITE),
    }};
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit;
       ++i)
  {
    const Piece rook = state.getPieceOf(i);
    if (!rook.isOnBoard())
    {
      continue;
    }
    for (int j = PtypeTraits<BISHOP>::indexMin;
	 j < PtypeTraits<BISHOP>::indexLimit;
	 ++j)
    {
      const Piece bishop = state.getPieceOf(j);
      if (!bishop.isOnBoard())
      {
	continue;
      }
      for (int k = 0; k < EvalStages; ++k)
      {
	result[k] += table[k][index<BLACK>(kings[BLACK], rook, bishop)];
	result[k] -= table[k][index<WHITE>(kings[WHITE], rook, bishop)];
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
      template class MajorY<true, ROOK>;
      template class MajorY<false, ROOK>;
      template class MajorY<true, BISHOP>;
      template class MajorY<false, BISHOP>;
      template class RookPawn<true>;
      template class RookPawn<false>;
      template class RookEffect<0>;
      template class RookEffect<1>;
      template class RookEffect<2>;
      template class BishopEffect<0>;
      template class BishopEffect<1>;
      template class BishopEffect<2>;
      template class AllMajor<0>;
      template class AllMajor<1>;
      template class AllMajor<2>;
      template class MajorGoldSilverAttacked<true>;
      template class MajorGoldSilverAttacked<false>;
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
