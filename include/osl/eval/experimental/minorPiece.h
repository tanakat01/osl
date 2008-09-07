/* testEval.h
 */

#ifndef EVAL_EXPERIMENTAL_MINORPIECE_H
#define EVAL_EXPERIMENTAL_MINORPIECE_H

#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/experimental/weights.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template <bool Opening>
      class PawnDrop
      {
      public:
	enum { DIM = 9 * 2, ONE_DIM = 9 };
      private:
	static CArray<int, 9> attack_table;
	static CArray<int, 9> defense_table;
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state, Move moved,
				  int last_value);
      };

      class PawnDropOpening : public PawnDrop<true>
      {
      };
      class PawnDropEnding : public PawnDrop<false>
      {
      };

      template <bool Opening>
      class NoPawnOnStand
      {
      public:
	enum { DIM = 1 };
      private:
	static int weight;
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state, int black_pawn_count);
      };

      class NoPawnOnStandOpening : public NoPawnOnStand<true>
      {
      };
      class NoPawnOnStandEnding : public NoPawnOnStand<false>
      {
      };

      template <bool Opening>
      class PawnAdvance
      {
      public:
	enum { DIM = 9 };
      private:
	static CArray<int, 9> table;
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool cantAdvance(const NumEffectState &state, const Piece pawn)
	{
	  return cantAdvance(state, pawn.ptypeO(), pawn.position());
	}
	static bool cantAdvance(const NumEffectState &state,
				const PtypeO ptypeO, const Position position);
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state, Move moved,
				  int last_value);
      };

      class PawnAdvanceOpening : public PawnAdvance<true>
      {
      };
      class PawnAdvanceEnding : public PawnAdvance<false>
      {
      };

      template <bool Opening>
      class SilverRetreat
      {
      public:
	enum { DIM = 9 };
      private:
	static CArray<int, 9> table;
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool canRetreat(const NumEffectState &state,
			       const Piece silver);
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class SilverRetreatOpening : public SilverRetreat<true>
      {
      };
      class SilverRetreatEnding : public SilverRetreat<false>
      {
      };

      template <bool Opening>
      class GoldRetreat
      {
      public:
	enum { DIM = 9 };
      private:
	static CArray<int, 9> table;
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool canRetreat(const NumEffectState &state,
			       const Piece gold);
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class GoldRetreatOpening : public GoldRetreat<true>
      {
      };
      class GoldRetreatEnding : public GoldRetreat<false>
      {
      };

      template <bool Opening>
      class KnightAdvance
      {
      public:
	enum { DIM = 9 };
      private:
	static CArray<int, 9> table;
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool cantAdvance(const NumEffectState &state,
				const Piece knight);
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class KnightAdvanceOpening : public KnightAdvance<true>
      {
      };
      class KnightAdvanceEnding : public KnightAdvance<false>
      {
      };
      template <bool Opening>
      class AllGold
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
	static int eval(int black_major_count);
      private:
	static int weight;
      };

      class AllGoldOpening : public AllGold<true>
      {
      };
      class AllGoldEnding : public AllGold<false>
      {
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_MINORPIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
