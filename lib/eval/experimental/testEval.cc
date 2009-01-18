#include "osl/eval/experimental/testEval.h"
#include "osl/eval/experimental/piecePair.h"
#include "osl/eval/experimental/kingTable.h"
#include "osl/eval/experimental/majorPiece.h"
#include "osl/eval/experimental/minorPiece.h"
#include "osl/eval/experimental/mobility.h"
#include "osl/eval/experimental/pieceStand.h"
#include "osl/eval/experimental/pin.h"
#include "osl/eval/experimental/king8.h"
#include "osl/eval/experimental/progress.h"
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

  read_count += setUpOne<King25EffectAttack>(is);
  read_count += setUpOne<King25EffectYAttack>(is);
  read_count += setUpOne<ProgressBonus>(is);

  read_count += setUpOne<PieceStandOpening>(is);
  read_count += setUpOne<PinOpening>(is);
  read_count += setUpOne<King25EffectEachBothOpening>(is);
  read_count += setUpOne<PawnDropOpening>(is);
  read_count += setUpOne<NoPawnOnStandOpening>(is);
  read_count += setUpOne<GoldRetreatOpening>(is);
  read_count += setUpOne<SilverRetreatOpening>(is);
  read_count += setUpOne<KnightAdvanceOpening>(is);
  read_count += setUpOne<AllMajorOpening>(is);
  read_count += setUpOne<KingXBlockedOpening>(is);
  read_count += setUpOne<KingXBlockedYOpening>(is);
  read_count += setUpOne<AllGoldOpening>(is);
  read_count += setUpOne<PtypeXOpening>(is);
  read_count += setUpOne<PtypeYOpening>(is);
  read_count += setUpOne<AnagumaEmptyOpening>(is);
  read_count += setUpOne<NonPawnPieceStandOpening>(is);
  read_count += setUpOne<King25EffectDefenseOpening>(is);
  read_count += setUpOne<King25EffectYDefenseOpening>(is);
  read_count += setUpOne<RookMobilityOpening>(is);
  read_count += setUpOne<BishopMobilityOpening>(is);
  read_count += setUpOne<LanceMobilityOpening>(is);
  read_count += setUpOne<RookEffectOpening>(is);
  read_count += setUpOne<BishopEffectOpening>(is);
  read_count += setUpOne<PawnAdvanceOpening>(is);
  read_count += setUpOne<PawnDropYOpening>(is);
  read_count += setUpOne<KnightCheckOpening>(is);

  read_count += setUpOne<PieceStandEnding>(is);
  read_count += setUpOne<PinEnding>(is);
  read_count += setUpOne<King25EffectEachBothEnding>(is);
  read_count += setUpOne<PawnDropEnding>(is);
  read_count += setUpOne<NoPawnOnStandEnding>(is);
  read_count += setUpOne<GoldRetreatEnding>(is);
  read_count += setUpOne<SilverRetreatEnding>(is);
  read_count += setUpOne<KnightAdvanceEnding>(is);
  read_count += setUpOne<AllMajorEnding>(is);
  read_count += setUpOne<KingXBlockedEnding>(is);
  read_count += setUpOne<KingXBlockedYEnding>(is);
  read_count += setUpOne<AllGoldEnding>(is);
  read_count += setUpOne<PtypeXEnding>(is);
  read_count += setUpOne<PtypeYEnding>(is);
  read_count += setUpOne<AnagumaEmptyEnding>(is);
  read_count += setUpOne<NonPawnPieceStandEnding>(is);
  read_count += setUpOne<King25EffectDefenseEnding>(is);
  read_count += setUpOne<King25EffectYDefenseEnding>(is);
  read_count += setUpOne<RookMobilityEnding>(is);
  read_count += setUpOne<BishopMobilityEnding>(is);
  read_count += setUpOne<LanceMobilityEnding>(is);
  read_count += setUpOne<RookEffectEnding>(is);
  read_count += setUpOne<BishopEffectEnding>(is);
  read_count += setUpOne<PawnAdvanceEnding>(is);
  read_count += setUpOne<PawnDropYEnding>(is);
  read_count += setUpOne<KnightCheckEnding>(is);

  read_count += setUpOne<KingPieceRelativeOpening>(is);
  read_count += setUpOne<KingPieceRelativeEnding>(is);
  read_count += setUpOne<NonPawnPieceStandCombination>(is);
  read_count += setUpOne<NonPawnPieceStandTurn>(is);
  read_count += setUpOne<King25EffectEachXY>(is);
  read_count += setUpOne<RookPawnY>(is);
  read_count += setUpOne<RookEffectPiece>(is);
  read_count += setUpOne<BishopEffectPiece>(is);
  read_count += setUpOne<PieceStandY>(is);
  read_count += setUpOne<RookEffectPieceKingRelative>(is);
  read_count += setUpOne<BishopEffectPieceKingRelative>(is);
  read_count += setUpOne<RookPawnYX>(is);
  read_count += setUpOne<PawnPtypeOPtypeO>(is);
  read_count += setUpOne<CanCheckNonPawnPieceStandCombination>(is);
  read_count += setUpOne<PromotedMinorPieces>(is);
  read_count += setUpOne<KingPieceRelativeNoSupport>(is);
  read_count += setUpOne<NonPawnAttacked>(is);
  read_count += setUpOne<PtypeYY>(is);
  read_count += setUpOne<PawnPtypeOPtypeOY>(is);
  read_count += setUpOne<PawnDropX>(is);
  read_count += setUpOne<King3Pieces>(is);
  read_count += setUpOne<King3PiecesXY>(is);
  read_count += setUpOne<King25EffectEachKXY>(is);
  read_count += setUpOne<BishopHead>(is);
  read_count += setUpOne<BishopHeadKingRelative>(is);
  read_count += setUpOne<KnightCheckY>(is);
  read_count += setUpOne<KnightHead>(is);
  read_count += setUpOne<RookPromoteDefense>(is);
  read_count += setUpOne<PawnDropPawnStand>(is);
  read_count += setUpOne<PawnDropPawnStandX>(is);
  read_count += setUpOne<PawnDropPawnStandY>(is);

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

