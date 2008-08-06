#include "osl/eval/experimental/testEval.h"
#include "osl/eval/experimental/majorPiece.h"
#include "osl/eval/experimental/minorPiece.h"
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

  weights.resetDimension(RookMobilityOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  RookMobilityOpening::setUp(weights);

  weights.resetDimension(BishopMobilityOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  BishopMobilityOpening::setUp(weights);

  weights.resetDimension(LanceMobilityOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  LanceMobilityOpening::setUp(weights);

  weights.resetDimension(King25EffectBoth::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King25EffectBoth::setUp(weights);

  weights.resetDimension(King25EffectY::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King25EffectY::setUp(weights);

  weights.resetDimension(PieceStandOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  PieceStandOpening::setUp(weights);

  weights.resetDimension(KingPieceRelativeOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  KingPieceRelativeOpening::setUp(weights);

  weights.resetDimension(King25EmptyPositionNoEffectOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King25EmptyPositionNoEffectOpening::setUp(weights);

  weights.resetDimension(PawnDropOpening::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  PawnDropOpening::setUp(weights);


  weights.resetDimension(PieceStandEnding::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  PieceStandEnding::setUp(weights);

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

  weights.resetDimension(King8EffectEmptyPositionEnding::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King8EffectEmptyPositionEnding::setUp(weights);

  weights.resetDimension(King8EffectDefensePositionEnding::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King8EffectDefensePositionEnding::setUp(weights);

  weights.resetDimension(King25EmptyPositionNoEffectEnding::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  King25EmptyPositionNoEffectEnding::setUp(weights);

  weights.resetDimension(PawnDropEnding::DIM);
  for (size_t i = 0; i < weights.dimension(); ++i)
  {
    int val;
    is >> val;
    weights.setValue(i, val);
    ++read_count;
  }
  PawnDropEnding::setUp(weights);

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
  return 0;
  //return (progress.progress16bonus(osl::WHITE).value() * 2 - defense.progress16(osl::WHITE).value() - progress.progress16bonus(osl::BLACK).value() * 2 + defense.progress16(osl::BLACK).value()) / 2;
}

osl::eval::experimental::
TestEval::TestEval(const NumEffectState &state)
  : progress(state)
{
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(state, BLACK);
  progress_independent_value = piece.eval(state);
  piece_stand_opening_value = PieceStandOpening::eval(state);
  piece_stand_ending_value = PieceStandEnding::eval(state);
  piece_pair_value = piece_pair.eval(state, piece_pair_weights);

  recalculated_value = RookMobilityOpening::eval(state);
  recalculated_value += BishopMobilityOpening::eval(state);
  recalculated_value += LanceMobilityOpening::eval(state);

  int black_attack_effect, black_attack_piece,
    white_attack_effect, white_attack_piece;
  int black_defense_effect, black_defense_piece,
    white_defense_effect, white_defense_piece;
  King25EffectBoth::countEffectAndPiecesBoth(state,
					     osl::BLACK,
					     black_attack_effect, black_attack_piece,
					     white_defense_effect, white_defense_piece);
  King25EffectBoth::countEffectAndPiecesBoth(state, osl::WHITE,
					     white_attack_effect, white_attack_piece,
					     black_defense_effect, black_defense_piece);
  recalculated_progress_value =
    King25EffectBoth::eval(state,
			   black_attack_effect,
			   black_attack_piece,
			   white_attack_effect, white_attack_piece,
			   black_defense_effect, black_defense_piece,
			   white_defense_effect, white_defense_piece);
  recalculated_progress_value +=
    King25EffectY::eval(state,
			black_attack_effect,
			black_attack_piece,
			white_attack_effect, white_attack_piece,
			black_defense_effect, black_defense_piece,
			white_defense_effect, white_defense_piece);
  recalculated_progress_value += pin.eval(state, pin_mask[playerToIndex(BLACK)],
					  pin_mask[playerToIndex(WHITE)]);
  recalculated_progress_value += king8_empty.eval(state);
  recalculated_progress_value += king8_defense.eval(state);

  king25_empty_opening_value = King25EmptyPositionNoEffectOpening::eval(state);
  king25_empty_ending_value = King25EmptyPositionNoEffectEnding::eval(state);

  king_table_opening_value = king_opening_table.eval(state);
  king_table_ending_value = king_ending_table.eval(state);

  pawn_opening = PawnDropOpening::eval(state);
  pawn_ending = PawnDropEnding::eval(state);
}

int osl::eval::experimental::
TestEval::expect(const NumEffectState &state, Move move) const
{
  if (move.isPass())
    return value();
  int value = piece.evalWithUpdate(state, move, progress_independent_value);

  return roundUp((value + recalculated_value + 
		  + piece_pair_value) * 16 +
		 (king_table_opening_value + piece_stand_opening_value +
		  pawn_opening) *
		 (16 - progress.progress16().value()) +
		 (king_table_ending_value + recalculated_progress_value +
		  piece_stand_ending_value + pawn_ending) *
		 progress.progress16().value());
}

void osl::eval::experimental::
TestEval::update(const NumEffectState &new_state, Move last_move)
{
  if (last_move.isPass())
    return;
  progress.update(new_state, last_move);
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(new_state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(new_state, BLACK);
  progress_independent_value =
    piece.evalWithUpdate(new_state, last_move, progress_independent_value);
  piece_stand_opening_value =
    PieceStandOpening::evalWithUpdate(new_state, last_move,
				      piece_stand_opening_value);
  piece_stand_ending_value =
    PieceStandEnding::evalWithUpdate(new_state, last_move,
				     piece_stand_ending_value);
  recalculated_value = RookMobilityOpening::eval(new_state);
  recalculated_value += BishopMobilityOpening::eval(new_state);
  recalculated_value += LanceMobilityOpening::eval(new_state);

  int black_attack_effect, black_attack_piece,
    white_attack_effect, white_attack_piece;
  int black_defense_effect, black_defense_piece,
    white_defense_effect, white_defense_piece;
  King25EffectBoth::countEffectAndPiecesBoth(
    new_state,
    osl::BLACK,
    black_attack_effect, black_attack_piece,
    white_defense_effect, white_defense_piece);
  King25EffectBoth::countEffectAndPiecesBoth(
    new_state, osl::WHITE,
    white_attack_effect, white_attack_piece,
    black_defense_effect, black_defense_piece);
  recalculated_progress_value =
    King25EffectBoth::eval(new_state,
			   black_attack_effect,
			   black_attack_piece,
			   white_attack_effect, white_attack_piece,
			   black_defense_effect, black_defense_piece,
			   white_defense_effect, white_defense_piece);
  recalculated_progress_value +=
    King25EffectY::eval(new_state,
			black_attack_effect,
			black_attack_piece,
			white_attack_effect, white_attack_piece,
			black_defense_effect, black_defense_piece,
			white_defense_effect, white_defense_piece);
  recalculated_progress_value += pin.eval(new_state,
					  pin_mask[playerToIndex(BLACK)],
					  pin_mask[playerToIndex(WHITE)]);
  recalculated_progress_value += king8_empty.eval(new_state);
  recalculated_progress_value += king8_defense.eval(new_state);
  king25_empty_opening_value = King25EmptyPositionNoEffectOpening::eval(new_state);
  king25_empty_ending_value = King25EmptyPositionNoEffectEnding::eval(new_state);
  king_table_opening_value =
    king_opening_table.evalWithUpdate(new_state,
				      last_move, king_table_opening_value);
  king_table_ending_value =
    king_ending_table.evalWithUpdate(new_state,
				      last_move, king_table_ending_value);
  piece_pair_value = piece_pair.evalWithUpdateCompiled(new_state,
						       last_move,
						       piece_pair_value);
  pawn_opening = PawnDropOpening::evalWithUpdate(new_state,
						 last_move,
						 pawn_opening);
  pawn_ending = PawnDropEnding::evalWithUpdate(new_state,
					       last_move,
					       pawn_ending);
}
