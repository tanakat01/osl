#include "osl/progress/experimental/testProgress.h"
#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/midgame.h"
#include "osl/pieceStand.h"
#include "osl/oslConfig.h"
#include <iostream>
#include <fstream>

osl::misc::CArray<int, 25>
osl::progress::experimental::TestProgress::effect_weight;
osl::misc::CArray<int, 225>
osl::progress::experimental::TestProgress::effect_x_weight;
osl::misc::CArray<int, 225>
osl::progress::experimental::TestProgress::effect_y_weight;
osl::misc::CArray<int, osl::Piece::SIZE>
osl::progress::experimental::TestProgress::stand_weight;
osl::misc::CArray<int, 1125>
osl::progress::experimental::TestProgress::attack5x5_weight;
osl::misc::CArray<int, 5625>
osl::progress::experimental::TestProgress::attack5x5_x_weight;
osl::misc::CArray<int, 10125>
osl::progress::experimental::TestProgress::attack5x5_y_weight;
osl::misc::CArray<int, 75>
osl::progress::experimental::TestProgress::effectstate_weight;
osl::misc::CArray<int, 25>
osl::progress::experimental::TestProgress::effect_defense_weight;
osl::misc::CArray<int, 225>
osl::progress::experimental::TestProgress::effect_per_effect;
osl::misc::CArray<int, 225>
osl::progress::experimental::TestProgress::effect_per_effect_defense;
osl::misc::CArray<int, 2025>
osl::progress::experimental::TestProgress::effect_per_effect_y;
int osl::progress::experimental::TestProgress::max_progress;
bool osl::progress::experimental::TestProgress::initialized_flag;

bool osl::progress::experimental::TestProgress::setUp(const char *filename)
{
  if (initialized_flag)
    return true;

  std::ifstream is(filename);
  int read_count = 0;

  osl::eval::experimental::Weights weights(25);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effect_weight[i] = val;
    ++read_count;
  }
  for (size_t i = 0; i < 225; ++i)
  {
    int val;
    is >> val;
    effect_x_weight[i] = val;
    ++read_count;
  }
  for (size_t i = 0; i < 225; ++i)
  {
    int val;
    is >> val;
    effect_y_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(Piece::SIZE);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    stand_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(1125);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    attack5x5_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(75);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effectstate_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(25);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effect_defense_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(225);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effect_per_effect[i] = val;
    ++read_count;
  }
  weights.resetDimension(5625);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    attack5x5_x_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(10125);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    attack5x5_y_weight[i] = val;
    ++read_count;
  }
  weights.resetDimension(225);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effect_per_effect_defense[i] = val;
    ++read_count;
  }

  weights.resetDimension(2025);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effect_per_effect_y[i] = val;
    ++read_count;
  }
  {
    int val;
    is >> val;
    max_progress = val;
    ++read_count;
#ifdef EVAL_QUAD
    while (((max_progress/4) % 3) && max_progress > 0)
      --max_progress;
#endif
  }

  initialized_flag = is;
  if (!initialized_flag)
  {
    std::cerr << "Failed to load TestProgress data " << read_count << std::endl;
  }
  return initialized_flag;
}

bool osl::progress::experimental::TestProgress::setUp()
{
  std::string filename = OslConfig::home();
  filename += "/data/test-progress.txt";
  return setUp(filename.c_str());  
}

template <osl::Player P>
void osl::progress::experimental::TestProgress::progressOne(
  const NumEffectState &state, int &attack, int &defense)
{
  const Position king = state.getKingPosition<P>();
  const Position center = Centering5x3::adjustCenter(king);
  const int min_x = center.x() - 2;
  const int min_y = center.y() - 1;

  attack = defense = 0;
  for (int dx=0; dx<5; ++dx)
  {
    for (int dy=0; dy<3; ++dy)
    {
      const Position target(min_x+dx,min_y+dy);
      const int attack_count =
	state.countEffect(PlayerTraits<P>::opponent, target);
      const int defense_count =
	state.countEffect(P, target);
      attack += attack_count *
	(effect_weight[index<P>(king, target)] +
	 effect_x_weight[indexX<P>(king, target)] +
	 effect_y_weight[indexY<P>(king, target)]) +
	effect_per_effect[indexPerEffect<P>(king, target, attack_count)] +
	effect_per_effect_y[indexPerEffectY<P>(king, target, attack_count)] ;
      defense +=
	defense_count * effect_defense_weight[index<P>(king, target)] +
	effect_per_effect_defense[indexPerEffect<P>(king, target, defense_count)];
    }
  }
}

