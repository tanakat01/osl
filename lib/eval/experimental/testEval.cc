#include "osl/eval/experimental/testEval.h"
#include "osl/eval/experimental/piecePair.h"
#include "osl/eval/experimental/kingTable.h"
#include "osl/eval/experimental/majorPiece.h"
#include "osl/eval/experimental/minorPiece.h"
#include "osl/eval/experimental/mobility.h"
#include "osl/eval/experimental/pieceStand.h"
#include "osl/eval/experimental/pin.h"
#include "osl/eval/experimental/king8.h"
#include "osl/effect_util/pin.h"
#include "osl/oslConfig.h"
#include "osl/pieceStand.h"

#include <fstream>

bool osl::eval::experimental::TestEval::initialized_flag = false;
osl::eval::experimental::Weights
osl::eval::experimental::TestEval::piece_pair_weights;
int osl::eval::experimental::TestEval::progress_weight;

namespace
{
  template <class Eval>
  static int setUpOne(std::istream &is)
  {
    int read_count = 0;
    osl::eval::experimental::Weights weights(Eval::DIM);
    for (size_t i = 0; i < weights.dimension(); ++i)
    {
      int val;
      is >> val;
      weights.setValue(i, val);
      ++read_count;
    }
    Eval::setUp(weights);
    return read_count;
  }
}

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

  read_count += setUpOne<RookMobilityOpening>(is);
  read_count += setUpOne<BishopMobilityOpening>(is);
  read_count += setUpOne<LanceMobilityOpening>(is);
  read_count += setUpOne<King25EffectBoth>(is);
  read_count += setUpOne<King25EffectY>(is);
  read_count += setUpOne<PieceStandOpening>(is);
  read_count += setUpOne<KingPieceRelativeOpening>(is);
  read_count += setUpOne<PinOpening>(is);
  read_count += setUpOne<King8EffectEmptyPositionOpening>(is);
  read_count += setUpOne<King8EffectDefensePositionOpening>(is);
  read_count += setUpOne<King25EmptyPositionNoEffectOpening>(is);
  read_count += setUpOne<PawnDropOpening>(is);
  read_count += setUpOne<NoPawnOnStandOpening>(is);
  read_count += setUpOne<GoldRetreatOpening>(is);
  read_count += setUpOne<SilverRetreatOpening>(is);
  read_count += setUpOne<KnightAdvanceOpening>(is);
  read_count += setUpOne<AllMajorOpening>(is);
  read_count += setUpOne<KingXBlockedOpening>(is);
  read_count += setUpOne<KingXBlockedYOpening>(is);
  read_count += setUpOne<RookPawnOpening>(is);
  read_count += setUpOne<AllGoldOpening>(is);
  read_count += setUpOne<PtypeXOpening>(is);
  read_count += setUpOne<PtypeYOpening>(is);
  read_count += setUpOne<AnagumaEmptyOpening>(is);
  read_count += setUpOne<NonPawnPieceStandOpening>(is);

  read_count += setUpOne<PieceStandEnding>(is);
  read_count += setUpOne<KingPieceRelativeEnding>(is);
  read_count += setUpOne<PinEnding>(is);
  read_count += setUpOne<King8EffectEmptyPositionEnding>(is);
  read_count += setUpOne<King8EffectDefensePositionEnding>(is);
  read_count += setUpOne<King25EmptyPositionNoEffectEnding>(is);
  read_count += setUpOne<PawnDropEnding>(is);
  read_count += setUpOne<NoPawnOnStandEnding>(is);
  read_count += setUpOne<GoldRetreatEnding>(is);
  read_count += setUpOne<SilverRetreatEnding>(is);
  read_count += setUpOne<KnightAdvanceEnding>(is);
  read_count += setUpOne<AllMajorEnding>(is);
  read_count += setUpOne<KingXBlockedEnding>(is);
  read_count += setUpOne<KingXBlockedYEnding>(is);
  read_count += setUpOne<RookPawnEnding>(is);
  read_count += setUpOne<AllGoldEnding>(is);
  read_count += setUpOne<PtypeXEnding>(is);
  read_count += setUpOne<PtypeYEnding>(is);
  read_count += setUpOne<AnagumaEmptyEnding>(is);
  read_count += setUpOne<NonPawnPieceStandEnding>(is);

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
  black_pawn_count = 0;
  for (int i = PtypeTraits<PAWN>::indexMin;
       i < PtypeTraits<PAWN>::indexLimit; ++i) {
    if (state.getPieceOf(i).owner() == BLACK)
      ++black_pawn_count;
  }
  black_major_count = 0;
  black_gold_count = 0;
  for (int i = PtypeTraits<ROOK>::indexMin;
       i < PtypeTraits<ROOK>::indexLimit; ++i)
  {
    if (state.getPieceOf(i).owner() == BLACK)
      ++black_major_count;
  }
  for (int i = PtypeTraits<BISHOP>::indexMin;
       i < PtypeTraits<BISHOP>::indexLimit; ++i)
  {
    if (state.getPieceOf(i).owner() == BLACK)
      ++black_major_count;
  }
  for (int i = PtypeTraits<GOLD>::indexMin;
       i < PtypeTraits<GOLD>::indexLimit; ++i)
  {
    if (state.getPieceOf(i).owner() == BLACK)
      ++black_gold_count;
  }
  non_pawn_stand_count.fill(0);
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    if (ptype == PAWN)
      continue;
    non_pawn_stand_count[PlayerTraits<BLACK>::index] +=
      state.countPiecesOnStand(osl::BLACK, ptype);
    non_pawn_stand_count[PlayerTraits<WHITE>::index] += 
      state.countPiecesOnStand(osl::WHITE, ptype);
  }
  pin_mask[playerToIndex(WHITE)] = state.pin(WHITE);
  pin_mask[playerToIndex(BLACK)] = state.pin(BLACK);
  progress_independent_value = PieceEval::eval(state);
  piece_stand_opening_value = PieceStandOpening::eval(state);
  piece_stand_ending_value = PieceStandEnding::eval(state);
  piece_pair_value = PiecePair::eval(state, piece_pair_weights);
  rook_mobility = RookMobilityOpening::eval(state);
  bishop_mobility = BishopMobilityOpening::eval(state);
  lance_mobility = LanceMobilityOpening::eval(state);
  recalculated_value = rook_mobility + bishop_mobility + lance_mobility;

  knight_advance[0] = KnightAdvanceOpening::eval(state);
  knight_advance[1] = KnightAdvanceEnding::eval(state);
  kingx_blocked_opening = KingXBlockedOpening::eval(state);
  {
    CArray<int, 2> tmp = KingXBlockedYOpening::eval(state);
    kingx_blocked_opening[0] += tmp[0];
    kingx_blocked_opening[1] += tmp[1];
  }
  
  recalculated_opening_value =
    NoPawnOnStandOpening::eval(state, black_pawn_count) +
    GoldRetreatOpening::eval(state) + SilverRetreatOpening::eval(state) +
    knight_advance[0] + AllMajorOpening::eval(black_major_count) +
    kingx_blocked_opening[0] + kingx_blocked_opening[1] + 
    RookPawnOpening::eval(state) +
    PinOpening::eval(state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]) +
    AllGoldOpening::eval(black_gold_count) + AnagumaEmptyOpening::eval(state) +
    NonPawnPieceStandOpening::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);

  king8_empty_opening   = King8EffectEmptyPositionOpening::eval(state);
  king8_defense_opening = King8EffectDefensePositionOpening::eval(state);

  King25EffectBoth::countEffectAndPiecesBoth<BLACK>(state,
					     black_attack_effect, black_attack_piece,
					     white_defense_effect, white_defense_piece);
  King25EffectBoth::countEffectAndPiecesBoth<WHITE>(state, 
					     white_attack_effect, white_attack_piece,
					     black_defense_effect, black_defense_piece);
  recalculated_value +=
    King25EffectBoth::eval(state,
			   black_attack_effect,
			   black_attack_piece,
			   white_attack_effect, white_attack_piece,
			   black_defense_effect, black_defense_piece,
			   white_defense_effect, white_defense_piece);
  recalculated_value +=
    King25EffectY::eval(state,
			black_attack_effect,
			black_attack_piece,
			white_attack_effect, white_attack_piece,
			black_defense_effect, black_defense_piece,
			white_defense_effect, white_defense_piece);
  recalculated_progress_value =
    PinEnding::eval(state,
		    pin_mask[playerToIndex(BLACK)],
		    pin_mask[playerToIndex(WHITE)]);

  kingx_blocked_ending = KingXBlockedEnding::eval(state);
  {
    CArray<int, 2> tmp = KingXBlockedYEnding::eval(state);
    kingx_blocked_ending[0] += tmp[0];
    kingx_blocked_ending[1] += tmp[1];
  }
  recalculated_progress_value +=
    NoPawnOnStandEnding::eval(state, black_pawn_count) +
    GoldRetreatEnding::eval(state) + SilverRetreatEnding::eval(state) +
    knight_advance[1] + AllMajorEnding::eval(black_major_count) +
    kingx_blocked_ending[0] + kingx_blocked_ending[1] + 
    RookPawnEnding::eval(state) +
    AllGoldEnding::eval(black_gold_count) + AnagumaEmptyEnding::eval(state) +
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);

  king8_empty_ending  = King8EffectEmptyPositionEnding::eval(state);
  king8_defense_ending= King8EffectDefensePositionEnding::eval(state);

  king25_empty_opening_value = King25EmptyPositionNoEffectOpening::eval(state);
  king25_empty_ending_value = King25EmptyPositionNoEffectEnding::eval(state);

  king_table_opening_value = KingPieceRelativeOpening::eval(state);
  king_table_ending_value = KingPieceRelativeEnding::eval(state);

  pawn_opening = PawnDropOpening::eval(state);
  pawn_ending = PawnDropEnding::eval(state);

  ptypex_opening = PtypeXOpening::eval(state);
  ptypex_ending = PtypeXEnding::eval(state);

  ptypey_opening = PtypeYOpening::eval(state);
  ptypey_ending = PtypeYEnding::eval(state);

  pawn_empty_opening = 0;
  pawn_empty_ending = 0;
  invalidateCache();
}

