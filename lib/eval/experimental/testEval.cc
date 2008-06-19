#include "osl/eval/experimental/testEval.h"
#include "osl/oslConfig.h"

#include <fstream>

bool osl::eval::experimental::TestEval::initialized_flag = false;
osl::eval::experimental::Weights
osl::eval::experimental::TestEval::piece_pair_weights;
int osl::eval::experimental::TestEval::progress_weight;

bool osl::eval::experimental::TestEval::setUp(const char *filename)
{
  if (initialized_flag)
    return true;

  std::ifstream is(filename);
  Weights weights(PTYPE_SIZE);
  int read_count = 0;
  for (int i = 0; i < PTYPE_SIZE; ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  PieceEval::setUp(weights);

  weights.resetDimension(PieceStand::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  PieceStand::setUp(weights);

  PiecePair::init();
  piece_pair_weights.resetDimension(PiecePair::DIM);
  for (size_t i = 0; i < piece_pair_weights.dimension(); ++i)
  {
    int val;
    is >> val;
    piece_pair_weights.setValue(i, val);
    ++read_count;
  }
  PiecePair::sanitize(piece_pair_weights);
  PiecePair::compile(piece_pair_weights);

  weights.resetDimension(RookMobility::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  RookMobility::setUp(weights);

  weights.resetDimension(BishopMobility::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  BishopMobility::setUp(weights);

  weights.resetDimension(LanceMobility::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  LanceMobility::setUp(weights);

  weights.resetDimension(King25EffectBoth::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King25EffectBoth::setUp(weights);

  weights.resetDimension(KingPieceRelativeOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  KingPieceRelativeOpening::setUp(weights);

  {
    int val;
    is >> val;
    progress_weight = val;
    ++read_count;
  }

  weights.resetDimension(KingPieceRelativeEnding::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  KingPieceRelativeEnding::setUp(weights);

  weights.resetDimension(Pin::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  Pin::setUp(weights);

  weights.resetDimension(King8EffectEmptyPosition::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King8EffectEmptyPosition::setUp(weights);

  weights.resetDimension(King8EffectDefensePosition::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King8EffectDefensePosition::setUp(weights);

  initialized_flag = is;
  if (!initialized_flag)
  {
    std::cerr << "Failed to load TestEval data " << read_count << std::endl;
  }
  return initialized_flag;
}

bool osl::eval::experimental::TestEval::setUp()
{
  std::string filename = OslConfig::home();
  filename += "/data/test-eval.txt";
  return setUp(filename.c_str());  
}

int osl::eval::experimental::
TestEval::progressBonus() const
{
  return (progress.progress16bonus(osl::WHITE).value() * 2 - defense.progress16(osl::WHITE).value() - progress.progress16bonus(osl::BLACK).value() * 2 + defense.progress16(osl::BLACK).value()) / 2;
}

osl::eval::experimental::
TestEval::TestEval(const NumEffectState &state)
  : progress(state), defense(state)
{
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(state, BLACK);
  progress_independent_value = piece.eval(state);
  progress_independent_value += stand.eval(state);
  piece_pair_value = piece_pair.eval(state, piece_pair_weights);

  recalculated_value = rook_mobility.eval(state);
  recalculated_value += bishop_mobility.eval(state);
  recalculated_value += lance_mobility.eval(state);

  recalculated_progress_value = progressBonus();
  recalculated_progress_value += King25EffectBoth::eval(state);
  recalculated_progress_value += pin.eval(state, pin_mask[playerToIndex(BLACK)],
					 pin_mask[playerToIndex(WHITE)]);
  recalculated_progress_value += king8_empty.eval(state);
  recalculated_progress_value += king8_defense.eval(state);

  king_table_opening_value = king_opening_table.eval(state);
  king_table_ending_value = king_ending_table.eval(state);
}

int osl::eval::experimental::
TestEval::expect(const NumEffectState &state, Move move) const
{
  if (move.isPass())
    return value();
  int value = piece.evalWithUpdate(state, move, progress_independent_value);

  return roundUp((value + recalculated_value + 
		  + piece_pair_value) * 16 +
		 king_table_opening_value * (16 - progress.progress16().value()) +
		 (king_table_ending_value + recalculated_progress_value) *
		 progress.progress16().value());
}

void osl::eval::experimental::
TestEval::update(const NumEffectState &new_state, Move last_move)
{
  if (last_move.isPass())
    return;
  progress.update(new_state, last_move);
  defense.update(new_state, last_move);
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(new_state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(new_state, BLACK);
  progress_independent_value =
    piece.evalWithUpdate(new_state, last_move, progress_independent_value);
  progress_independent_value =
    stand.evalWithUpdate(new_state, last_move, progress_independent_value);
  recalculated_value = rook_mobility.eval(new_state);
  recalculated_value += bishop_mobility.eval(new_state);
  recalculated_value += lance_mobility.eval(new_state);

  recalculated_progress_value = progressBonus();
  recalculated_progress_value += King25EffectBoth::eval(new_state);
  recalculated_progress_value += pin.eval(new_state,
					  pin_mask[playerToIndex(BLACK)],
					  pin_mask[playerToIndex(WHITE)]);
  recalculated_progress_value += king8_empty.eval(new_state);
  recalculated_progress_value += king8_defense.eval(new_state);
  king_table_opening_value =
    king_opening_table.evalWithUpdate(new_state,
				      last_move, king_table_opening_value);
  king_table_ending_value =
    king_ending_table.evalWithUpdate(new_state,
				      last_move, king_table_ending_value);
  piece_pair_value = piece_pair.evalWithUpdateCompiled(new_state,
						       last_move,
						       piece_pair_value);
}
