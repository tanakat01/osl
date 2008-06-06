#include "osl/eval/experimental/testEval.h"
#include "osl/oslConfig.h"

#include <fstream>

bool osl::eval::experimental::TestEval::initialized_flag = false;
osl::eval::experimental::Weights
osl::eval::experimental::TestEval::piece_pair_weights;

bool osl::eval::experimental::TestEval::setUp(const char *filename)
{
  if (initialized_flag)
    return true;

  std::ifstream is(filename);
  Weights weights(PTYPE_SIZE);
  for (int i = 0; i < PTYPE_SIZE; ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  PieceEval::setUp(weights);

  weights.resetDimension(PieceStand::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  PieceStand::setUp(weights);

  weights.resetDimension(PTYPE_SIZE);
  for (int i = 0; i < PTYPE_SIZE; ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  Pin::setUp(weights);

  weights.resetDimension(RookMobility::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  RookMobility::setUp(weights);

  weights.resetDimension(BishopMobility::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  BishopMobility::setUp(weights);

  weights.resetDimension(LanceMobility::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  LanceMobility::setUp(weights);

  weights.resetDimension(KingPieceRelative::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
  }
  KingPieceRelative::setUp(weights);

  PiecePair::init();
  piece_pair_weights.resetDimension(PiecePair::DIM);
  for (size_t i = 0; i < piece_pair_weights.dimension(); ++i)
  {
    int val;
    is >> val;
    piece_pair_weights.setValue(i, val);
  }
  PiecePair::sanitize(piece_pair_weights);
  PiecePair::compile(piece_pair_weights);

  initialized_flag = true;
  return initialized_flag;
}

bool osl::eval::experimental::TestEval::setUp()
{
  std::string filename = OslConfig::home();
  filename += "/data/test-eval.txt";
  return setUp(filename.c_str());  
}

osl::eval::experimental::
TestEval::TestEval(const NumEffectState &state)
  : progress(state)
{
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(state, BLACK);
  eval_value = piece.eval(state);
  eval_value += stand.eval(state);
  recalculated_value = pin.eval(state, pin_mask[playerToIndex(BLACK)],
				pin_mask[playerToIndex(WHITE)]);
  recalculated_value += rook_mobility.eval(state);
  recalculated_value += bishop_mobility.eval(state);
  recalculated_value += lance_mobility.eval(state);
  king_table_value = king_table.eval(state);
  piece_pair_value = piece_pair.eval(state, piece_pair_weights);
}

int osl::eval::experimental::
TestEval::expect(const NumEffectState &state, Move move) const
{
  if (move.isPass())
    return value();
  int value = piece.evalWithUpdate(state, move, eval_value);
  value = stand.evalWithUpdate(state, move, value);
  value += pin.eval(state, pin_mask[playerToIndex(BLACK)],
		    pin_mask[playerToIndex(WHITE)]);
  value += rook_mobility.eval(state);
  value += bishop_mobility.eval(state);
  value += lance_mobility.eval(state);
  value += king_table.evalWithUpdate(state, move, king_table_value);
  value += piece_pair.evalWithUpdateCompiled(state, move, piece_pair_value);

  return roundUp(value);
}

void osl::eval::experimental::
TestEval::update(const NumEffectState &new_state, Move last_move)
{
  if (last_move.isPass())
    return;
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(new_state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(new_state, BLACK);
  eval_value = piece.evalWithUpdate(new_state, last_move, eval_value);
  eval_value = stand.evalWithUpdate(new_state, last_move, eval_value);
  recalculated_value = pin.eval(new_state, pin_mask[playerToIndex(BLACK)],
				pin_mask[playerToIndex(WHITE)]);
  recalculated_value += rook_mobility.eval(new_state);
  recalculated_value += bishop_mobility.eval(new_state);
  recalculated_value += lance_mobility.eval(new_state);
  king_table_value = king_table.evalWithUpdate(new_state,
					       last_move, king_table_value);
  piece_pair_value = piece_pair.evalWithUpdateCompiled(new_state,
						       last_move,
						       piece_pair_value);
}
