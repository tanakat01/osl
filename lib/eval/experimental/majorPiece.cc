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


osl::misc::CArray<int, 180> osl::eval::experimental::RookPawnY::opening_table;
osl::misc::CArray<int, 180> osl::eval::experimental::RookPawnY::ending_table;
osl::misc::CArray<int, 1620> osl::eval::experimental::
RookPawnY::opening_y_attack_table;
osl::misc::CArray<int, 1620> osl::eval::experimental::
RookPawnY::ending_y_attack_table;
osl::misc::CArray<int, 1620> osl::eval::experimental::
RookPawnY::opening_y_defense_table;
osl::misc::CArray<int, 1620> osl::eval::experimental::
RookPawnY::ending_y_defense_table;

void osl::eval::experimental::
RookPawnYX::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    RookPawnY::opening_y_attack_table[i] = weights.value(i);
    RookPawnY::opening_y_defense_table[i] = weights.value(i + ONE_DIM);
    RookPawnY::ending_y_attack_table[i] = weights.value(i + ONE_DIM * 2);
    RookPawnY::ending_y_defense_table[i] = weights.value(i + ONE_DIM * 3);
  }
}


void osl::eval::experimental::
RookPawnY::setUp(const Weights &weights)
{
  for (int i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
RookPawnY::eval(const NumEffectState &state,
		const CArray2d<int, 2, 9> &pawns)
{
  CArray<int, 2> result = {{0, 0}};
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
	  opening_table[index(piece, pawn_y)] +
	  opening_y_attack_table[indexY(kings[WHITE], piece, pawn_y)] +
	  opening_y_defense_table[indexY(kings[BLACK], piece, pawn_y)];
	result[1] +=
	  ending_table[index(piece, pawn_y)] +
	  ending_y_attack_table[indexY(kings[WHITE], piece, pawn_y)] +
	  ending_y_defense_table[indexY(kings[BLACK], piece, pawn_y)];
      }
      else
      {
	int y = pawns[PlayerTraits<WHITE>::index][piece.position().x() - 1];
	if (y != 0)
	  y = 10 - y;
	result[0] -=
	  (opening_table[index(piece, y)] +
	   opening_y_attack_table[indexY(kings[BLACK], piece, y)] +
	   opening_y_defense_table[indexY(kings[WHITE], piece, y)]);
	result[1] -=
	  (ending_table[index(piece, y)] +
	   ending_y_attack_table[indexY(kings[BLACK], piece, y)] +
	   ending_y_defense_table[indexY(kings[WHITE], piece, y)]);
      }
    }
  }
  return result;
}


template <bool Opening>
int osl::eval::experimental::AllMajor<Opening>::weight;

template <bool Opening>
void osl::eval::experimental::
AllMajor<Opening>::setUp(const Weights &weights)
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

osl::misc::CArray<int, 612> osl::eval::experimental::RookEffectBase::opening_attack_table;
osl::misc::CArray<int, 612> osl::eval::experimental::RookEffectBase::ending_attack_table;
osl::misc::CArray<int, 612> osl::eval::experimental::RookEffectBase::opening_defense_table;
osl::misc::CArray<int, 612> osl::eval::experimental::RookEffectBase::ending_defense_table;
osl::misc::CArray<int, 32> osl::eval::experimental::RookEffectBase::piece_opening_table;
osl::misc::CArray<int, 32> osl::eval::experimental::RookEffectBase::piece_ending_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::RookEffectBase::piece_opening_attack_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::RookEffectBase::piece_ending_attack_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::RookEffectBase::piece_opening_defense_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::RookEffectBase::piece_ending_defense_table;

