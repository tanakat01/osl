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
  read_count += setUpOne<RookPawnOpening>(is);
  read_count += setUpOne<AllGoldOpening>(is);
  read_count += setUpOne<PtypeXOpening>(is);
  read_count += setUpOne<PtypeYOpening>(is);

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
  read_count += setUpOne<RookPawnEnding>(is);
  read_count += setUpOne<AllGoldEnding>(is);
  read_count += setUpOne<PtypeXEnding>(is);
  read_count += setUpOne<PtypeYEnding>(is);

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
  pin_mask[playerToIndex(WHITE)] =
    osl::effect_util::Pin::make(state, WHITE);
  pin_mask[playerToIndex(BLACK)] =
    osl::effect_util::Pin::make(state, BLACK);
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
  
  recalculated_opening_value =
    NoPawnOnStandOpening::eval(state, black_pawn_count) +
    GoldRetreatOpening::eval(state) + SilverRetreatOpening::eval(state) +
    knight_advance[0] + AllMajorOpening::eval(black_major_count) +
    kingx_blocked_opening[0] + kingx_blocked_opening[1] + 
    RookPawnOpening::eval(state) +
    PinOpening::eval(state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]) +
    AllGoldOpening::eval(black_gold_count);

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
  recalculated_progress_value +=
    NoPawnOnStandEnding::eval(state, black_pawn_count) +
    GoldRetreatEnding::eval(state) + SilverRetreatEnding::eval(state) +
    knight_advance[1] + AllMajorEnding::eval(black_major_count) +
    kingx_blocked_ending[0] + kingx_blocked_ending[1] + 
    RookPawnEnding::eval(state) +
    AllGoldEnding::eval(black_gold_count);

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

  pawn_empty_opening = pawn_empty_ending = 0;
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
  progress.update(new_state, last_move);

  const Position kb = new_state.getKingPosition<BLACK>(), kw = new_state.getKingPosition<WHITE>();
  if ((last_move.ptype() == KING && new_state.getTurn() == BLACK)
      || ! Board_Table.getShortOffsetNotKnight(Offset32(kw, last_move.to())).zero()
      || (! last_move.isDrop() && ! Board_Table.getShortOffsetNotKnight(Offset32(kw, last_move.from())).zero()))
    pin_mask[playerToIndex(WHITE)] =
      osl::effect_util::Pin::make(new_state, WHITE);
  if ((last_move.ptype() == KING && new_state.getTurn() == WHITE)
      || ! Board_Table.getShortOffsetNotKnight(Offset32(kb, last_move.to())).zero()
      || (! last_move.isDrop() && ! Board_Table.getShortOffsetNotKnight(Offset32(kb, last_move.from())).zero()))
    pin_mask[playerToIndex(BLACK)] =
      osl::effect_util::Pin::make(new_state, BLACK);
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

  if (new_state.shortEffectChanged<KNIGHT>()) {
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
    AllGoldOpening::eval(black_gold_count);
  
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
    AllGoldEnding::eval(black_gold_count);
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
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
