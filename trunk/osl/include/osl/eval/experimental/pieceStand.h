/* pieceStand.h
 */

#ifndef EVAL_EXPERIMENTAL_PIECESTAND_H
#define EVAL_EXPERIMENTAL_PIECESTAND_H

#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/experimental/weights.h"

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
      template <bool Opening>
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

      class PieceStandOpening : public PieceStand<true>
      {
      };
      class PieceStandEnding : public PieceStand<false>
      {
      };

      template <bool Opening>
      class NonPawnPieceStand
      {
	static CArray<int, 21> table;
      public:
	enum { DIM = 21 };
	NonPawnPieceStand() { };
	static void setUp(const Weights &weights);
	static int eval(int black_count, int white_count);
      };

      class NonPawnPieceStandOpening : public NonPawnPieceStand<true>
      {
      };
      class NonPawnPieceStandEnding : public NonPawnPieceStand<false>
      {
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIECESTAND_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