int osl::eval::experimental::
TestEval::expect(const NumEffectState &state, Move move) const
{
  if (move.isPass())
    return value();
  int value = PieceEval::evalWithUpdate(state, move, progress_independent_value);

#ifdef USE_TEST_PROGRESS
  return roundUp(value * TestProgress::maxProgress() +
		 openingValue() * (TestProgress::maxProgress() - progress.progress()) + 
		 endgameValue() * progress.progress());
#else
  return roundUp(value * 16 +
		 openingValue() * (16 - progress.progress16().value()) + 
		 endgameValue() * progress.progress16().value());
#endif
}

void
 osl::eval::experimental::
TestEval::update(const NumEffectState &new_state, Move last_move)
{
  if (last_move.isPass())
    return;
  Ptype captured = last_move.capturePtype();
  if (captured != PTYPE_EMPTY)
  {
    Ptype base = unpromote(captured);
    if (base == PAWN)
    {
      if (last_move.player() == BLACK)
	++black_pawn_count;
      else
	--black_pawn_count;
    }
    else
    {
      ++non_pawn_stand_count[playerToIndex(last_move.player())];
    }
    if (isMajorBasic(base))
    {
      if (last_move.player() == BLACK)
	++black_major_count;
      else
	--black_major_count;
    }
    if (base == GOLD)
    {
      if (last_move.player() == BLACK)
	++black_gold_count;
      else
	--black_gold_count;
    }
  }
  if (last_move.isDrop() && last_move.ptype() != PAWN)
  {
    --non_pawn_stand_count[playerToIndex(last_move.player())];
  }
  progress.update(new_state, last_move);

  const Position kb = new_state.getKingPosition<BLACK>(), kw = new_state.getKingPosition<WHITE>();
  pin_mask[playerToIndex(WHITE)] = new_state.pin(WHITE);
  pin_mask[playerToIndex(BLACK)] = new_state.pin(BLACK);
  progress_independent_value =
    PieceEval::evalWithUpdate(new_state, last_move, progress_independent_value);
  piece_stand_opening_value =
    PieceStandOpening::evalWithUpdate(new_state, last_move,
				      piece_stand_opening_value);
  piece_stand_ending_value =
    PieceStandEnding::evalWithUpdate(new_state, last_move,
				     piece_stand_ending_value);
  if (new_state.longEffectChanged<ROOK>())
    rook_mobility = RookMobilityOpening::eval(new_state);
  if (new_state.longEffectChanged<BISHOP>())
    bishop_mobility = BishopMobilityOpening::eval(new_state);
  if (new_state.longEffectChanged<LANCE>())
    lance_mobility = LanceMobilityOpening::eval(new_state);

  if (new_state.anyEffectChanged<KNIGHT>()) {
    knight_advance[0] = KnightAdvanceOpening::eval(new_state);
    knight_advance[1] = KnightAdvanceEnding::eval(new_state);
  }
  {
    std::pair<CArray<int,2>,CArray<int,2> > oe
      = KingXBlockedBoth::evalWithUpdate
      (new_state, last_move, kingx_blocked_opening, kingx_blocked_ending);
    kingx_blocked_opening = oe.first;
    kingx_blocked_ending  = oe.second;
  }
  const CArray<int,2> silver_retreat = SilverRetreatBoth::eval(new_state);
  const CArray<int,2> gold_retreat = GoldRetreatBoth::eval(new_state);
  
  recalculated_value = rook_mobility + bishop_mobility + lance_mobility;
  recalculated_opening_value =
    NoPawnOnStandOpening::eval(new_state, black_pawn_count) +
    gold_retreat[0] + silver_retreat[0] +
    knight_advance[0] + AllMajorOpening::eval(black_major_count) +
    kingx_blocked_opening[0] + kingx_blocked_opening[1] +
    RookPawnOpening::eval(new_state) +
    PinOpening::eval(new_state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]) +
    AllGoldOpening::eval(black_gold_count) + AnagumaEmptyOpening::eval(new_state) + NonPawnPieceStandOpening::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);
  
  {
    std::pair<CArray<int,2>,CArray<int,2> > oe
      = King8EffectEmptyPositionBoth::evalWithUpdate(new_state, last_move, king8_empty_opening, king8_empty_ending);
    king8_empty_opening = oe.first;
    king8_empty_ending = oe.second;
  }
  {
    std::pair<CArray<int,2>,CArray<int,2> > oe
      = King8EffectDefensePositionBoth::evalWithUpdate(new_state, last_move, king8_defense_opening, king8_defense_ending);
    king8_defense_opening = oe.first;
    king8_defense_ending = oe.second;
  }
  {
    const BoardMask mask = new_state.changedEffects();
    const bool update_black = mask.anyInRange(Board_Mask_Table5x5.mask(kw)); // black attack to white
    const bool update_white = mask.anyInRange(Board_Mask_Table5x5.mask(kb));
    if (update_black) 
      King25EffectBoth::countEffectAndPiecesBoth<BLACK>(
	new_state,
	black_attack_effect, black_attack_piece,
	white_defense_effect, white_defense_piece);
    if (update_white)
      King25EffectBoth::countEffectAndPiecesBoth<WHITE>(
	new_state, 
	white_attack_effect, white_attack_piece,
	black_defense_effect, black_defense_piece);
  }
  recalculated_value +=
    King25EffectBoth::eval(new_state,
			   black_attack_effect,
			   black_attack_piece,
			   white_attack_effect, white_attack_piece,
			   black_defense_effect, black_defense_piece,
			   white_defense_effect, white_defense_piece);
  recalculated_value +=
    King25EffectY::eval(new_state,
			black_attack_effect,
			black_attack_piece,
			white_attack_effect, white_attack_piece,
			black_defense_effect, black_defense_piece,
			white_defense_effect, white_defense_piece);
  recalculated_progress_value =
    PinEnding::eval(new_state,
		    pin_mask[playerToIndex(BLACK)],
		    pin_mask[playerToIndex(WHITE)]);
  recalculated_progress_value +=
    NoPawnOnStandEnding::eval(new_state, black_pawn_count) +
    gold_retreat[1] + silver_retreat[1] +
    knight_advance[1] + AllMajorEnding::eval(black_major_count) +
    kingx_blocked_ending[0] + kingx_blocked_ending[1] +
    RookPawnEnding::eval(new_state) +
    AllGoldEnding::eval(black_gold_count) + AnagumaEmptyEnding::eval(new_state) +
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);
  {
    // optimization memo: 
    // king25_empty_opening_value = King25EmptyPositionNoEffectOpening::eval(new_state);
    // king25_empty_ending_value = King25EmptyPositionNoEffectEnding::eval(new_state);
    std::pair<CArray<int,2>, CArray<int,2> > oe 
      = King25EmptyPositionNoEffect::evalWithUpdate(new_state, last_move,
						    King25EmptyPositionNoEffectOpening::weights(),
						    King25EmptyPositionNoEffectEnding::weights(),
						    king25_empty_opening_value,
						    king25_empty_ending_value);
    king25_empty_opening_value = oe.first;
    king25_empty_ending_value = oe.second;
  }
  {
    // optimization memo: 
    //  king_table_opening_value =
    //    king_opening_table.evalWithUpdate(new_state,
    //				      last_move, king_table_opening_value);
    //  king_table_ending_value =
    //    king_ending_table.evalWithUpdate(new_state,
    //				      last_move, king_table_ending_value);
    std::pair<int,int> oe = KingPieceRelative::evalWithUpdate
      (new_state, last_move,
       king_table_opening_value,
       KingPieceRelativeOpening::attack_table, KingPieceRelativeOpening::defense_table, 
       king_table_ending_value,
       KingPieceRelativeEnding::attack_table, KingPieceRelativeEnding::defense_table);
    king_table_opening_value = oe.first;
    king_table_ending_value = oe.second;
  }
  piece_pair_value = PiecePair::evalWithUpdateCompiled(new_state,
						       last_move,
						       piece_pair_value);
  pawn_opening = PawnDropOpening::evalWithUpdate(new_state,
						 last_move,
						 pawn_opening);
  pawn_ending = PawnDropEnding::evalWithUpdate(new_state,
					       last_move,
					       pawn_ending);

  ptypex_opening = PtypeXOpening::evalWithUpdate(new_state, last_move,
						 ptypex_opening);
  ptypex_ending = PtypeXEnding::evalWithUpdate(new_state, last_move,
					       ptypex_ending);

  ptypey_opening = PtypeYOpening::evalWithUpdate(new_state, last_move,
						 ptypey_opening);
  ptypey_ending = PtypeYEnding::evalWithUpdate(new_state, last_move,
					       ptypey_ending);
  invalidateCache();
}

