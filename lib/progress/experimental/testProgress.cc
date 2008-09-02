#include "osl/progress/experimental/testProgress.h"
#include "osl/eval/experimental/weights.h"
#include "osl/pieceStand.h"
#include "osl/oslConfig.h"
#include <iostream>
#include <fstream>

osl::misc::CArray<int, 5>
osl::progress::experimental::TestProgress::effect_weight;
osl::misc::CArray<int, osl::Piece::SIZE>
osl::progress::experimental::TestProgress::stand_weight;
int osl::progress::experimental::TestProgress::max_progress;
bool osl::progress::experimental::TestProgress::initialized_flag;

bool osl::progress::experimental::TestProgress::setUp(const char *filename)
{
  if (initialized_flag)
    return true;

  std::ifstream is(filename);
  int read_count = 0;

  osl::eval::experimental::Weights weights(5);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    effect_weight[i] = val;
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

  {
    int val;
    is >> val;
    max_progress = val;
    ++read_count;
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
int osl::progress::experimental::TestProgress::progressOne(
  const NumEffectState &state)
{
  const Position king = state.getKingPosition<P>();
  const Position center = Centering5x3::adjustCenter(king);
  const int min_x = center.x() - 2;
  const int min_y = center.y() - 1;

  int result = 0;
  for (int dx=0; dx<5; ++dx)
  {
    for (int dy=0; dy<3; ++dy)
    {
      const Position target(min_x+dx,min_y+dy);
      result +=
	state.countEffect(PlayerTraits<P>::opponent, target) *
	effect_weight[std::abs(target.x() - king.x())];
    }
  }
  return result;
}

osl::progress::experimental::TestProgress::TestProgress(
  const NumEffectState &state)
{
  progresses[PlayerTraits<BLACK>::index] = progressOne<BLACK>(state);
  progresses[PlayerTraits<WHITE>::index] = progressOne<WHITE>(state);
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

void osl::progress::experimental::TestProgress::update(
  const NumEffectState &new_state,
  Move last_move)
{
  progresses[PlayerTraits<BLACK>::index] = progressOne<BLACK>(new_state);
  progresses[PlayerTraits<WHITE>::index] = progressOne<WHITE>(new_state);

  Ptype captured = last_move.capturePtype();
  if (last_move.isDrop())
  {
    const int count =
      new_state.countPiecesOnStand(last_move.player(), last_move.ptype()) + 1;
    const int value =
      stand_weight[Ptype_Table.getIndexMin(last_move.ptype()) + count - 1];
    stand_progresses[playerToIndex(alt(last_move.player()))] -= value;
  }
  else if (captured != PTYPE_EMPTY)
  {
    Ptype ptype = unpromote(captured);
    const int count = new_state.countPiecesOnStand(last_move.player(), ptype);
    const int value =
      stand_weight[(Ptype_Table.getIndexMin(ptype) + count - 1)];
    stand_progresses[playerToIndex(alt(last_move.player()))] += value;
  }
}
