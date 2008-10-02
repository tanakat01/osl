/* testEval.h
 */

#ifndef EVAL_EXPERIMENTAL_TESTEVAL_H
#define EVAL_EXPERIMENTAL_TESTEVAL_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/pieceEval.h"
#include "osl/eval/evalTraits.h"
#include "osl/state/numEffectState.h"
#include "osl/progress/progress32.h"
#include "osl/progress/effect5x3.h"
#include "osl/progress/experimental/testProgress.h"

//#define USE_TEST_PROGRESS

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      using namespace osl::progress::experimental;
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
	// Progress independent
	// Progress dependent
	CArray<PieceMask, 2> pin_mask;
	int progress_independent_value,
	  recalculated_value, king_table_opening_value,
	  king_table_ending_value, piece_pair_value,
	  piece_stand_opening_value, piece_stand_ending_value,
	  recalculated_progress_value, 
	  recalculated_opening_value,
	  pawn_opening, pawn_ending, ptypex_opening, ptypex_ending,
	  ptypey_opening, ptypey_ending,
	  pawn_empty_opening, pawn_empty_ending,
	  rook_mobility, bishop_mobility, lance_mobility;
	CArray<int,2> king8_empty_opening, king8_defense_opening,
	  king8_empty_ending, king8_defense_ending, 
	  kingx_blocked_opening, kingx_blocked_ending;
	CArray<int,2> king25_empty_opening_value, king25_empty_ending_value;
	int black_pawn_count;
	int black_major_count, black_gold_count;
	CArray<int, 2> non_pawn_stand_count;
	int black_attack_effect, black_attack_piece,
	  white_attack_effect, white_attack_piece;
	int black_defense_effect, black_defense_piece,
	  white_defense_effect, white_defense_piece;
	CArray<int,2> knight_advance; // opening, ending
	static const int ROUND_UP = 2;
	static int roundUp(int v)
	{
	  return v & (~(ROUND_UP-1)); 
	}
	int progressBonus() const;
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
	int openingValue() const 
	{
	  return (king_table_opening_value +
		  piece_stand_opening_value +
		  king25_empty_opening_value[0] + king25_empty_opening_value[1] +
		  pawn_opening +
		  ptypex_opening +
		  ptypey_opening +
		  pawn_empty_opening +
		  king8_empty_opening[0] + king8_defense_opening[0] +
		  king8_empty_opening[1] + king8_defense_opening[1] +
		  recalculated_opening_value);
	}
	int endgameValue() const 
	{
	  return (king_table_ending_value +
		  piece_stand_ending_value +
		  king25_empty_ending_value[0] + king25_empty_ending_value[1] +
		  pawn_ending +
		  ptypex_ending +
		  ptypey_ending +
		  pawn_empty_ending +
		  king8_empty_ending[0] + king8_defense_ending[0] +
		  king8_empty_ending[1] + king8_defense_ending[1] +
		  recalculated_progress_value);
	}
	void invalidateCache() { cache=INVALID; }
	int value() const
	{
	  if (cache==INVALID) 
	  {
#ifdef USE_TEST_PROGRESS
	    cache = roundUp(progressIndependentValue() * TestProgress::maxProgress() +
			 openingValue() * (TestProgress::maxProgress() - progress.progress()) + 
			 endgameValue() * progress.progress());
#else
	    cache = roundUp(progressIndependentValue() * 16 +
			 openingValue() * (16 - progress.progress16().value()) + 
			 endgameValue() * progress.progress16().value());
#endif
	  }
	  return cache;
	}
	int expect(const NumEffectState &state, Move move) const;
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
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_TESTEVAL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