template <osl::Player P>
void osl::progress::experimental::TestProgress::updateAttack5x5PiecesAndState(
  const NumEffectState &state)
{
  const Position king = state.getKingPosition<P>();
  const int min_x = std::max(1, king.x() - 2);
  const int max_x = std::min(9, king.x() + 2);
  const int min_y = std::max(1, king.y() - 2);
  const int max_y = std::min(9, king.y() + 2);
  effect_progresses[PlayerTraits<P>::index] = 0;

  PieceMask mask;
  for (int y = min_y; y <= max_y; ++y)
  {
    for (int x = min_x; x <= max_x; ++x)
    {
      const Position target(x, y);
      const NumBitmapEffect effect = state.getEffect(target);
      const int effect_diff =
	effect.countEffect(PlayerTraits<P>::opponent) -
	effect.countEffect(P);
      const int x_diff = std::abs(x - king.x());
      const int y_diff = (P == WHITE ? king.y() - y : y - king.y());
      int index = std::max(std::min(effect_diff, 2), -2) + 2 + 5 * x_diff +
	5 * 3 * (y_diff + 2);
      effect_progresses[PlayerTraits<P>::index] += effectstate_weight[index];
      mask |= effect;
    }
  }
  updateAttack5x5Pieces<P>(mask, state);
}

template <osl::Player P>
void osl::progress::experimental::TestProgress::updateAttack5x5Pieces(
  PieceMask mask, const NumEffectState& state)
{
  const Player attack = PlayerTraits<P>::opponent;
  mask &= state.getOnBoardMask(attack);

  rook[attack] = mask.selectBit<ROOK>().countBit();
  bishop[attack] = mask.selectBit<BISHOP>().countBit();
  gold[attack] = mask.selectBit<GOLD>().countBit();
  silver[attack] = mask.selectBit<SILVER>().countBit();
  PieceMask promoted_pieces = mask & state.promotedPieces();
  promoted_pieces.clearBit<ROOK>();
  promoted_pieces.clearBit<BISHOP>();
  promoted[attack] =
    std::min(promoted_pieces.countBit(), 4);
}

template <osl::Player P>
int osl::progress::experimental::TestProgress::attack5x5Value(
  const NumEffectState &state) const
{
  const Player attack = PlayerTraits<P>::opponent;
  int king_x = state.getKingPosition<P>().x();
  if (king_x > 5)
    king_x = 10 - king_x;
  const int king_y = (P == BLACK ? state.getKingPosition<P>().y() :
		      10 - state.getKingPosition<P>().y());
  return (attack5x5_weight[index5x5(
	      rook[attack] + state.countPiecesOnStand<ROOK>(attack),
	      bishop[attack] + state.countPiecesOnStand<BISHOP>(attack),
	      gold[attack] + state.countPiecesOnStand<GOLD>(attack),
	      silver[attack] + state.countPiecesOnStand<SILVER>(attack),
	      promoted[attack])] +
	  attack5x5_x_weight[index5x5x(
	      rook[attack] + state.countPiecesOnStand<ROOK>(attack),
	      bishop[attack] + state.countPiecesOnStand<BISHOP>(attack),
	      gold[attack] + state.countPiecesOnStand<GOLD>(attack),
	      silver[attack] + state.countPiecesOnStand<SILVER>(attack),
	      promoted[attack], king_x)] +
	  attack5x5_y_weight[index5x5y(
	      rook[attack] + state.countPiecesOnStand<ROOK>(attack),
	      bishop[attack] + state.countPiecesOnStand<BISHOP>(attack),
	      gold[attack] + state.countPiecesOnStand<GOLD>(attack),
	      silver[attack] + state.countPiecesOnStand<SILVER>(attack),
	      promoted[attack], king_y)]);
}

osl::progress::experimental::TestProgress::TestProgress(
  const NumEffectState &state)
{
  assert(initialized_flag);
  
  progressOne<BLACK>(state,
		     progresses[PlayerTraits<BLACK>::index],
		     defenses[PlayerTraits<WHITE>::index]);
  progressOne<WHITE>(state,
		     progresses[PlayerTraits<WHITE>::index],
		     defenses[PlayerTraits<BLACK>::index]);
  updateAttack5x5PiecesAndState<BLACK>(state);
  updateAttack5x5PiecesAndState<WHITE>(state);
  attack5x5_progresses[PlayerTraits<BLACK>::index] =
    attack5x5Value<BLACK>(state);
  attack5x5_progresses[PlayerTraits<WHITE>::index] =
    attack5x5Value<WHITE>(state);
  stand_progresses.fill(0);
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    const int black_count =
      state.countPiecesOnStand(osl::BLACK, osl::PieceStand::order[i]);
    const int white_count =
      state.countPiecesOnStand(osl::WHITE, osl::PieceStand::order[i]);
    for (int j = 0; j < black_count; ++j)
    {
      stand_progresses[PlayerTraits<WHITE>::index] +=
	stand_weight[Ptype_Table.getIndexMin(ptype) + j];
    }
    for (int j = 0; j < white_count; ++j)
    {
      stand_progresses[PlayerTraits<BLACK>::index] +=
	stand_weight[Ptype_Table.getIndexMin(ptype) + j];
    }
  }
}

