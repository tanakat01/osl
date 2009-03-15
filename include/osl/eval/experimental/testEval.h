/* testEval.h
 */

#ifndef EVAL_EXPERIMENTAL_TESTEVAL_H
#define EVAL_EXPERIMENTAL_TESTEVAL_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/pieceEval.h"
#include "osl/eval/experimental/evalStagePair.h"
#include "osl/eval/evalTraits.h"
#include "osl/state/numEffectState.h"
#include "osl/progress/progress32.h"
#include "osl/progress/effect5x3.h"
#include "osl/progress/experimental/testProgress.h"
#include "osl/container/tripleInt.h"

#define USE_TEST_PROGRESS
// TestProgressの学習の時だけ定義
// #define LEARN_TEST_PROGRESS

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      using namespace osl::progress::experimental;

      struct TestEvalDebugInfo
      {
	enum
	{
	  EVAL, OPENING, ENDGAME, PROGRESS_INDEPENDENT,
	  PROGRESS,
	  // progress independent
	  PIECE, ROOK_MOBILITY, BISHOP_MOBILITY, LANCE_MOBILITY,
	  PIECE_PAIR, KING25_EFFECT,
	  // opening and ending
	  KING_PIECE_OPENING, KING_PIECE_ENDING,
	  PIECE_STAND_OPENING, PIECE_STAND_ENDING,
	  PAWN_DROP_OPENING, PAWN_DROP_ENDING,
	  PTYPE_X_OPENING, PTYPE_X_ENDING,
	  PTYPE_Y_OPENING, PTYPE_Y_ENDING,
	  KING25_EACH_OPENING, KING25_EACH_ENDING,
	  NO_PAWN_OPENING, NO_PAWN_ENDING,
	  GOLD_RETREAT_OPENING, GOLD_RETREAT_ENDING,
	  SILVER_RETREAT_OPENING, SILVER_RETREAT_ENDING,
	  KNIGHT_BLOCKED_OPENING, KNIGHT_BLOCKED_ENDING,
	  KINGX_BLOCKED_OPENING, KINGX_BLOCKED_ENDING,
	  ROOK_PAWN_OPENING, ROOK_PAWN_ENDING,
	  PIN_OPENING, PIN_ENDING,
	  ALL_GOLD_OPENING, ALL_GOLD_ENDING,
	  ANAGUMA_EMPTY_OPENING, ANAGUMA_EMPTY_ENDING,
	  STAND_EXCEPT_PAWN_OPENING, STAND_EXCEPT_PAWN_ENDING,
	  FEATURE_LIMIT
	};
	CArray<int, FEATURE_LIMIT> values;
      };

      class TestEval
      {
      private:
	enum { INVALID=EvalTraits<BLACK>::MAX_VALUE+1 };
	static bool initialized_flag;
	static Weights piece_pair_weights;
	static int progress_weight;
	mutable int cache;
#ifdef USE_TEST_PROGRESS
	osl::progress::experimental::TestProgress progress;
#else
	osl::progress::Effect5x3 progress;
#endif
	CArray<PieceMask, 2> pin_mask;
	CArray<PieceMask, 2> effect25; // index: owner of king
	CArray<PieceMask, 2> effect25_supported; // index: owner of king
	// flat
	int progress_independent_value, // should be renamed to piece
	  recalculated_value, piece_pair_value;
	TripleInt ptypey, ptypex, king_table_value;
	TripleInt piece_stand_value, recalculated_stage_value, pawn_advance;
	TripleInt rook_mobility, bishop_mobility, lance_mobility;
	TripleIntPair kingx_blocked, king25_effect_each;
	int black_pawn_count;
	int black_major_count, black_gold_count;
	CArray<int, 2> non_pawn_stand_count;
	int black_attack_effect, black_attack_piece,
	  white_attack_effect, white_attack_piece,
	  black_attack_supported_piece, white_attack_supported_piece;
	int black_defense_effect, black_defense_piece,
	  white_defense_effect, white_defense_piece;
	TripleInt knight_advance, pawn_drop, promoted_minor_piece, rook_pawn,
	  rook_effect, bishop_effect, bishop_head, nosupport, ptype_yy, king3pieces;
	TripleInt rook_promote_defense;
	TripleInt piece_stand_combination, piece_stand_y, knight_check,
	  knight_head, pawn_ptypeo, ptype_count_value;
	TripleIntPair piece_stand_turn, non_pawn_attacked,
	  non_pawn_attacked_ptype;
	CArray<bool, 2> can_check; // king is defense
	CArray2d<int, 2, 9> pawns;
	Player turn;
	CArray<PieceMask, 2> effected_mask;
	CArray<PieceMask, 2> effected_mask_for_attacked;
	CArray<PieceMask, 40> attacked_mask;
	CArray2d<int, 2, PTYPE_SIZE> ptype_count, ptype_board_count;
	static const int ROUND_UP = 2;
	static int roundUp(int v)
	{
	  return v & (~(ROUND_UP-1)); 
	}
	void recalculateOpening(const NumEffectState& state,
				int black_pawn_count, int black_major_count);
	void recalculateMidgame(const NumEffectState& state,
				int black_pawn_count, int black_major_count);
	void recalculateEndgame(const NumEffectState& state,
				int black_pawn_count, int black_major_count);
      public:
	TestEval(const NumEffectState &state);
	void changeTurn() { }
	static bool initialized()
	{
	  return initialized_flag;
	}
	static bool setUp(const char *filename);
	static bool setUp();
	int progressIndependentValue() const 
	{
	  return progress_independent_value + recalculated_value + piece_pair_value;
	}
	void debug() const;
	int openingValue() const 
	{
	  return (king_table_value[0] +
		  piece_stand_value[0] +
		  king25_effect_each[BLACK][0] + king25_effect_each[WHITE][0] +
		  ptypex[0] +
		  ptypey[0] +
 		  rook_mobility[0] +
 		  bishop_mobility[0] +
 		  lance_mobility[0] +
		  rook_effect[0] +
		  bishop_effect[0] +
		  piece_stand_combination[0] + 
		  piece_stand_turn[turn][0] +
		  rook_pawn[0] +
		  pawn_drop[0] +
		  piece_stand_y[0] +
		  knight_check[0] +
		  pawn_advance[0] +
		  pawn_ptypeo[0] +
		  promoted_minor_piece[0] +
		  nosupport[0] +
		  non_pawn_attacked[turn][0] +
		  non_pawn_attacked_ptype[turn][0] +
		  ptype_yy[0] +
		  king3pieces[0] +
		  bishop_head[0] +
		  knight_head[0] +
		  rook_promote_defense[0] +
		  ptype_count_value[0] +
		  recalculated_stage_value[0]);
	}
	int midgameValue() const 
	{
	  return (king_table_value[1] +
		  piece_stand_value[1] +
		  king25_effect_each[BLACK][1] + king25_effect_each[WHITE][1] +
		  ptypex[1] +
		  ptypey[1] +
 		  rook_mobility[1] +
 		  bishop_mobility[1] +
 		  lance_mobility[1] +
		  rook_effect[1] +
		  bishop_effect[1] +
		  piece_stand_combination[1] + 
		  piece_stand_turn[turn][1] +
		  rook_pawn[1] +
		  pawn_drop[1] +
		  piece_stand_y[1] +
		  knight_check[1] +
		  pawn_advance[1] +
		  pawn_ptypeo[1] +
		  promoted_minor_piece[1] +
		  nosupport[1] +
		  non_pawn_attacked[turn][1] +
		  non_pawn_attacked_ptype[turn][1] +
		  ptype_yy[1] +
		  king3pieces[1] +
		  bishop_head[1] +
		  knight_head[1] +
		  rook_promote_defense[1] +
		  ptype_count_value[1] +
		  recalculated_stage_value[1]);
	}
	int endgameValue() const 
	{
	  return (king_table_value[EndgameIndex] +
		  piece_stand_value[EndgameIndex] +
		  king25_effect_each[BLACK][EndgameIndex] + king25_effect_each[WHITE][EndgameIndex] +
		  ptypex[EndgameIndex] +
		  ptypey[EndgameIndex] +
 		  rook_mobility[EndgameIndex] +
 		  bishop_mobility[EndgameIndex] +
 		  lance_mobility[EndgameIndex] +
		  rook_effect[EndgameIndex] +
		  bishop_effect[EndgameIndex] +
		  piece_stand_combination[EndgameIndex] + 
		  piece_stand_turn[turn][EndgameIndex] +
		  rook_pawn[EndgameIndex] +
		  pawn_drop[EndgameIndex] +
		  piece_stand_y[EndgameIndex] +
		  pawn_advance[EndgameIndex] +
		  knight_check[EndgameIndex] +
		  pawn_ptypeo[EndgameIndex] +
		  promoted_minor_piece[EndgameIndex] +
		  nosupport[EndgameIndex] +
		  non_pawn_attacked[turn][EndgameIndex] +
		  non_pawn_attacked_ptype[turn][EndgameIndex] +
		  ptype_yy[EndgameIndex] +
		  king3pieces[EndgameIndex] +
		  bishop_head[EndgameIndex] +
		  knight_head[EndgameIndex] +
		  rook_promote_defense[EndgameIndex] +
		  ptype_count_value[EndgameIndex] +
		  recalculated_stage_value[EndgameIndex]);
	}
	void invalidateCache() { cache=INVALID; }
	int composeOpenMidEndgame() const
	{
	  const int progress_max = TestProgress::maxProgress(), c = progress_max/2;
	  const int progress = this->progress.progress();
	  int sum = progressIndependentValue() * progress_max;
	  if (progress < c) 
	  {
	    sum += openingValue() * 2*(c - progress);
	    sum += midgameValue() * 2*progress;
	  }
	  else 
	  {
	    sum += midgameValue() * 2*(progress_max - progress);
	    sum += endgameValue() * 2*(progress - c);
	  }
	  return sum;
	}
	bool needOpening() const { 
#if (! defined LEARN_TEST_PROGRESS)
	  return progress.progress() < TestProgress::maxProgress()/2; 
#else
	  return true;
#endif
	}
	bool needEndgame() const {
#if (! defined LEARN_TEST_PROGRESS)
	  return progress.progress() > TestProgress::maxProgress()/2; 
#else
	  return true;
#endif
	}
	int value() const
	{
	  if (cache==INVALID) 
	  {
#ifdef USE_TEST_PROGRESS
	    cache = roundUp(composeOpenMidEndgame());
#else
	    cache = roundUp(progressIndependentValue() * 16 +
			 openingValue() * (16 - progress.progress16().value()) + 
			 endgameValue() * progress.progress16().value());
#endif
	  }
	  return cache;
	}
	int expect(const NumEffectState &state, Move move) const;
	template<Player P>
	void updateSub(const NumEffectState &new_state, Move last_move);
	void update(const NumEffectState &new_state, Move last_move);
	const Progress32 progress32() const
	{ 
	  return Progress32(progress.progress16(BLACK).value()
			    + progress.progress16(WHITE).value()); 
	}
	const Progress16 progress16() const { return progress.progress16(); }
	const PieceMask pins(Player player) const
	{
	  return pin_mask[playerToIndex(player)];
	}
      public:
	static int infty()
	{
#ifdef USE_TEST_PROGRESS
	  return 57984 * TestProgress::maxProgress();
#else
	  return 57984 * 16;
#endif
	}
	static int captureValue(PtypeO ptypeO) {
	  assert(isValidPtypeO(ptypeO));
	  return roundUp((-PieceEval::value(ptypeO) +
			  PieceEval::value(newPtypeO(alt(getOwner(ptypeO)), unpromote(getPtype(ptypeO))))) * seeScale());
	}
	static int seeScale() {
#ifdef USE_TEST_PROGRESS
	  return TestProgress::maxProgress();
#else
	  return 16;
#endif
	}

	TestEvalDebugInfo debugInfo(const NumEffectState &state);
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_TESTEVAL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
