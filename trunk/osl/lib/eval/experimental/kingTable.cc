#include "osl/eval/experimental/kingTable.h"

osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelative::attack_table;
osl::misc::CArray2d<int, osl::PTYPE_SIZE, 17 * 9> osl::eval::experimental::KingPieceRelative::defense_table;

void osl::eval::experimental::
KingPieceRelative::setUp(const Weights &weights)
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
KingPieceRelative::index(const NumEffectState &state,
			 const PtypeO ptypeO,
			 const Position position,
			 bool same_king) const
{
  const Position king = state.getKingPosition(
    same_king ? getOwner(ptypeO) : alt(getOwner(ptypeO)));
  return std::abs(position.x() - king.x()) * 17 +
    (getOwner(ptypeO) == BLACK ? (king.y() - position.y()) :
     (position.y() - king.y())) + 8;
}

int osl::eval::experimental::
KingPieceRelative::index(const NumEffectState &state,
			 const Piece piece,
			 bool same_king) const
{
  return index(state, piece.ptypeO(), piece.position(), same_king);
}

int osl::eval::experimental::
KingPieceRelative::eval(const NumEffectState &state) const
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

int osl::eval::experimental::
KingPieceRelative::evalWithUpdate(const NumEffectState &state,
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
