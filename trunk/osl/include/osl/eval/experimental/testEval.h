/* testEval.h
 */

#ifndef EVAL_EXPERIMENTAL_TESTAVL_H
#define EVAL_EXPERIMENTAL_TESTAVL_H

#include "osl/state/numEffectState.h"
#include "osl/progress/progress32.h"
#include "osl/progress/effect5x3.h"
#include "osl/effect_util/pin.h"
#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/pieceEval.h"
#include "osl/eval/experimental/pin.h"
#include "osl/eval/experimental/pieceStand.h"
#include "osl/eval/experimental/mobility.h"
#include "osl/eval/experimental/kingTable.h"
#include "osl/eval/experimental/piecePair.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class TestEval
      {
      private:
	static bool initialized_flag;
	static Weights piece_pair_weights;
	osl::progress::Effect5x3 progress;
	PieceEval piece;
	Pin pin;
	PieceStand stand;
	RookMobility rook_mobility;
	BishopMobility bishop_mobility;
	LanceMobility lance_mobility;
	KingPieceRelative king_table;
	PiecePair piece_pair;
	CArray<PieceMask, 2> pin_mask;
	int eval_value, recalculated_value, king_table_value, piece_pair_value;
	static const int ROUND_UP = 2;
	static int roundUp(int v)
	{
	  return v & (~(ROUND_UP-1)); 
	}
      public:
	TestEval(const NumEffectState &state);
	void changeTurn() { }
	static bool initialized()
	{
	  return initialized_flag;
	}
	static bool setUp(const char *filename);
	static bool setUp();
	int value() const
	{
	  return roundUp(eval_value + recalculated_value + king_table_value
			 + piece_pair_value);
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
	  return 57984; // same as PieceEval
	}
	static int captureValue(PtypeO ptypeO) {
	  assert(isValidPtypeO(ptypeO));
	  return roundUp(-PieceEval::value(ptypeO) +
			 PieceEval::value(newPtypeO(alt(getOwner(ptypeO)), unpromote(getPtype(ptypeO)))));
	}
	static int seeScale() { return 1; }
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_TESTAVL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
