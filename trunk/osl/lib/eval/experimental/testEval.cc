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
    // std::cerr << typeid(Eval).name() << " " << Eval::DIM << "\n";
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

  // flat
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
  read_count += setUpOne<ProgressAttackDefense>(is);
  read_count += setUpOne<ProgressAttackDefenseAll>(is);

  // opening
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

  // midgame
  read_count += setUpOne<PieceStandMidgame>(is);
  read_count += setUpOne<PinMidgame>(is);
  read_count += setUpOne<King25EffectEachBothMidgame>(is);
  read_count += setUpOne<PawnDropMidgame>(is);
  read_count += setUpOne<NoPawnOnStandMidgame>(is);
  read_count += setUpOne<GoldRetreatMidgame>(is);
  read_count += setUpOne<SilverRetreatMidgame>(is);
  read_count += setUpOne<KnightAdvanceMidgame>(is);
  read_count += setUpOne<AllMajorMidgame>(is);
  read_count += setUpOne<KingXBlockedMidgame>(is);
  read_count += setUpOne<KingXBlockedYMidgame>(is);
  read_count += setUpOne<AllGoldMidgame>(is);
  read_count += setUpOne<PtypeXMidgame>(is);
  read_count += setUpOne<PtypeYMidgame>(is);
  read_count += setUpOne<AnagumaEmptyMidgame>(is);
  read_count += setUpOne<NonPawnPieceStandMidgame>(is);
  read_count += setUpOne<King25EffectDefenseMidgame>(is);
  read_count += setUpOne<King25EffectYDefenseMidgame>(is);
  read_count += setUpOne<RookMobilityMidgame>(is);
  read_count += setUpOne<BishopMobilityMidgame>(is);
  read_count += setUpOne<LanceMobilityMidgame>(is);
  read_count += setUpOne<RookEffectMidgame>(is);
  read_count += setUpOne<BishopEffectMidgame>(is);
  read_count += setUpOne<PawnAdvanceMidgame>(is);
  read_count += setUpOne<PawnDropYMidgame>(is);
  read_count += setUpOne<KnightCheckMidgame>(is);

  // endgame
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

  // both
  read_count += setUpOne<KingPieceRelativeOpening>(is);
  read_count += setUpOne<KingPieceRelativeMidgame>(is);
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
  read_count += setUpOne<King25Effect2>(is);
  read_count += setUpOne<King25EffectY2>(is);
  read_count += setUpOne<KnightHeadOppPiecePawnOnStand>(is);
  read_count += setUpOne<KingXBothBlocked>(is);
  read_count += setUpOne<KingXBothBlockedY>(is);
  read_count += setUpOne<KingRookBishop>(is);
  read_count += setUpOne<PromotedMinorPiecesY>(is);
  read_count += setUpOne<King25EffectSupported>(is);
  read_count += setUpOne<King25EffectSupportedY>(is);
  read_count += setUpOne<NonPawnAttackedKingRelative>(is);
  read_count += setUpOne<NonPawnAttackedPtype>(is);
  read_count += setUpOne<PtypeCount>(is);
  read_count += setUpOne<KingXBlocked3>(is);
  read_count += setUpOne<KingXBlocked3Y>(is);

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