inline
void osl::progress::experimental::TestProgress::updateMain(
  const NumEffectState &new_state,
  Move last_move)
{
  const Position kb = new_state.getKingPosition<BLACK>(), kw = new_state.getKingPosition<WHITE>();
  const BoardMask mb = new_state.changedEffects(BLACK), mw = new_state.changedEffects(WHITE);
  const bool king_move = last_move.ptype() == KING;
  if ((king_move && new_state.getTurn() == BLACK) || mb.anyInRange(Board_Mask_Table5x3_Center.mask(kw)) || mw.anyInRange(Board_Mask_Table5x3_Center.mask(kw)))
  {
    progressOne<WHITE>(new_state,
		       progresses[PlayerTraits<WHITE>::index],
		       defenses[PlayerTraits<BLACK>::index]);
  }
  if ((king_move && new_state.getTurn() == WHITE) || mw.anyInRange(Board_Mask_Table5x3_Center.mask(kb)) || mb.anyInRange(Board_Mask_Table5x3_Center.mask(kb)))
  {
    progressOne<BLACK>(new_state,
		       progresses[PlayerTraits<BLACK>::index],
		       defenses[PlayerTraits<WHITE>::index]);
  }

  const Ptype captured = last_move.capturePtype();

  if (last_move.isDrop())
  {
    const int count =
      new_state.countPiecesOnStand(last_move.player(), last_move.ptype()) + 1;
    const int value =
      stand_weight[Ptype_Table.getIndexMin(last_move.ptype()) + count - 1];
    stand_progresses[alt(last_move.player())] -= value;
  }
  else if (captured != PTYPE_EMPTY)
  {
    Ptype ptype = unpromote(captured);
    const int count = new_state.countPiecesOnStand(last_move.player(), ptype);
    const int value =
      stand_weight[(Ptype_Table.getIndexMin(ptype) + count - 1)];
    stand_progresses[alt(last_move.player())] += value;
  }
}

void osl::progress::experimental::TestProgress::update(
  const NumEffectState &new_state,
  Move last_move)
{
  if (last_move.isPass())
    return;
  const Position kb = new_state.getKingPosition<BLACK>(), kw = new_state.getKingPosition<WHITE>();
  const BoardMask mb = new_state.changedEffects(BLACK), mw = new_state.changedEffects(WHITE);
  const bool king_move = last_move.ptype() == KING;
  const Ptype captured = last_move.capturePtype();

  if ((king_move && new_state.getTurn() == BLACK) ||
      mb.anyInRange(Board_Mask_Table5x5.mask(kw)) ||
      mw.anyInRange(Board_Mask_Table5x5.mask(kw)))
  {
    updateAttack5x5PiecesAndState<WHITE>(new_state);
    attack5x5_progresses[PlayerTraits<WHITE>::index] =
      attack5x5Value<WHITE>(new_state);
  }
  else if (new_state.getTurn() == WHITE &&
	   (last_move.isDrop() || captured != PTYPE_EMPTY))
  {
    attack5x5_progresses[PlayerTraits<WHITE>::index] =
      attack5x5Value<WHITE>(new_state);
  }
  if ((king_move && new_state.getTurn() == WHITE) ||
      mw.anyInRange(Board_Mask_Table5x5.mask(kb)) ||
      mb.anyInRange(Board_Mask_Table5x5.mask(kb)))
  {
    updateAttack5x5PiecesAndState<BLACK>(new_state);
    attack5x5_progresses[PlayerTraits<BLACK>::index] =
      attack5x5Value<BLACK>(new_state);
  }
  else if (new_state.getTurn() == BLACK &&
	   (last_move.isDrop() || captured != PTYPE_EMPTY))
  {
    attack5x5_progresses[PlayerTraits<BLACK>::index] =
      attack5x5Value<BLACK>(new_state);
  }
  updateMain(new_state, last_move);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
