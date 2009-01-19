/* pieceStand.h
 */

#ifndef EVAL_EXPERIMENTAL_PIECESTAND_H
#define EVAL_EXPERIMENTAL_PIECESTAND_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/minorPiece.h"
#include "osl/eval/experimental/evalStagePair.h"
#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/checkmate/king8Info.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class SimplePieceStand
      {
	static CArray<int, PTYPE_SIZE> table;
      public:
	enum { DIM = 7 };
	SimplePieceStand() { };
	static void setUp(const Weights &weights);
	int eval(const NumEffectState &state) const;
	int evalWithUpdate(const NumEffectState &state,
			   Move moved, int last_value) const;
      };
      template <int Stage>
      class PieceStand
      {
	static CArray<int, osl::Piece::SIZE> table;
      public:
	enum { DIM = osl::Piece::SIZE };
	PieceStand() { };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state,
				  Move moved, int last_value)
	{
	  osl::Ptype captured = moved.capturePtype();
	  if (moved.isDrop())
	  {
	    const int count =
	      state.countPiecesOnStand(moved.player(), moved.ptype()) + 1;
	    const int value =
	      table[Ptype_Table.getIndexMin(moved.ptype()) + count - 1];
	    return last_value - (moved.player() == BLACK ? value : -value);
	  }
	  else if (captured != PTYPE_EMPTY)
	  {
	    Ptype ptype = unpromote(captured);
	    const int count = state.countPiecesOnStand(moved.player(), ptype);
	    const int value = table[(Ptype_Table.getIndexMin(ptype) + count - 1)];
	    return last_value + (moved.player() == BLACK ? value : -value);
	  }
	  else
	    return last_value;
	}
      };

      class PieceStandOpening : public PieceStand<0>
      {
      };
      class PieceStandMidgame : public PieceStand<1>
      {
      };
      class PieceStandEnding : public PieceStand<2>
      {
      };

      template <int Stage>
      class NonPawnPieceStand
      {
	static CArray<int, 21> table;
      public:
	enum { DIM = 21 };
	NonPawnPieceStand() { };
	static void setUp(const Weights &weights);
	static int eval(int black_count, int white_count);
      };

      class NonPawnPieceStandOpening : public NonPawnPieceStand<0>
      {
      };
      class NonPawnPieceStandMidgame : public NonPawnPieceStand<1>
      {
      };
      class NonPawnPieceStandEnding : public NonPawnPieceStand<2>
      {
      };

      class NonPawnPieceStandCombination
      {
	friend class CanCheckNonPawnPieceStandCombination;
      public:
	enum { ONE_DIM = 5625, DIM = ONE_DIM * EvalStages};
	NonPawnPieceStandCombination() { };
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state,
				   const CArray<bool, 2> &can_check);
	static CArray<int, EvalStages> evalWithUpdate(
	  const NumEffectState &state,
	  Move moved, const CArray<int, EvalStages> &last_value,
	  const CArray<bool, 2> &could_check,
	  const CArray<bool, 2> &can_check);
      private:
	static int index(int rook, int bishop, int gold, int silver,
		  int knight, int lance)
	{
	  return lance +
	    5 * (knight + 5 * (silver + 5 * (gold + 5 * (3 * bishop + rook))));
	}
	static CArray<CArray<int, 5625>, NStages> table;
	static CArray<CArray<int, 5625>, NStages> check_table;
      };

      class NonPawnPieceStandTurn
      {
      public:
	enum { ONE_DIM = 44, DIM = ONE_DIM * EvalStages };
	NonPawnPieceStandTurn() { };
	static void setUp(const Weights &weights);
	static void eval(const NumEffectState &state, PairEvalStage& out);
	static void evalWithUpdateBang(
	  const NumEffectState &state,
	  Move moved, PairEvalStage &last_value_and_out);
      private:
	static CArray<CArray<int, 44>, NStages> table;
	static int index(Player player, Player turn, Ptype ptype, int count)
	{
	  return Ptype_Table.getIndexMin(ptype) - 18 + count +
	    (turn == player ? 22 : 0);
	}
      };
      class PieceStandY
      {
      private:
	static CArray<CArray<int, 360>,NStages> y_attack_table;
	static CArray<CArray<int, 360>,NStages> y_defense_table;
	static CArray<CArray<int, 9*7*19>,NStages> y_attack_table_sum;
	static CArray<CArray<int, 9*7*19>,NStages> y_defense_table_sum;
	static int index(Ptype ptype, Player player, Position king, int count)
	{
	  const int king_y = (player == BLACK ? king.y() : 10 - king.y());
	  return (king_y - 1) * 40 + Ptype_Table.getIndexMin(ptype) + count;
	}
	static int index(int i, Player player, Position king, int count)
	{
	  const int king_y = (player == BLACK ? king.y() : 10 - king.y());
	  return (king_y - 1) * 7*19 + i*19 + count;
	}
	static void updateResult(NumEffectState const& state, CArray<int, EvalStages> &result,int i, Ptype ptype, CArray<Position,2> const&kings);
      public:
	enum { ONE_DIM = osl::Piece::SIZE * 9, DIM = ONE_DIM * 2*EvalStages };
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static CArray<int, EvalStages> evalWithUpdate(
	  const NumEffectState &state, Move moved,
	  const CArray<int, EvalStages> &last_value);
      };

      class CanCheckNonPawnPieceStandCombination
      {
      public:
	enum { ONE_DIM = 5625, DIM = ONE_DIM * EvalStages};
	static void setUp(const Weights &weights);
	template <Player Defense>
	static bool canCheck(const NumEffectState &state)
	{
	  const King8Info king = state.king8Info(Defense);
	  return (king.dropCandidate() != 0 ||
		  king.moveCandidate() != 0 ||
		  KnightCheck::canCheck<Defense>(state));
	}
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIECESTAND_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