inline
void osl::eval::experimental::
TestEval::recalculateOpening(const NumEffectState& state,
			     int black_pawn_count, int black_major_count)
{
  recalculated_stage_value[0] +=
    NoPawnOnStandOpening::eval(state, black_pawn_count) +
    knight_advance[0] + AllMajorOpening::eval(black_major_count) +
    kingx_blocked[BLACK][0] + kingx_blocked[WHITE][0] + 
    PinOpening::eval(state,
		     pin_mask[BLACK],
		     pin_mask[WHITE]) +
    AllGoldOpening::eval(black_gold_count) + AnagumaEmptyOpening::eval(state) +
    NonPawnPieceStandOpening::eval(non_pawn_stand_count[BLACK], non_pawn_stand_count[WHITE]);

  recalculated_stage_value[0] +=
    King25EffectDefenseOpening::eval(state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
  recalculated_stage_value[0] +=
    King25EffectYDefenseOpening::eval(state,
				      black_defense_effect,
				      black_defense_piece,
				      white_defense_effect, white_defense_piece);
}

inline
void osl::eval::experimental::
TestEval::recalculateMidgame(const NumEffectState& state,
			     int black_pawn_count, int black_major_count)
{
  recalculated_stage_value[1] +=
    NoPawnOnStandMidgame::eval(state, black_pawn_count) +
    knight_advance[1] + AllMajorMidgame::eval(black_major_count) +
    kingx_blocked[BLACK][1] + kingx_blocked[WHITE][1] + 
    AllGoldMidgame::eval(black_gold_count) + AnagumaEmptyMidgame::eval(state) +
    NonPawnPieceStandMidgame::eval(non_pawn_stand_count[BLACK], non_pawn_stand_count[WHITE]);
  recalculated_stage_value[1] +=
    PinMidgame::eval(state,
		    pin_mask[BLACK],
		    pin_mask[WHITE]);
  recalculated_stage_value[1] +=
    King25EffectDefenseMidgame::eval(state,
				    black_defense_effect,
				    black_defense_piece,
				    white_defense_effect, white_defense_piece);
  recalculated_stage_value[1] +=
    King25EffectYDefenseMidgame::eval(state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
}

inline
void osl::eval::experimental::
TestEval::recalculateEndgame(const NumEffectState& state,
			     int black_pawn_count, int black_major_count)
{
  recalculated_stage_value[EndgameIndex] +=
    NoPawnOnStandEnding::eval(state, black_pawn_count) +
    knight_advance[EndgameIndex] + AllMajorEnding::eval(black_major_count) +
    kingx_blocked[BLACK][EndgameIndex] + kingx_blocked[WHITE][EndgameIndex] + 
    AllGoldEnding::eval(black_gold_count) + AnagumaEmptyEnding::eval(state) +
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[BLACK], non_pawn_stand_count[WHITE]);
  recalculated_stage_value[EndgameIndex] +=
    PinEnding::eval(state,
		    pin_mask[BLACK],
		    pin_mask[WHITE]);

  recalculated_stage_value[EndgameIndex] +=
    King25EffectDefenseEnding::eval(state,
				    black_defense_effect,
				    black_defense_piece,
				    white_defense_effect, white_defense_piece);
  recalculated_stage_value[EndgameIndex] +=
    King25EffectYDefenseEnding::eval(state,
				     black_defense_effect,
				     black_defense_piece,
				     white_defense_effect, white_defense_piece);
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
      pawns[pawn.owner()][pawn.position().x() - 1] =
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
  ptype_count.fill(0);
  ptype_board_count.fill(0);
  for (int i = 0; i < Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if (piece.ptype() == KING)
      continue;
    ++ptype_count[piece.owner()][piece.ptype()];
    if (piece.isOnBoard())
      ++ptype_board_count[piece.owner()][piece.ptype()];
  }
  non_pawn_stand_count.fill(0);
  for (size_t i = 0; i < osl::PieceStand::order.size(); ++i)
  {
    const Ptype ptype = osl::PieceStand::order[i];
    if (ptype == PAWN)
      continue;
    non_pawn_stand_count[BLACK] +=
      state.countPiecesOnStand(osl::BLACK, ptype);
    non_pawn_stand_count[WHITE] += 
      state.countPiecesOnStand(osl::WHITE, ptype);
  }
  pin_mask[WHITE] = state.pin(WHITE);
  pin_mask[BLACK] = state.pin(BLACK);
  progress_independent_value = PieceEval::eval(state);
  piece_stand_value[0] = PieceStandOpening::eval(state);
  piece_stand_value[1] = PieceStandMidgame::eval(state);
  piece_stand_value[EndgameIndex] = PieceStandEnding::eval(state);
  piece_pair_value = PiecePair::eval(state, piece_pair_weights);
  RookMobilityAll::eval(state, rook_mobility);
  BishopMobilityAll::eval(state, bishop_mobility);
  LanceMobilityAll::eval(state, lance_mobility);
  recalculated_value = ProgressBonus::eval(progress.progress16(BLACK),
					   progress.progress16(WHITE));
  recalculated_value += ProgressAttackDefense::eval(
    progress.progressAttack(BLACK), progress.progressDefense(WHITE),
    progress.progressAttack(WHITE), progress.progressDefense(BLACK)) +
    ProgressAttackDefenseAll::eval(
      progress.progressAttack(BLACK), progress.progressDefense(WHITE),
      progress.progressAttack(WHITE), progress.progressDefense(BLACK));

  knight_advance[0] = KnightAdvanceOpening::eval(state);
  knight_advance[1] = KnightAdvanceMidgame::eval(state);
  knight_advance[EndgameIndex] = KnightAdvanceEnding::eval(state);

  rook_effect = RookEffectBase::eval(state);
  bishop_effect = BishopEffectBase::eval(state);

  King25EffectEachBoth::eval(state, king25_effect_each);

  King25EffectBoth::countEffectAndPiecesBoth<BLACK>(state, effect25[WHITE],
						    effect25_supported[WHITE],
						    black_attack_effect, black_attack_piece,
						    white_defense_effect, white_defense_piece,
						    black_attack_supported_piece);
  King25EffectBoth::countEffectAndPiecesBoth<WHITE>(state, effect25[BLACK],
						    effect25_supported[BLACK],
						    white_attack_effect, white_attack_piece,
						    black_defense_effect, black_defense_piece,
						    white_attack_supported_piece);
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

  kingx_blocked = KingXBothBlocked::eval(state);
  {
    int black_attack_effect2 = std::min(black_attack_effect, 63);
    int white_attack_effect2 = std::min(white_attack_effect, 63);
    int black_stand_count = state.countPiecesOnStand<ROOK>(BLACK) +
      state.countPiecesOnStand<BISHOP>(BLACK) +
      state.countPiecesOnStand<GOLD>(BLACK) +
      state.countPiecesOnStand<SILVER>(BLACK);
    int white_stand_count = state.countPiecesOnStand<ROOK>(WHITE) +
      state.countPiecesOnStand<BISHOP>(WHITE) +
      state.countPiecesOnStand<GOLD>(WHITE) +
      state.countPiecesOnStand<SILVER>(WHITE);
    CArray<int, EvalStages> result = King25Effect2::eval(state,
							black_attack_effect2,
							black_attack_piece,
							white_attack_effect2,
							white_attack_piece,
							black_stand_count,
							white_stand_count);
    CArray<int, EvalStages> result_y = King25EffectY2::eval(state,
							    black_attack_effect2,
							    black_attack_piece,
							    white_attack_effect2,
							    white_attack_piece,
							    black_stand_count,
							    white_stand_count);
    CArray<int, EvalStages> result_supported =
      King25EffectSupported::eval(black_attack_piece,
				  white_attack_piece,
				  black_attack_supported_piece,
				  white_attack_supported_piece);
    CArray<int, EvalStages> result_supported_y =
      King25EffectSupportedY::eval(black_attack_piece,
				   white_attack_piece,
				   black_attack_supported_piece,
				   white_attack_supported_piece,
				   state.getKingPosition<BLACK>().y(),
				   state.getKingPosition<WHITE>().y());
    CArray<int, EvalStages> x_blocked3 = KingXBlocked3::eval(state);

    CArray<int, EvalStages> king_rook_bishop = KingRookBishop::eval(state);
    for (int i = 0; i < EvalStages; ++i)
    {
      recalculated_stage_value[i] = result[i] + result_y[i] + king_rook_bishop[i] + result_supported[i] + result_supported_y[i] + x_blocked3[i];
    }
  }

  {
    CArray<int, 2> tmp = KingXBlockedOpening::eval(state);
    kingx_blocked[BLACK][0] += tmp[BLACK];
    kingx_blocked[WHITE][0] += tmp[WHITE];
    tmp = KingXBlockedYOpening::eval(state);
    kingx_blocked[BLACK][0] += tmp[BLACK];
    kingx_blocked[WHITE][0] += tmp[WHITE];
  }
  {
    CArray<int, 2> tmp = KingXBlockedMidgame::eval(state);
    kingx_blocked[BLACK][1] += tmp[BLACK];
    kingx_blocked[WHITE][1] += tmp[WHITE];
    tmp = KingXBlockedYMidgame::eval(state);
    kingx_blocked[BLACK][1] += tmp[BLACK];
    kingx_blocked[WHITE][1] += tmp[WHITE];
  }
  {
    CArray<int, 2> tmp = KingXBlockedEnding::eval(state);
    kingx_blocked[BLACK][EndgameIndex] += tmp[BLACK];
    kingx_blocked[WHITE][EndgameIndex] += tmp[WHITE];
    tmp = KingXBlockedYEnding::eval(state);
    kingx_blocked[BLACK][EndgameIndex] += tmp[BLACK];
    kingx_blocked[WHITE][EndgameIndex] += tmp[WHITE];
  }
  const CArray<int,EvalStages> silver_retreat = SilverRetreatBoth::eval(state);
  const CArray<int,EvalStages> gold_retreat = GoldRetreatBoth::eval(state);
  for (int i=0; i<EvalStages; ++i)
    recalculated_stage_value[i] += silver_retreat[i]+gold_retreat[i];
  if (needOpening())
    recalculateOpening(state, black_pawn_count, black_major_count);
  recalculateMidgame(state, black_pawn_count, black_major_count);
  if (needEndgame())
    recalculateEndgame(state, black_pawn_count, black_major_count);

  king_table_value[0] = KingPieceRelativeOpening::eval(state);
  king_table_value[1] = KingPieceRelativeMidgame::eval(state);
  king_table_value[EndgameIndex] = KingPieceRelativeEnding::eval(state);

  pawn_drop = PawnDropBoth::eval(state);

  ptypex[0] = PtypeXOpening::eval(state);
  ptypex[1] = PtypeXMidgame::eval(state);
  ptypex[EndgameIndex] = PtypeXEnding::eval(state);

  ptypey[0] = PtypeYOpening::eval(state);
  ptypey[1] = PtypeYMidgame::eval(state);
  ptypey[EndgameIndex] = PtypeYEnding::eval(state);

  can_check[BLACK] =
    CanCheckNonPawnPieceStandCombination::canCheck<BLACK>(state);
  can_check[WHITE] =
    CanCheckNonPawnPieceStandCombination::canCheck<WHITE>(state);
  piece_stand_combination = NonPawnPieceStandCombination::eval(state,
							       can_check);
  NonPawnPieceStandTurn::eval(state, piece_stand_turn);
  rook_pawn = RookPawnY::eval(state, pawns);
  piece_stand_y = PieceStandY::eval(state);

  pawn_advance[0] = PawnAdvanceOpening::eval(state);
  pawn_advance[1] = PawnAdvanceMidgame::eval(state);
  pawn_advance[EndgameIndex] = PawnAdvanceEnding::eval(state);
  knight_check = KnightCheck::eval(state);
  pawn_ptypeo = PawnPtypeOPtypeO::eval(state);

  promoted_minor_piece = PromotedMinorPieces::eval(state);

  effected_mask[BLACK] =
    effected_mask_for_attacked[BLACK] =
    state.effectedMask(BLACK);
  effected_mask[WHITE] =
    effected_mask_for_attacked[WHITE] =
    state.effectedMask(WHITE);
  mask_t black_ppawn =
    effected_mask_for_attacked[BLACK].selectBit<PAWN>() &
    state.promotedPieces().getMask<PAWN>();
  mask_t white_ppawn =
    effected_mask_for_attacked[WHITE].selectBit<PAWN>() &
    state.promotedPieces().getMask<PAWN>();
  effected_mask_for_attacked[BLACK].clearBit<PAWN>();
  effected_mask_for_attacked[WHITE].clearBit<PAWN>();
  effected_mask_for_attacked[BLACK].orMask(PtypeFuns<PAWN>::indexNum, black_ppawn);
  effected_mask_for_attacked[WHITE].orMask(PtypeFuns<PAWN>::indexNum, white_ppawn);
  nosupport = KingPieceRelativeNoSupport::eval(state);
  NonPawnAttacked::eval(state, non_pawn_attacked);
  NonPawnAttackedPtype::eval(state, attacked_mask, non_pawn_attacked_ptype);
  knight_head = KnightHead::eval(state);

  ptype_yy = PtypeYY::eval(state);
  king3pieces = King3Pieces::eval(state);
  bishop_head = BishopHead::eval(state);
  rook_promote_defense = RookPromoteDefense::eval(state);
  PtypeCount::eval(ptype_count, ptype_board_count, ptype_count_value);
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
      ++non_pawn_stand_count[last_move.player()];
    }
    if (captured == PAWN)
    {
      pawns[alt(last_move.player())][last_move.to().x() - 1] = 0;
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
    --non_pawn_stand_count[last_move.player()];
  }
  if (last_move.ptype() == PPAWN && last_move.isPromote())
  {
    pawns[last_move.player()][last_move.from().x() - 1] = 0;
  }
  if (last_move.ptype() == PAWN)
  {
    pawns[last_move.player()][last_move.to().x() - 1] = last_move.to().y();
  }
  const Position kb = new_state.getKingPosition<BLACK>(), kw = new_state.getKingPosition<WHITE>();
  {
    const BoardMask mask = new_state.changedEffects();
    const bool update_black = mask.anyInRange(Board_Mask_Table5x5.mask(kw)); // black attack to white
    const bool update_white = mask.anyInRange(Board_Mask_Table5x5.mask(kb));
    if (update_black ||
	(effect25_supported[WHITE] & new_state.effectedMask(BLACK)) !=
	effect25_supported[WHITE] ||
	(~effect25_supported[WHITE] & effect25[WHITE] & ~new_state.effectedMask(BLACK)) !=
	(~effect25_supported[WHITE] & effect25[WHITE]))
      King25EffectBoth::countEffectAndPiecesBoth<BLACK>(
	new_state, effect25[WHITE], effect25_supported[WHITE],
	black_attack_effect, black_attack_piece,
	white_defense_effect, white_defense_piece,
	black_attack_supported_piece);
    if (update_white ||
	(effect25_supported[BLACK] & new_state.effectedMask(WHITE)) !=
	effect25_supported[BLACK] ||
	(~effect25_supported[BLACK] & effect25[BLACK] & ~new_state.effectedMask(WHITE)) !=
	(~effect25_supported[BLACK] & effect25[BLACK]))
      King25EffectBoth::countEffectAndPiecesBoth<WHITE>(
	new_state, effect25[BLACK], effect25_supported[BLACK],
	white_attack_effect, white_attack_piece,
	black_defense_effect, black_defense_piece,
	white_attack_supported_piece);
  }
  progress.update(new_state, last_move);

  pin_mask[WHITE] = new_state.pin(WHITE);
  pin_mask[BLACK] = new_state.pin(BLACK);
  progress_independent_value =
    PieceEval::evalWithUpdate(new_state, last_move, progress_independent_value);
  piece_stand_value[0] =
    PieceStandOpening::evalWithUpdate(new_state, last_move,
				      piece_stand_value[0]);
  piece_stand_value[1] =
    PieceStandMidgame::evalWithUpdate(new_state, last_move,
				      piece_stand_value[1]);
  piece_stand_value[EndgameIndex] =
    PieceStandEnding::evalWithUpdate(new_state, last_move,
				     piece_stand_value[EndgameIndex]);
  if (new_state.longEffectChanged<ROOK>())
  {
    RookMobilityAll::eval(new_state, rook_mobility);
  }
  if (new_state.longEffectChanged<ROOK>() ||
      last_move.ptype() == KING)
  {
    rook_effect = RookEffectBase::eval(new_state);
  }
  if (new_state.longEffectChanged<BISHOP>())
  {
    BishopMobilityAll::eval(new_state, bishop_mobility);
  }
  if (new_state.longEffectChanged<BISHOP>() || last_move.ptype() == KING)
  {
    bishop_effect = BishopEffectBase::eval(new_state);
  }
  if (new_state.longEffectChanged<LANCE>())
  {
    LanceMobilityAll::eval(new_state, lance_mobility);
  }

  if (new_state.anyEffectChanged<KNIGHT>()) {
    knight_advance[0] = KnightAdvanceOpening::eval(new_state);
    knight_advance[1] = KnightAdvanceMidgame::eval(new_state);
    knight_advance[EndgameIndex] = KnightAdvanceEnding::eval(new_state);
  }
  KingXBlockedBoth::evalWithUpdateBang(new_state, last_move, kingx_blocked);
  const CArray<int,EvalStages> silver_retreat = SilverRetreatBoth::eval(new_state);
  const CArray<int,EvalStages> gold_retreat = GoldRetreatBoth::eval(new_state);
  for (int i=0; i<EvalStages; ++i)
    recalculated_stage_value[i] = silver_retreat[i]+gold_retreat[i];
  
  recalculated_value = ProgressBonus::eval(progress.progress16(BLACK),
					    progress.progress16(WHITE));
  recalculated_value += ProgressAttackDefense::eval(
    progress.progressAttack(BLACK), progress.progressDefense(WHITE),
    progress.progressAttack(WHITE), progress.progressDefense(BLACK)) +
    ProgressAttackDefenseAll::eval(
      progress.progressAttack(BLACK), progress.progressDefense(WHITE),
      progress.progressAttack(WHITE), progress.progressDefense(BLACK));
  King25EffectEachBoth::evalWithUpdate(new_state, last_move,
				       king25_effect_each);
  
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

  if (needOpening())
    recalculateOpening(new_state, black_pawn_count, black_major_count);
  recalculateMidgame(new_state, black_pawn_count, black_major_count);
  if (needEndgame())
    recalculateEndgame(new_state, black_pawn_count, black_major_count);

  {
    int black_attack_effect2 = std::min(black_attack_effect, 63);
    int white_attack_effect2 = std::min(white_attack_effect, 63);
    int black_stand_count = new_state.countPiecesOnStand<ROOK>(BLACK) +
      new_state.countPiecesOnStand<BISHOP>(BLACK) +
      new_state.countPiecesOnStand<GOLD>(BLACK) +
      new_state.countPiecesOnStand<SILVER>(BLACK);
    int white_stand_count = new_state.countPiecesOnStand<ROOK>(WHITE) +
      new_state.countPiecesOnStand<BISHOP>(WHITE) +
      new_state.countPiecesOnStand<GOLD>(WHITE) +
      new_state.countPiecesOnStand<SILVER>(WHITE);
    CArray<int, EvalStages> result = King25Effect2::eval(new_state,
							 black_attack_effect2,
							 black_attack_piece,
							 white_attack_effect2,
							 white_attack_piece,
							 black_stand_count,
							 white_stand_count);
    CArray<int, EvalStages> result_y = King25EffectY2::eval(new_state,
							    black_attack_effect2,
							    black_attack_piece,
							    white_attack_effect2,
							    white_attack_piece,
							    black_stand_count,
							    white_stand_count);
    CArray<int, EvalStages> result_supported =
      King25EffectSupported::eval(black_attack_piece,
				  white_attack_piece,
				  black_attack_supported_piece,
				  white_attack_supported_piece);
    CArray<int, EvalStages> result_supported_y =
      King25EffectSupportedY::eval(black_attack_piece,
				   white_attack_piece,
				   black_attack_supported_piece,
				   white_attack_supported_piece,
				   new_state.getKingPosition<BLACK>().y(),
				   new_state.getKingPosition<WHITE>().y());
    CArray<int, EvalStages> king_rook_bishop = KingRookBishop::eval(new_state);
    CArray<int, EvalStages> x_blocked3 = KingXBlocked3::eval(new_state);
    for (int i = 0; i < EvalStages; ++i)
    {
      recalculated_stage_value[i] += result[i] + result_y[i] + king_rook_bishop[i] + result_supported[i] + result_supported_y[i] + x_blocked3[i];
    }
  }
  {
    // optimization memo: 
    //  king_table_opening_value =
    //    king_opening_table.evalWithUpdate(new_state,
    //				      last_move, king_table_opening_value);
    //  king_table_ending_value =
    //    king_ending_table.evalWithUpdate(new_state,
    //				      last_move, king_table_ending_value);
    king_table_value = KingPieceRelative::evalWithUpdate
      (new_state, last_move, king_table_value);
  }
  piece_pair_value = PiecePair::evalWithUpdateCompiled(new_state,
						       last_move,
						       piece_pair_value);
  pawn_drop = PawnDropBoth::evalWithUpdate(new_state,
					   last_move, pawn_drop);

  ptypex[0] = PtypeXOpening::evalWithUpdate(new_state, last_move,
					    ptypex[0]);
  ptypex[1] = PtypeXMidgame::evalWithUpdate(new_state, last_move,
					    ptypex[1]);
  ptypex[EndgameIndex] = PtypeXEnding::evalWithUpdate(new_state, last_move,
					       ptypex[EndgameIndex]);

  ptypey[0] = PtypeYOpening::evalWithUpdate(new_state, last_move,
						 ptypey[0]);
  ptypey[1] = PtypeYMidgame::evalWithUpdate(new_state, last_move,
						 ptypey[1]);
  ptypey[EndgameIndex] = PtypeYEnding::evalWithUpdate(new_state, last_move,
					       ptypey[EndgameIndex]);
  CArray<bool, 2> can_check_new;
  can_check_new[BLACK] =
    CanCheckNonPawnPieceStandCombination::canCheck<BLACK>(new_state);
  can_check_new[WHITE] =
    CanCheckNonPawnPieceStandCombination::canCheck<WHITE>(new_state);
  piece_stand_combination =
    NonPawnPieceStandCombination::evalWithUpdate(new_state,
						 last_move,
						 piece_stand_combination,
						 can_check,
						 can_check_new);
  can_check = can_check_new;
  NonPawnPieceStandTurn::evalWithUpdateBang(new_state,
					    last_move,
					    piece_stand_turn);
  rook_pawn = RookPawnY::eval(new_state, pawns);
  piece_stand_y = PieceStandY::evalWithUpdate(new_state, last_move,
					      piece_stand_y);
  PawnAdvanceAll::evalWithUpdateBang(new_state,
				     last_move,
				     pawn_advance);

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
  NonPawnAttacked::evalWithUpdateBang(new_state,
				      last_move,
				      effected_mask_for_attacked,
				      non_pawn_attacked);
  NonPawnAttackedPtype::evalWithUpdateBang(
    new_state, last_move, effected_mask_for_attacked,
    attacked_mask, non_pawn_attacked_ptype);
  effected_mask[BLACK] =
    effected_mask_for_attacked[BLACK] =
    new_state.effectedMask(BLACK);
  effected_mask[WHITE] =
    effected_mask_for_attacked[WHITE] =
    new_state.effectedMask(WHITE);
  mask_t black_ppawn =
    effected_mask_for_attacked[BLACK].selectBit<PAWN>() &
    new_state.promotedPieces().getMask<PAWN>();
  mask_t white_ppawn =
    effected_mask_for_attacked[WHITE].selectBit<PAWN>() &
    new_state.promotedPieces().getMask<PAWN>();
  effected_mask_for_attacked[BLACK].clearBit<PAWN>();
  effected_mask_for_attacked[WHITE].clearBit<PAWN>();
  effected_mask_for_attacked[BLACK].orMask(PtypeFuns<PAWN>::indexNum, black_ppawn);
  effected_mask_for_attacked[WHITE].orMask(PtypeFuns<PAWN>::indexNum, white_ppawn);

  ptype_yy = PtypeYY::evalWithUpdate(new_state, last_move, ptype_yy);
  king3pieces = King3Pieces::evalWithUpdate(new_state, last_move, king3pieces);
  bishop_head = BishopHead::eval(new_state);
  knight_head = KnightHead::eval(new_state);
  rook_promote_defense = RookPromoteDefense::eval(new_state);
  PtypeCount::evalWithUpdateBang(last_move, ptype_count, ptype_board_count,
				 ptype_count_value);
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
  debug_info.values[TestEvalDebugInfo::ROOK_MOBILITY] = 0; // XXX progress dependent now
  debug_info.values[TestEvalDebugInfo::BISHOP_MOBILITY] = 0; // XXX
  debug_info.values[TestEvalDebugInfo::LANCE_MOBILITY] = 0; // XXX
  int black_attack_effect, black_attack_piece, black_defense_effect, black_defense_piece,
    white_attack_effect, white_attack_piece, white_defense_effect, white_defense_piece;
  King25EffectBoth::countEffectAndPiecesBoth<BLACK>(state, effect25[WHITE],
						    effect25_supported[WHITE],
						    black_attack_effect, black_attack_piece,
						    white_defense_effect, white_defense_piece,
						    black_attack_supported_piece);
  King25EffectBoth::countEffectAndPiecesBoth<WHITE>(state, effect25[BLACK],
						    effect25_supported[BLACK],
						    white_attack_effect, white_attack_piece,
						    black_defense_effect, black_defense_piece,
						    white_attack_supported_piece);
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
  debug_info.values[TestEvalDebugInfo::KING_PIECE_OPENING] = king_table_value[0];
  debug_info.values[TestEvalDebugInfo::KING_PIECE_ENDING] = king_table_value[EndgameIndex];
  debug_info.values[TestEvalDebugInfo::PIECE_STAND_OPENING] = piece_stand_value[0];
  debug_info.values[TestEvalDebugInfo::PIECE_STAND_ENDING] = piece_stand_value[EndgameIndex];
  debug_info.values[TestEvalDebugInfo::KING25_EACH_OPENING] = king25_effect_each[BLACK][0] + king25_effect_each[WHITE][0];
  debug_info.values[TestEvalDebugInfo::KING25_EACH_ENDING] = king25_effect_each[WHITE][EndgameIndex] + king25_effect_each[WHITE][EndgameIndex];
  debug_info.values[TestEvalDebugInfo::PAWN_DROP_ENDING] = pawn_drop[0];
  debug_info.values[TestEvalDebugInfo::PAWN_DROP_ENDING] = pawn_drop[EndgameIndex];
  debug_info.values[TestEvalDebugInfo::PTYPE_X_OPENING] = ptypex[0];
  debug_info.values[TestEvalDebugInfo::PTYPE_X_ENDING] = ptypex[EndgameIndex];
  debug_info.values[TestEvalDebugInfo::PTYPE_Y_OPENING] = ptypey[0];
  debug_info.values[TestEvalDebugInfo::PTYPE_Y_ENDING] = ptypey[EndgameIndex];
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
    knight_advance[EndgameIndex];
  debug_info.values[TestEvalDebugInfo::KINGX_BLOCKED_OPENING] =
    kingx_blocked[BLACK][0] + kingx_blocked[WHITE][0];
  debug_info.values[TestEvalDebugInfo::KINGX_BLOCKED_ENDING] =
    kingx_blocked[BLACK][EndgameIndex] + kingx_blocked[WHITE][EndgameIndex];
  debug_info.values[TestEvalDebugInfo::PIN_OPENING] =
    PinOpening::eval(state,
		     pin_mask[BLACK],
		     pin_mask[WHITE]);
  debug_info.values[TestEvalDebugInfo::PIN_ENDING] =
    PinEnding::eval(state,
		     pin_mask[BLACK],
		     pin_mask[WHITE]);
  debug_info.values[TestEvalDebugInfo::ALL_GOLD_OPENING] =
    AllGoldOpening::eval(black_gold_count);
  debug_info.values[TestEvalDebugInfo::ALL_GOLD_ENDING] =
    AllGoldEnding::eval(black_gold_count);
  debug_info.values[TestEvalDebugInfo::ANAGUMA_EMPTY_OPENING] =
    AnagumaEmptyOpening::eval(state);
  debug_info.values[TestEvalDebugInfo::ANAGUMA_EMPTY_ENDING] =
    AnagumaEmptyEnding::eval(state);
  debug_info.values[TestEvalDebugInfo::STAND_EXCEPT_PAWN_OPENING] =
    NonPawnPieceStandOpening::eval(non_pawn_stand_count[BLACK], non_pawn_stand_count[WHITE]);
  debug_info.values[TestEvalDebugInfo::STAND_EXCEPT_PAWN_ENDING] =
    NonPawnPieceStandEnding::eval(non_pawn_stand_count[BLACK], non_pawn_stand_count[WHITE]);
  return debug_info;
}