osl::eval::experimental::
TestEval::TestEval(const NumEffectState &state)
  : progress(state)
{
  pawns.fill(0);
  black_pawn_count = 0;
  turn = state.getTurn();
  for (int i = PtypeTraits<PAWN>::indexMin;
       i < PtypeTraits<PAWN>::indexLimit; ++i)
  {
    const Piece pawn = state.getPieceOf(i);
    if (pawn.owner() == BLACK)
      ++black_pawn_count;
    if (pawn.isOnBoard() && !pawn.isPromoted())
      pawns[playerToIndex(pawn.owner())][pawn.position().x() - 1] =
	pawn.position().y();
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
  rook_mobility_opening = RookMobilityOpening::eval(state);
  rook_mobility_ending = RookMobilityEnding::eval(state);
  bishop_mobility_opening = BishopMobilityOpening::eval(state);
  bishop_mobility_ending = BishopMobilityEnding::eval(state);
  lance_mobility_opening = LanceMobilityOpening::eval(state);
  lance_mobility_ending = LanceMobilityEnding::eval(state);
  recalculated_value = ProgressBonus::eval(progress.progress16(BLACK),
					   progress.progress16(WHITE));

  knight_advance[0] = KnightAdvanceOpening::eval(state);
  knight_advance[1] = KnightAdvanceEnding::eval(state);
  kingx_blocked_opening = KingXBlockedOpening::eval(state);
  {
    CArray<int, 2> tmp = KingXBlockedYOpening::eval(state);
    kingx_blocked_opening[0] += tmp[0];
    kingx_blocked_opening[1] += tmp[1];
  }
  rook_effect = RookEffectBase::eval(state);
  bishop_effect = BishopEffectBase::eval(state);
  
  recalculated_opening_value =
    NoPawnOnStandOpening::eval(state, black_pawn_count) +
    GoldRetreatOpening::eval(state) + SilverRetreatOpening::eval(state) +
    knight_advance[0] + AllMajorOpening::eval(black_major_count) +
    kingx_blocked_opening[0] + kingx_blocked_opening[1] + 
    PinOpening::eval(state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]) +
    AllGoldOpening::eval(black_gold_count) + AnagumaEmptyOpening::eval(state) +
    NonPawnPieceStandOpening::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);

  King25EffectEachBoth::eval(state, king25_effect_each_opening,
			     king25_effect_each_ending);

  King25EffectBoth::countEffectAndPiecesBoth<BLACK>(state,
						    black_attack_effect, black_attack_piece,
						    white_defense_effect, white_defense_piece);
  King25EffectBoth::countEffectAndPiecesBoth<WHITE>(state, 
						    white_attack_effect, white_attack_piece,
						    black_defense_effect, black_defense_piece);
  recalculated_value +=
    King25EffectAttack::eval(state,
			     black_attack_effect,
			     black_attack_piece,
			     white_attack_effect, white_attack_piece);
  recalculated_value +=
    King25EffectYAttack::eval(state,
			      black_attack_effect,
			      black_attack_piece,
			      white_attack_effect, white_attack_piece);
  recalculated_opening_value +=
    King25EffectDefenseOpening::eval(state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
  recalculated_opening_value +=
    King25EffectYDefenseOpening::eval(state,
				      black_defense_effect,
				      black_defense_piece,
				      white_defense_effect, white_defense_piece);

  recalculated_progress_value =
    King25EffectDefenseEnding::eval(state,
				    black_defense_effect,
				    black_defense_piece,
				    white_defense_effect, white_defense_piece);
  recalculated_progress_value +=
    King25EffectYDefenseEnding::eval(state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
  recalculated_progress_value +=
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
    AllGoldEnding::eval(black_gold_count) + AnagumaEmptyEnding::eval(state) +
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);

  king_table_opening_value = KingPieceRelativeOpening::eval(state);
  king_table_ending_value = KingPieceRelativeEnding::eval(state);

  pawn_drop = PawnDropBoth::eval(state);

  ptypex_opening = PtypeXOpening::eval(state);
  ptypex_ending = PtypeXEnding::eval(state);

  ptypey_opening = PtypeYOpening::eval(state);
  ptypey_ending = PtypeYEnding::eval(state);

  pawn_empty_opening = 0;
  pawn_empty_ending = 0;

  can_check[PlayerTraits<BLACK>::index] =
    CanCheckNonPawnPieceStandCombination::canCheck<BLACK>(state);
  can_check[PlayerTraits<WHITE>::index] =
    CanCheckNonPawnPieceStandCombination::canCheck<WHITE>(state);
  piece_stand_combination = NonPawnPieceStandCombination::eval(state,
							       can_check);
  piece_stand_turn = NonPawnPieceStandTurn::eval(state);
  rook_pawn = RookPawnY::eval(state, pawns);
  piece_stand_y = PieceStandY::eval(state);

  pawn_advance_opening = PawnAdvanceOpening::eval(state);
  pawn_advance_ending = PawnAdvanceEnding::eval(state);
  knight_check = KnightCheck::eval(state);
  pawn_ptypeo = PawnPtypeOPtypeO::eval(state);

  promoted_minor_piece = PromotedMinorPieces::eval(state);

  effected_mask[PlayerTraits<BLACK>::index] =
    effected_mask_for_attacked[PlayerTraits<BLACK>::index] =
    state.effectedMask(BLACK);
  effected_mask[PlayerTraits<WHITE>::index] =
    effected_mask_for_attacked[PlayerTraits<WHITE>::index] =
    state.effectedMask(WHITE);
  mask_t black_ppawn =
    effected_mask_for_attacked[PlayerTraits<BLACK>::index].selectBit<PAWN>() &
    state.promotedPieces().getMask<PAWN>();
  mask_t white_ppawn =
    effected_mask_for_attacked[PlayerTraits<WHITE>::index].selectBit<PAWN>() &
    state.promotedPieces().getMask<PAWN>();
  effected_mask_for_attacked[PlayerTraits<BLACK>::index].clearBit<PAWN>();
  effected_mask_for_attacked[PlayerTraits<WHITE>::index].clearBit<PAWN>();
  effected_mask_for_attacked[PlayerTraits<BLACK>::index].orMask(PtypeFuns<PAWN>::indexNum, black_ppawn);
  effected_mask_for_attacked[PlayerTraits<WHITE>::index].orMask(PtypeFuns<PAWN>::indexNum, white_ppawn);
  nosupport = KingPieceRelativeNoSupport::eval(state);
  non_pawn_attacked = NonPawnAttacked::eval(state);
  knight_head = KnightHead::eval(state);

  ptype_yy = PtypeYY::eval(state);
  king3pieces = King3Pieces::eval(state);
  bishop_head = BishopHead::eval(state);
  rook_promote_defense = RookPromoteDefense::eval(state);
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

void osl::eval::experimental::
TestEval::update(const NumEffectState &new_state, Move last_move)
{
  turn = alt(turn);
  if (last_move.isPass())
  {
    invalidateCache();
    return;
  }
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
    if (captured == PAWN)
    {
      pawns[playerToIndex(alt(last_move.player()))][last_move.to().x() - 1] = 0;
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
  if (last_move.ptype() == PPAWN && last_move.isPromote())
  {
    pawns[playerToIndex(last_move.player())][last_move.from().x() - 1] = 0;
  }
  if (last_move.ptype() == PAWN)
  {
    pawns[playerToIndex(last_move.player())][last_move.to().x() - 1] = last_move.to().y();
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
  {
    rook_mobility_opening = RookMobilityOpening::eval(new_state);
    rook_mobility_ending = RookMobilityEnding::eval(new_state);
  }
  if (new_state.longEffectChanged<ROOK>() ||
      last_move.ptype() == KING)
  {
    rook_effect = RookEffectBase::eval(new_state);
  }
  if (new_state.longEffectChanged<BISHOP>())
  {
    bishop_mobility_opening = BishopMobilityOpening::eval(new_state);
    bishop_mobility_ending = BishopMobilityEnding::eval(new_state);
  }
  if (new_state.longEffectChanged<BISHOP>() || last_move.ptype() == KING)
  {
    bishop_effect = BishopEffectBase::eval(new_state);
  }
  if (new_state.longEffectChanged<LANCE>())
  {
    lance_mobility_opening = LanceMobilityOpening::eval(new_state);
    lance_mobility_ending = LanceMobilityEnding::eval(new_state);
  }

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
  
  recalculated_value = ProgressBonus::eval(progress.progress16(BLACK),
					    progress.progress16(WHITE));
  recalculated_opening_value =
    NoPawnOnStandOpening::eval(new_state, black_pawn_count) +
    gold_retreat[0] + silver_retreat[0] +
    knight_advance[0] + AllMajorOpening::eval(black_major_count) +
    kingx_blocked_opening[0] + kingx_blocked_opening[1] +
    PinOpening::eval(new_state,
		     pin_mask[playerToIndex(BLACK)],
		     pin_mask[playerToIndex(WHITE)]) +
    AllGoldOpening::eval(black_gold_count) + AnagumaEmptyOpening::eval(new_state) + NonPawnPieceStandOpening::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);

  King25EffectEachBoth::evalWithUpdate(new_state, last_move,
				       king25_effect_each_opening,
				       king25_effect_each_ending);
  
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
    King25EffectAttack::eval(new_state,
			     black_attack_effect,
			     black_attack_piece,
			     white_attack_effect, white_attack_piece);
  recalculated_value +=
    King25EffectYAttack::eval(new_state,
			      black_attack_effect,
			      black_attack_piece,
			      white_attack_effect, white_attack_piece);
  recalculated_opening_value +=
    King25EffectDefenseOpening::eval(new_state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
  recalculated_opening_value +=
    King25EffectYDefenseOpening::eval(new_state,
				      black_defense_effect,
				      black_defense_piece,
				      white_defense_effect, white_defense_piece);

  recalculated_progress_value =
    King25EffectDefenseEnding::eval(new_state,
				    black_defense_effect,
				    black_defense_piece,
				    white_defense_effect, white_defense_piece);
  recalculated_progress_value +=
    King25EffectYDefenseEnding::eval(new_state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
  recalculated_progress_value +=
    PinEnding::eval(new_state,
		    pin_mask[playerToIndex(BLACK)],
		    pin_mask[playerToIndex(WHITE)]);
  recalculated_progress_value +=
    NoPawnOnStandEnding::eval(new_state, black_pawn_count) +
    gold_retreat[1] + silver_retreat[1] +
    knight_advance[1] + AllMajorEnding::eval(black_major_count) +
    kingx_blocked_ending[0] + kingx_blocked_ending[1] +
    AllGoldEnding::eval(black_gold_count) + AnagumaEmptyEnding::eval(new_state) +
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[PlayerTraits<BLACK>::index], non_pawn_stand_count[PlayerTraits<WHITE>::index]);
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
  pawn_drop = PawnDropBoth::evalWithUpdate(new_state,
					   last_move, pawn_drop);

  ptypex_opening = PtypeXOpening::evalWithUpdate(new_state, last_move,
						 ptypex_opening);
  ptypex_ending = PtypeXEnding::evalWithUpdate(new_state, last_move,
					       ptypex_ending);

  ptypey_opening = PtypeYOpening::evalWithUpdate(new_state, last_move,
						 ptypey_opening);
  ptypey_ending = PtypeYEnding::evalWithUpdate(new_state, last_move,
					       ptypey_ending);
  CArray<bool, 2> can_check_new;
  can_check_new[PlayerTraits<BLACK>::index] =
    CanCheckNonPawnPieceStandCombination::canCheck<BLACK>(new_state);
  can_check_new[PlayerTraits<WHITE>::index] =
    CanCheckNonPawnPieceStandCombination::canCheck<WHITE>(new_state);
  piece_stand_combination =
    NonPawnPieceStandCombination::evalWithUpdate(new_state,
						 last_move,
						 piece_stand_combination,
						 can_check,
						 can_check_new);
  can_check = can_check_new;
  piece_stand_turn = NonPawnPieceStandTurn::evalWithUpdate(new_state,
							   last_move,
							   piece_stand_turn);
  rook_pawn = RookPawnY::eval(new_state, pawns);
  piece_stand_y = PieceStandY::evalWithUpdate(new_state, last_move,
					      piece_stand_y);
  pawn_advance_opening =
    PawnAdvanceOpening::evalWithUpdate(new_state,
				       last_move,
				       pawn_advance_opening);
  pawn_advance_ending =
    PawnAdvanceEnding::evalWithUpdate(new_state,
				      last_move,
				      pawn_advance_ending);
  knight_check = KnightCheck::eval(new_state);
  pawn_ptypeo = PawnPtypeOPtypeO::evalWithUpdate(new_state, last_move,
 						 pawns,
 						 pawn_ptypeo);

  promoted_minor_piece =
    PromotedMinorPieces::evalWithUpdate(new_state,
					last_move,
					promoted_minor_piece);

  nosupport = KingPieceRelativeNoSupport::evalWithUpdate(new_state, last_move,
							 effected_mask,
							 nosupport);
  non_pawn_attacked =
    NonPawnAttacked::evalWithUpdate(new_state,
				    last_move,
				    effected_mask_for_attacked,
				    non_pawn_attacked);
  effected_mask[PlayerTraits<BLACK>::index] =
    effected_mask_for_attacked[PlayerTraits<BLACK>::index] =
    new_state.effectedMask(BLACK);
  effected_mask[PlayerTraits<WHITE>::index] =
    effected_mask_for_attacked[PlayerTraits<WHITE>::index] =
    new_state.effectedMask(WHITE);
  mask_t black_ppawn =
    effected_mask_for_attacked[PlayerTraits<BLACK>::index].selectBit<PAWN>() &
    new_state.promotedPieces().getMask<PAWN>();
  mask_t white_ppawn =
    effected_mask_for_attacked[PlayerTraits<WHITE>::index].selectBit<PAWN>() &
    new_state.promotedPieces().getMask<PAWN>();
  effected_mask_for_attacked[PlayerTraits<BLACK>::index].clearBit<PAWN>();
  effected_mask_for_attacked[PlayerTraits<WHITE>::index].clearBit<PAWN>();
  effected_mask_for_attacked[PlayerTraits<BLACK>::index].orMask(PtypeFuns<PAWN>::indexNum, black_ppawn);
  effected_mask_for_attacked[PlayerTraits<WHITE>::index].orMask(PtypeFuns<PAWN>::indexNum, white_ppawn);

  ptype_yy = PtypeYY::evalWithUpdate(new_state, last_move, ptype_yy);
  king3pieces = King3Pieces::evalWithUpdate(new_state, last_move, king3pieces);
  bishop_head = BishopHead::eval(new_state);
  knight_head = KnightHead::eval(new_state);
  rook_promote_defense = RookPromoteDefense::eval(new_state);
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
  debug_info.values[TestEvalDebugInfo::KING25_EACH_OPENING] = king25_effect_each_opening[0] + king25_effect_each_opening[1];
  debug_info.values[TestEvalDebugInfo::KING25_EACH_ENDING] = king25_effect_each_ending[0] + king25_effect_each_ending[1];
  debug_info.values[TestEvalDebugInfo::PAWN_DROP_ENDING] = pawn_drop[0];
  debug_info.values[TestEvalDebugInfo::PAWN_DROP_ENDING] = pawn_drop[1];
  debug_info.values[TestEvalDebugInfo::PTYPE_X_OPENING] = ptypex_opening;
  debug_info.values[TestEvalDebugInfo::PTYPE_X_ENDING] = ptypex_ending;
  debug_info.values[TestEvalDebugInfo::PTYPE_Y_OPENING] = ptypey_opening;
  debug_info.values[TestEvalDebugInfo::PTYPE_Y_ENDING] = ptypey_ending;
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