template <osl::Player Owner>
inline
void osl::eval::experimental::RookEffectBase::evalOne(
  const NumEffectState &state,
  const Piece rook,
  const Offset dir,
  Position alt_king, Position self_king,
  int dy,
  CArray<int, 2> &result)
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
    const int opening_weight = opening_attack_table[attack_index] +
      opening_defense_table[defense_index];
    const int ending_weight = ending_attack_table[attack_index] +
      ending_defense_table[defense_index];
    result[0] += (Owner == BLACK ? opening_weight : -opening_weight);
    result[1] += (Owner == BLACK ? ending_weight : -ending_weight);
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
  if (Owner == BLACK)
  {
    result[0] += piece_opening_table[index] +
      piece_opening_attack_table[index_attack] +
      piece_opening_defense_table[index_defense];
    result[1] += piece_ending_table[index] +
      piece_ending_attack_table[index_attack] +
      piece_ending_defense_table[index_defense];
  }
  else
  {
    result[0] -= (piece_opening_table[index] +
		  piece_opening_attack_table[index_attack] +
		  piece_opening_defense_table[index_defense]);
    result[1] -= (piece_ending_table[index] +
		  piece_ending_attack_table[index_attack] +
		  piece_ending_defense_table[index_defense]);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
RookEffectBase::eval(const NumEffectState &state)
{
  const CArray<Position,2> kings = {{ 
    state.getKingPosition(BLACK), 
    state.getKingPosition(WHITE), 
  }};
  CArray<int, 2> result;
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

void osl::eval::experimental::RookEffectOpening::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_attack_table[i] = weights.value(i);
    opening_defense_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::RookEffectEnding::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    ending_attack_table[i] = weights.value(i);
    ending_defense_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::RookEffectPiece::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 32; ++i)
  {
    RookEffectBase::piece_opening_table[i] = weights.value(i);
    RookEffectBase::piece_ending_table[i] = weights.value(i + 32);
  }
}

void osl::eval::experimental::
RookEffectPieceKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    piece_opening_attack_table[i] = weights.value(i);
    piece_opening_defense_table[i] = weights.value(i + ONE_DIM);
    piece_ending_attack_table[i] = weights.value(i + ONE_DIM * 2);
    piece_ending_defense_table[i] = weights.value(i + ONE_DIM * 3);
  }
}



osl::misc::CArray<int, 256> osl::eval::experimental::RookPromoteDefense::promote_defense_opening_table;
osl::misc::CArray<int, 256> osl::eval::experimental::RookPromoteDefense::promote_defense_ending_table;

void osl::eval::experimental::RookPromoteDefense::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    promote_defense_opening_table[i] = weights.value(i);
    promote_defense_ending_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
