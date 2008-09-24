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
				  int last_value)
	{
	  if (moved.ptype() == KING)
	  {
	    return eval(state);
	  }

	  const Position king_bw[2] = { state.getKingPosition<BLACK>(), state.getKingPosition<WHITE>() };
	  const Player player = moved.player();
	  const Position kings[2] = { king_bw[playerToIndex(player)], king_bw[playerToIndex(alt(player))] };
	  int diff = 0;
	  if (moved.oldPtype() == PAWN) 
	  {
	    if (moved.isDrop())
	    {
	      diff -= attack_table[std::abs(moved.to().x() - kings[0].x())];
	      diff -= defense_table[std::abs(moved.to().x() - kings[1].x())];
	    }
	    if (moved.isPromote())
	    {
	      diff += attack_table[std::abs(moved.to().x() - kings[0].x())];
	      diff += defense_table[std::abs(moved.to().x() - kings[1].x())];
	    }
	  }

	  Ptype captured = moved.capturePtype();
	  if (captured == PAWN)
	  {
	    diff -= attack_table[std::abs(moved.to().x() - kings[1].x())];
	    diff -= defense_table[std::abs(moved.to().x() - kings[0].x())];
	  }
	  return diff*playerToMul(moved.player()) + last_value;
	}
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
	static int eval(const NumEffectState &state, int black_pawn_count)
	{
	  if (black_pawn_count > 9 && !state.hasPieceOnStand<WHITE, PAWN>())
	    return -weight;
	  else if (black_pawn_count < 9 && !state.hasPieceOnStand<BLACK, PAWN>())
	    return weight;

	  return 0;
	}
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

      struct SilverRetreatBase
      {
	typedef CArray<int, 9> table_t;
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool canRetreat(const NumEffectState &state,
			       const Piece silver);
      };
      class SilverRetreatBoth;
      template <bool Opening>
      class SilverRetreat : public SilverRetreatBase
      {
      public:
	enum { DIM = 9 };
      private:
	friend class SilverRetreatBoth;
	static table_t table;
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
      struct SilverRetreatBoth : public SilverRetreatBase
      {
	static const CArray<int,2> eval(const NumEffectState &state);
      };

      struct GoldRetreatBase
      {
	enum { DIM = 9 };
	typedef CArray<int, 9> table_t;
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool canRetreat(const NumEffectState &state,
			       const Piece gold);
      };
      class GoldRetreatBoth;
      template <bool Opening>
      class GoldRetreat : public GoldRetreatBase
      {
	friend class GoldRetreatBoth;
	static table_t table;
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
      struct GoldRetreatBoth : public GoldRetreatBase
      {
	static const CArray<int,2> eval(const NumEffectState &state);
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
	static int eval(int black_major_count)
	{
	  if (black_major_count == 4)
	    return weight;
	  else if (black_major_count == 0)
	    return -weight;

	  return 0;
	}
      private:
	static int weight;
      };

      class AllGoldOpening : public AllGold<true>
      {
      };
      class AllGoldEnding : public AllGold<false>
      {
      };

      template <bool Opening>
      class PtypeY
      {
      public:
	enum { DIM = PTYPE_SIZE * 9 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state, Move moved,
				  int last_value);
      private:
	static CArray<int, 144> table;
	static int index(const Piece piece)
	{
	  return index(piece.owner(), piece.ptype(), piece.position());
	}
	static int index(const Player player, const Ptype ptype, const Position pos)
	{
	  const int y = (player == BLACK ? pos.y() : 10 - pos.y()) - 1;
	  return ptype * 9 + y;
	}
      };

      class PtypeYOpening : public PtypeY<true>
      {
      };
      class PtypeYEnding : public PtypeY<false>
      {
      };

      template <bool Opening>
      class PtypeX
      {
      public:
	enum { DIM = PTYPE_SIZE * 5 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state, Move moved,
				  int last_value);
      private:
	static CArray<int, 80> table;
	static int index(const Piece piece)
	{
	  return index(piece.owner(), piece.ptype(), piece.position());
	}
	static int index(const Player, const Ptype ptype, const Position pos)
	{
	  const int x = (pos.x() > 5 ? 10 - pos.x() : pos.x()) - 1;
	  return ptype * 5 + x;
	}
      };

      class PtypeXOpening : public PtypeX<true>
      {
      };
      class PtypeXEnding : public PtypeX<false>
      {
      };

      template <bool Opening>
      class PawnAndEmptyAndPiece
      {
      public:
	enum { DIM = PTYPEO_SIZE };
      private:
	static CArray<int, PTYPEO_SIZE> table;
	static int index(const NumEffectState &state,
			 const Piece pawn,
			 const Piece target)
	{
	  return index(state, pawn.ptypeO(), target.ptypeO());
	}
	static int index(const NumEffectState &state,
			 const PtypeO pawn,
			 const PtypeO target);
	static int pawnBonusFrom(const NumEffectState &state,
				 const Player player,
				 const Move move);
	static int pawnBonusCapture(const NumEffectState &state,
				    const Player player,
				    const Move move);
	static int pawnBonusTo(const NumEffectState &state,
			       const Player player,
			       const Move move);
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &state, Move moved,
				  int last_value);
      };
      class PawnAndEmptyAndPieceOpening : public PawnAndEmptyAndPiece<true>
      {
      };
      class PawnAndEmptyAndPieceEnding : public PawnAndEmptyAndPiece<false>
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
