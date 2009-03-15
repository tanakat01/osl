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
#include "osl/container/tripleInt.h"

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

      class PieceStand
      {
	static CArray<TripleInt, osl::Piece::SIZE> table;
      public:
	enum { DIM = osl::Piece::SIZE };
	PieceStand() { };
	static void setUp(const Weights &weights,int stage);
	static TripleInt eval(const NumEffectState &state);
	template<Player P>
	static TripleInt evalWithUpdate(const NumEffectState &state,
				  Move moved, TripleInt last_value)
	{
	  assert(moved.player()==P);
	  osl::Ptype captured = moved.capturePtype();
	  if (moved.isDrop())
	  {
	    const int count =
	      state.countPiecesOnStand(P, moved.ptype()) + 1;
	    const TripleInt value =
	      table[Ptype_Table.getIndexMin(moved.ptype()) + count - 1];
	    if(P==BLACK) 
	    	    return last_value - value;
	    else
	    	    return last_value + value;
	  }
	  else if (captured != PTYPE_EMPTY)
	  {
	    Ptype ptype = unpromote(captured);
	    const int count = state.countPiecesOnStand(P, ptype);
	    const TripleInt value = table[(Ptype_Table.getIndexMin(ptype) + count - 1)];
	    if(P==BLACK)
	      return last_value + value;
	    else
	      return last_value - value;
	  }
	  else
	    return last_value;
	}
      };


      class NonPawnPieceStand
      {
	static CArray<TripleInt, 21> table;
      public:
	enum { DIM = 21 };
	NonPawnPieceStand() { };
	static void setUp(const Weights &weights,int stage);
	static TripleInt eval(int black_count, int white_count);
      };

      class NonPawnPieceStandCombination
      {
	friend class CanCheckNonPawnPieceStandCombination;
      public:
	enum { ONE_DIM = 5625, DIM = ONE_DIM * EvalStages};
	NonPawnPieceStandCombination() { };
	static void setUp(const Weights &weights);
	static TripleInt eval(const NumEffectState &state,
				   const CArray<bool, 2> &can_check);
	static TripleInt evalWithUpdate(
	  const NumEffectState &state,
	  Move moved, const TripleInt &last_value,
	  const CArray<bool, 2> &could_check,
	  const CArray<bool, 2> &can_check);
      private:
	static int index(int rook, int bishop, int gold, int silver,
		  int knight, int lance)
	{
	  return lance +
	    5 * (knight + 5 * (silver + 5 * (gold + 5 * (3 * bishop + rook))));
	}
	static CArray<TripleInt, 5625> table;
	static CArray<TripleInt, 5625> check_table;
      };

      class NonPawnPieceStandTurn
      {
      public:
	enum { ONE_DIM = 44, DIM = ONE_DIM * EvalStages };
	NonPawnPieceStandTurn() { };
	static void setUp(const Weights &weights);
	static void eval(const NumEffectState &state, TripleIntPair& out);
	template<Player P>
	static void evalWithUpdateBang(
	  const NumEffectState &state,
	  Move moved, TripleIntPair &last_value_and_out);
      private:
	static CArray<TripleInt, 44> table;
	static int index(Player player, Player turn, Ptype ptype, int count)
	{
	  return Ptype_Table.getIndexMin(ptype) - 18 + count +
	    (turn == player ? 22 : 0);
	}
      };
      class PieceStandY
      {
      private:
	static CArray<TripleInt, 360> y_attack_table;
	static CArray<TripleInt, 360> y_defense_table;
	static CArray<TripleInt, 9*7*19> y_attack_table_sum;
	static CArray<TripleInt, 9*7*19> y_defense_table_sum;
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
	static void updateResult(NumEffectState const& state, TripleInt &result,int i, Ptype ptype, CArray<Position,2> const&kings);
      public:
	enum { ONE_DIM = osl::Piece::SIZE * 9, DIM = ONE_DIM * 2*EvalStages };
	static void setUp(const Weights &weights);
	static TripleInt eval(const NumEffectState &state);
	template<Player P>
	static TripleInt evalWithUpdate(
	  const NumEffectState &state, Move moved,
	  const TripleInt &last_value);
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