#define DEBUGPRINT(x) std::cerr << "  " << #x << " " << x << "\n"
void osl::eval::experimental::TestEval::
debug() const
{
  DEBUGPRINT(king_table_value[0]);
  DEBUGPRINT(piece_stand_value[0]);
  DEBUGPRINT(king25_effect_each[BLACK][0] + king25_effect_each[WHITE][0]);
  DEBUGPRINT(ptypex[0]);
  DEBUGPRINT(ptypey[0]);
  DEBUGPRINT(rook_mobility[0]);
  DEBUGPRINT(bishop_mobility[0]);
  DEBUGPRINT(lance_mobility[0]);
  DEBUGPRINT(rook_effect[0]);
  DEBUGPRINT(bishop_effect[0]);
  DEBUGPRINT(piece_stand_combination[0]); 
  DEBUGPRINT(piece_stand_turn[0][turn]);
  DEBUGPRINT(rook_pawn[0]);
  DEBUGPRINT(pawn_drop[0]);
  DEBUGPRINT(piece_stand_y[0]);
  DEBUGPRINT(knight_check[0]);
  DEBUGPRINT(pawn_advance[0]);
  DEBUGPRINT(pawn_ptypeo[0]);
  DEBUGPRINT(promoted_minor_piece[0]);
  DEBUGPRINT(nosupport[0]);
  DEBUGPRINT(non_pawn_attacked[0][turn]);
  DEBUGPRINT(ptype_yy[0]);
  DEBUGPRINT(king3pieces[0]);
  DEBUGPRINT(recalculated_stage_value[0]);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