RookPromoteDefense::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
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
		result[0] += promote_defense_opening_table[index];
		result[1] += promote_defense_ending_table[index];
	      }
	      else
	      {
		result[0] -= promote_defense_opening_table[index];
		result[1] -= promote_defense_ending_table[index];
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



osl::misc::CArray<int, 612> osl::eval::experimental::BishopEffectBase::opening_attack_table;
osl::misc::CArray<int, 612> osl::eval::experimental::BishopEffectBase::ending_attack_table;
osl::misc::CArray<int, 612> osl::eval::experimental::BishopEffectBase::opening_defense_table;
osl::misc::CArray<int, 612> osl::eval::experimental::BishopEffectBase::ending_defense_table;
osl::misc::CArray<int, 32> osl::eval::experimental::BishopEffectBase::piece_opening_table;
osl::misc::CArray<int, 32> osl::eval::experimental::BishopEffectBase::piece_ending_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::BishopEffectBase::piece_opening_attack_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::BishopEffectBase::piece_ending_attack_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::BishopEffectBase::piece_opening_defense_table;
osl::misc::CArray<int, 19584> osl::eval::experimental::BishopEffectBase::piece_ending_defense_table;

template <osl::Player Owner>
inline
void osl::eval::experimental::BishopEffectBase::evalOne(
  const NumEffectState &state,
  const Piece bishop,
  const Offset offset,
  Position alt_king, Position self_king, bool urdl,
  CArray<int, 2> &result)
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
    const int opening_weight =
      opening_attack_table[attack_index] +
      opening_defense_table[defense_index];
    const int ending_weight =
      ending_attack_table[attack_index] +
      ending_defense_table[defense_index];
    result[0] += (Owner == BLACK ? opening_weight : -opening_weight);
    result[1] += (Owner == BLACK ? ending_weight : -ending_weight);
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
  if (Owner == BLACK)
  {
    result[0] += piece_opening_table[index] +
      piece_opening_attack_table[index_attack] +
      piece_opening_defense_table[index_defense];
    result[1] += piece_ending_table[index] +
      piece_ending_attack_table[index_attack] +
      piece_ending_defense_table[index_defense];
  }
  else
  {
    result[0] -= (piece_opening_table[index] +
		  piece_opening_attack_table[index_attack] +
		  piece_opening_defense_table[index_defense]);
    result[1] -= (piece_ending_table[index] +
		  piece_ending_attack_table[index_attack] +
		  piece_ending_defense_table[index_defense]);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
BishopEffectBase::eval(const NumEffectState &state)
{
  const CArray<Position,2> kings = {{ 
    state.getKingPosition(BLACK), 
    state.getKingPosition(WHITE), 
  }};

  CArray<int, 2> result;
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

void osl::eval::experimental::BishopEffectOpening::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_attack_table[i] = weights.value(i);
    opening_defense_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::BishopEffectEnding::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    ending_attack_table[i] = weights.value(i);
    ending_defense_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::BishopEffectPiece::setUp(const Weights &weights)
{
  for (size_t i = 0; i < 32; ++i)
  {
    BishopEffectBase::piece_opening_table[i] = weights.value(i);
    BishopEffectBase::piece_ending_table[i] = weights.value(i + 32);
  }
}


void osl::eval::experimental::
BishopEffectPieceKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    piece_opening_attack_table[i] = weights.value(i);
    piece_opening_defense_table[i] = weights.value(i + ONE_DIM);
    piece_ending_attack_table[i] = weights.value(i + ONE_DIM * 2);
    piece_ending_defense_table[i] = weights.value(i + ONE_DIM * 3);
  }
}

osl::misc::CArray<int, 32> osl::eval::experimental::BishopHead::opening_table;
osl::misc::CArray<int, 32> osl::eval::experimental::BishopHead::ending_table;
osl::misc::CArray<int, 4896> osl::eval::experimental::BishopHead::opening_king_table;
osl::misc::CArray<int, 4896> osl::eval::experimental::BishopHead::ending_king_table;


void osl::eval::experimental::BishopHead::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    opening_table[i] = weights.value(i);
    ending_table[i] = weights.value(i + ONE_DIM);
  }
}

void osl::eval::experimental::
BishopHeadKingRelative::setUp(const Weights &weights)
{
  for (size_t i = 0; i < ONE_DIM; ++i)
  {
    BishopHead::opening_king_table[i] = weights.value(i);
    BishopHead::ending_king_table[i] = weights.value(i + ONE_DIM);
  }
}

osl::misc::CArray<int, 2> osl::eval::experimental::
BishopHead::eval(const NumEffectState &state)
{
  CArray<int, 2> result = {{0, 0}};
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
	if (p.owner() == BLACK)
	{
	  result[0] += opening_table[idx] + opening_king_table[index_k];
	  result[1] += ending_table[idx] + ending_king_table[index_k];
	}
	else
	{
	  result[0] -= (opening_table[idx] + opening_king_table[index_k]);
	  result[1] -= (ending_table[idx] + ending_king_table[index_k]);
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
      template class MajorY<true, ROOK>;
      template class MajorY<false, ROOK>;
      template class MajorY<true, BISHOP>;
      template class MajorY<false, BISHOP>;
      template class RookPawn<true>;
      template class RookPawn<false>;
      template class AllMajor<true>;
      template class AllMajor<false>;
      template class MajorGoldSilverAttacked<true>;
      template class MajorGoldSilverAttacked<false>;
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