osl::eval::experimental::TestEvalDebugInfo
osl::eval::experimental::TestEval::debugInfo(const NumEffectState &state)
{
  TestEvalDebugInfo debug_info;
  debug_info.values[TestEvalDebugInfo::EVAL] = value();
  debug_info.values[TestEvalDebugInfo::OPENING] = openingValue();
  debug_info.values[TestEvalDebugInfo::ENDGAME] = endgameValue();
  debug_info.values[TestEvalDebugInfo::PROGRESS_INDEPENDENT] = progressIndependentValue();
  debug_info.values[TestEvalDebugInfo::PROGRESS] = progress16().value();
  debug_info.values[TestEvalDebugInfo::PIECE] = progress_independent_value;
  debug_info.values[TestEvalDebugInfo::ROOK_MOBILITY] = 
    RookMobilityOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::BISHOP_MOBILITY] = 
    BishopMobilityOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::LANCE_MOBILITY] = 
    LanceMobilityOpening::eval(state);
  int black_attack_effect, black_attack_piece, black_defense_effect, black_defense_piece,
    white_attack_effect, white_attack_piece, white_defense_effect, white_defense_piece;
  King25EffectBoth::countEffectAndPiecesBoth<BLACK>(state,
						    black_attack_effect, black_attack_piece,
						    white_defense_effect, white_defense_piece);
  King25EffectBoth::countEffectAndPiecesBoth<WHITE>(state, 
						    white_attack_effect, white_attack_piece,
						    black_defense_effect, black_defense_piece);
  debug_info.values[TestEvalDebugInfo::KING25_EFFECT] =
    King25EffectBoth::eval(state,
			   black_attack_effect,
			   black_attack_piece,
			   white_attack_effect, white_attack_piece,
			   black_defense_effect, black_defense_piece,
			   white_defense_effect, white_defense_piece) +
    King25EffectY::eval(state,
			black_attack_effect,
			black_attack_piece,
			white_attack_effect, white_attack_piece,
			black_defense_effect, black_defense_piece,
			white_defense_effect, white_defense_piece);
  debug_info.values[TestEvalDebugInfo::PIECE_PAIR] = piece_pair_value;
  debug_info.values[TestEvalDebugInfo::KING_PIECE_OPENING] = king_table_opening_value;
  debug_info.values[TestEvalDebugInfo::KING_PIECE_ENDING] = king_table_ending_value;
  debug_info.values[TestEvalDebugInfo::PIECE_STAND_OPENING] = piece_stand_opening_value;
  debug_info.values[TestEvalDebugInfo::PIECE_STAND_ENDING] = piece_stand_ending_value;
  debug_info.values[TestEvalDebugInfo::KING25_EMPTY_OPENING] = king25_empty_opening_value[0] + king25_empty_opening_value[1];
  debug_info.values[TestEvalDebugInfo::KING25_EMPTY_ENDING] = king25_empty_ending_value[0] + king25_empty_ending_value[1];
  debug_info.values[TestEvalDebugInfo::PAWN_DROP_OPENING] = pawn_opening;
  debug_info.values[TestEvalDebugInfo::PAWN_DROP_ENDING] = pawn_ending;
  debug_info.values[TestEvalDebugInfo::PTYPE_X_OPENING] = ptypex_opening;
  debug_info.values[TestEvalDebugInfo::PTYPE_X_ENDING] = ptypex_ending;
  debug_info.values[TestEvalDebugInfo::PTYPE_Y_OPENING] = ptypey_opening;
  debug_info.values[TestEvalDebugInfo::PTYPE_Y_ENDING] = ptypey_ending;
  debug_info.values[TestEvalDebugInfo::KING8_EMPTY_OPENING] = king8_empty_opening[0] + king8_empty_opening[1];
  debug_info.values[TestEvalDebugInfo::KING8_EMPTY_ENDING] = king8_empty_ending[0] + king8_empty_ending[1];
  debug_info.values[TestEvalDebugInfo::KING8_DEFENSE_OPENING] = king8_defense_opening[0] + king8_defense_opening[1];
  debug_info.values[TestEvalDebugInfo::KING8_DEFENSE_ENDING] = king8_defense_ending[0] + king8_defense_ending[1];
  debug_info.values[TestEvalDebugInfo::NO_PAWN_OPENING] =
    NoPawnOnStandOpening::eval(state, black_pawn_count);
  debug_info.values[TestEvalDebugInfo::NO_PAWN_ENDING] =
    NoPawnOnStandEnding::eval(state, black_pawn_count);
  debug_info.values[TestEvalDebugInfo::GOLD_RETREAT_OPENING] =
    GoldRetreatOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::GOLD_RETREAT_ENDING] =
    GoldRetreatEnding::eval(state);
  debug_info.values[TestEvalDebugInfo::SILVER_RETREAT_OPENING] =
    SilverRetreatOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::SILVER_RETREAT_ENDING] =
    SilverRetreatEnding::eval(state);
  debug_info.values[TestEvalDebugInfo::KNIGHT_BLOCKED_OPENING] =
    knight_advance[0];
  debug_info.values[TestEvalDebugInfo::KNIGHT_BLOCKED_ENDING] =
    knight_advance[1];
  debug_info.values[TestEvalDebugInfo::KINGX_BLOCKED_OPENING] =
    kingx_blocked_opening[0] + kingx_blocked_opening[1];
  debug_info.values[TestEvalDebugInfo::KINGX_BLOCKED_ENDING] =
    kingx_blocked_ending[0] + kingx_blocked_ending[1];
  debug_info.values[TestEvalDebugInfo::ROOK_PAWN_OPENING] =
    RookPawnOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::ROOK_PAWN_ENDING] =
    RookPawnEnding::eval(state);
  debug_info.values[TestEvalDebugInfo::PIN_OPENING] =
    PinOpening::eval(state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]);
  debug_info.values[TestEvalDebugInfo::PIN_ENDING] =
    PinEnding::eval(state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]);
  debug_info.values[TestEvalDebugInfo::ALL_GOLD_OPENING] =
    AllGoldOpening::eval(black_gold_count);
  debug_info.values[TestEvalDebugInfo::ALL_GOLD_ENDING] =
    AllGoldEnding::eval(black_gold_count);
  debug_info.values[TestEvalDebugInfo::ANAGUMA_EMPTY_OPENING] =
    AnagumaEmptyOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::ANAGUMA_EMPTY_ENDING] =
    AnagumaEmptyEnding::eval(state);
  debug_info.values[TestEvalDebugInfo::STAND_EXCEPT_PAWN_OPENING] =
    NonPawnPieceStandOpening::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);
  debug_info.values[TestEvalDebugInfo::STAND_EXCEPT_PAWN_ENDING] =
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);
  return debug_info;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
