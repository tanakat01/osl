#include "osl/eval/experimental/king8.h"

osl::misc::CArray<int, osl::eval::experimental::King8EffectEmptyPosition::DIM>
osl::eval::experimental::King8EffectEmptyPosition::table;
osl::misc::CArray<int, osl::eval::experimental::King8EffectDefensePosition::DIM>
osl::eval::experimental::King8EffectDefensePosition::table;

void osl::eval::experimental::
King8EffectEmptyPosition::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

osl::eval::experimental::King8EffectEmptyPosition::EffectState
osl::eval::experimental::King8EffectEmptyPosition::effectState(
  const NumEffectState &state,
  const Player defense,
  const Direction dir) const
{
  const Position target =
    Board_Table.nextPosition(defense,
			     state.getKingPosition(defense),
			     dir);
  if (!target.isOnBoard() ||
      !state.getPieceAt(target).isEmpty())
    return NOT_EMPTY;

  const int attack_count = state.countEffect(alt(defense), target);
  const int defense_count = state.countEffect(defense, target);

  if (attack_count == 0)
    return NO_EFFECT;
  else if (defense_count == 1)
    return MORE_EFFECT_KING_ONLY;
  else if (attack_count >= defense_count)
    return MORE_EFFECT;
  else
    return LESS_EFFECT;
}

int osl::eval::experimental::
King8EffectEmptyPosition::index(const Direction dir,
				EffectState state) const
{
  return dir * 4 + state;
}

int osl::eval::experimental::
King8EffectEmptyPosition::eval(const osl::state::NumEffectState &state) const
{
  int result = 0;
  for (int i = UL; i <= DR; ++i)
  {
    const Direction dir = static_cast<Direction>(i);
    const EffectState black_effect_state = effectState(state, BLACK, dir);
    if (black_effect_state != NOT_EMPTY)
    {
      result -= table[index(dir, black_effect_state)];
    }
    const EffectState white_effect_state = effectState(state, WHITE, dir);
    if (white_effect_state != NOT_EMPTY)
    {
      result += table[index(dir, white_effect_state)];
    }
  }

  return result;
}


void osl::eval::experimental::
King8EffectDefensePosition::setUp(const Weights &weights)
{
  table.fill(0);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    table[i] = weights.value(i);
  }
}

osl::eval::experimental::King8EffectDefensePosition::EffectState
osl::eval::experimental::King8EffectDefensePosition::effectState(
  const NumEffectState &state,
  const Player defense,
  const Direction dir) const
{
  const Position target =
    Board_Table.nextPosition(defense,
			     state.getKingPosition(defense),
			     dir);
  if (!target.isOnBoard() ||
      !state.getPieceAt(target).isOnBoardByOwner(defense))
    return NOT_EMPTY;

  const int attack_count = state.countEffect(alt(defense), target);
  const int defense_count = state.countEffect(defense, target);

  if (attack_count == 0)
    return NO_EFFECT;
  else if (defense_count == 1 && attack_count > defense_count)
    return MORE_EFFECT_KING_ONLY;
  else if (attack_count > defense_count)
    return MORE_EFFECT;
  else
    return LESS_EFFECT;
}
