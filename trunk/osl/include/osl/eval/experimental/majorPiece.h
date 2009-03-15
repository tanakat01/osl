/* majorPiece.h
 */

#ifndef EVAL_EXPERIMENTAL_MAJORPIECE_H
#define EVAL_EXPERIMENTAL_MAJORPIECE_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/midgame.h"
#include "osl/misc/carray.h"
#include "osl/misc/carray2d.h"
#include "osl/state/numEffectState.h"
#include "osl/container/tripleInt.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template <bool Opening, Ptype MajorBasic>
      class MajorY
      {
      private:
	static CArray<int, 18> table;
	static int index(Piece piece)
	{
	  return ((piece.owner() == BLACK) ? (piece.position().y() - 1) :
		  (9 - piece.position().y())) + (piece.isPromoted() ? 9 : 0);
	}
      public:
	enum { DIM = 18 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state)
	{
	  int value = 0;
	  for (int i = PtypeTraits<MajorBasic>::indexMin;
	       i < PtypeTraits<MajorBasic>::indexLimit;
	       ++i)
	  {
	    const Piece piece = state.getPieceOf(i);
	    if (piece.isOnBoard())
	    {
	      if (piece.owner() == BLACK)
		value += table[index(piece)];
	      else
		value -= table[index(piece)];
	    }
	  }
	  return value;
	}
      };

      class RookYOpening : public MajorY<true, ROOK>
      {
      };
      class RookYEnding : public MajorY<false, ROOK>
      {
      };
      class BishopYOpening : public MajorY<true, BISHOP>
      {
      };
      class BishopYEnding : public MajorY<false, BISHOP>
      {
      };

      template <bool Opening>
      class RookPawn
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      private:
	static int weight;
      };
      class RookPawnOpening : public RookPawn<true>
      {
      };
      class RookPawnEnding : public RookPawn<false>
      {
      };

      class RookPawnY
      {
	friend class RookPawnYX;
      public:
	enum { ONE_DIM = 180, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static TripleInt eval(const NumEffectState &state,
			      const CArray2d<int, 2, 9> &pawns);
      private:
	static int index(const Piece rook, const int pawn_y)
	{
	  const int rook_y =
	    (rook.owner() == BLACK ? rook.position().y() : 10 - rook.position().y());
	  return (rook_y - 1) * 10 + pawn_y + (rook.isPromoted() ? 90 : 0);
	}
	static int indexY(const Position king,
			  const Piece rook, int pawn_y)
	{
	  const int x_diff = std::abs(rook.position().x() - king.x());
	  const int rook_y =
	    (rook.owner() == BLACK ? rook.position().y() : 10 - rook.position().y());
	  return x_diff * 10 * 9 + (rook_y - 1) * 10 + pawn_y + (rook.isPromoted() ? 810 : 0);
	}
	static CArray<TripleInt, 180> table;
	static CArray<TripleInt, 1620> y_attack_table;
	static CArray<TripleInt, 1620> y_defense_table;
      };

      class RookPawnYX
      {
      public:
	enum { ONE_DIM = 1620, DIM = ONE_DIM * 2*EvalStages };
	static void setUp(const Weights &weights);
      };

      class AllMajor
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights,int stage);
	static TripleInt eval(int black_major_count)
	{
	  if (black_major_count == 4)
	    return weight;
	  else if (black_major_count == 0)
	    return -weight;

	  return TripleInt();
	}
      private:
	static TripleInt weight;
      };

      template <bool Opening>
      class MajorGoldSilverAttacked
      {
      public:
	enum { DIM = 32 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int index(const NumEffectState &state, Piece piece);
	template <Ptype PTYPE>
	static int evalOne(const NumEffectState &state);
      private:
	static CArray<int, 32> table;
      };

      class MajorGoldSilverAttackedOpening : public MajorGoldSilverAttacked<true>
      {
      };
      class MajorGoldSilverAttackedEnding : public MajorGoldSilverAttacked<false>
      {
      };

      class RookEffectBase
      {
	friend class RookEffectPiece;
      public:
	enum { ONE_DIM = 612, DIM = ONE_DIM * 2 };
	static TripleInt eval(const NumEffectState &state);
      protected:
	template <Player Owner>
	static void evalOne(const NumEffectState &state,
			    const Piece rook,
			    const Offset dir,
			    Position alt_king, Position self_king,
			    int dy,
			    TripleInt &result);
	static int index(Player p, Position pos, Position king,
			 bool horizontal, bool is_promoted)
	{
	  const int y_diff = (p == BLACK ? king.y() - pos.y() : pos.y() - king.y());
	  const int x_diff = std::abs(king.x() - pos.x());
	  return y_diff + 8 + x_diff * 17 + (horizontal ? 153 : 0) +
	    (is_promoted ? 306 : 0);
	}
	template <Player P>
	static int indexPieceRelative(Position pos, Position king,
				      PtypeO ptypeO,
				      bool horizontal, bool promoted)
	{
	  const int y_diff = (P == BLACK ? king.y() - pos.y() : pos.y() - king.y());
	  const int x_diff = std::abs(king.x() - pos.x());
	  if (P == WHITE)
	  {
	    ptypeO = newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO));
	  }
	  return y_diff + 8 + x_diff * 17 + (ptypeO - PTYPEO_MIN) * 17 * 9 +
	    (horizontal ? 4896 : 0) + (promoted ? 9792 : 0);
	}
	static CArray<TripleInt, 612> attack_table;
	static CArray<TripleInt, 612> defense_table;
	static CArray<TripleInt, 32> piece_table;
	static CArray<TripleInt, 19584> piece_attack_table;
	static CArray<TripleInt, 19584> piece_defense_table;
      };
      class RookEffect : public RookEffectBase
      {
      public:
	static void setUp(const Weights &weights,int stage);
      };

      class RookEffectPiece
      {
      public:
	enum { DIM = 32 * EvalStages };
	static void setUp(const Weights &weights);
      };
      class RookEffectPieceKingRelative : RookEffectBase
      {
      public:
	enum { ONE_DIM = 19584, DIM = ONE_DIM * 2*EvalStages };
	static void setUp(const Weights & weights);
      };

      class RookPromoteDefense : public RookEffectBase
      {
      public:
	enum { ONE_DIM = 256, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static TripleInt eval(const NumEffectState &state);
      private:
	static CArray<TripleInt, 256> promote_defense_table;
      };

      class BishopEffectBase
      {
	friend class BishopEffectPiece;
      public:
	enum { ONE_DIM = 612, DIM = ONE_DIM * 2 };
	static TripleInt eval(const NumEffectState &state);
      protected:
	template <Player Owner>
	static void evalOne(const NumEffectState &state,
			    const Piece bishop,
			    const Offset dir,
			    Position alt_king, Position self_king, bool urdl,
			    TripleInt &result);
	static int index(Player p, Position pos, Position king,
			 bool ur, bool promoted)
	{
	  const int y_diff = (p == BLACK ? king.y() - pos.y() : pos.y() - king.y());
	  const int x_diff = std::abs(king.x() - pos.x());
	  if (p == WHITE)
	    ur = !ur;
	  if (pos.x() > king.x() || (p == WHITE && pos.x() == king.x()))
	    ur = !ur;
	  return y_diff + 8 + x_diff * 17 + (ur ? 153 : 0) + (promoted ? 306 : 0);
	}
	template <Player P>
	static int indexPieceRelative(Position pos, Position king,
				      PtypeO ptypeO,
				      bool horizontal, bool promoted)
	{
	  const int y_diff = (P == BLACK ? king.y() - pos.y() : pos.y() - king.y());
	  const int x_diff = std::abs(king.x() - pos.x());
	  if (P == WHITE)
	    horizontal = !horizontal;
	  if (pos.x() > king.x() || (P == WHITE && pos.x() == king.x()))
	    horizontal = !horizontal;
	  if (P == WHITE)
	  {
	    ptypeO = newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO));
	  }
	  return y_diff + 8 + x_diff * 17 + (ptypeO - PTYPEO_MIN) * 17 * 9 +
	    (horizontal ? 4896 : 0) + (promoted ? 9792 : 0);
	}
	static CArray<TripleInt, 612> attack_table;
	static CArray<TripleInt, 612> defense_table;
	static CArray<TripleInt, 32> piece_table;
	static CArray<TripleInt, 19584> piece_attack_table;
	static CArray<TripleInt, 19584> piece_defense_table;
      };
      class BishopEffect : public BishopEffectBase
      {
      public:
	static void setUp(const Weights &weights,int stage);
      };
      class BishopEffectPiece
      {
      public:
	enum { DIM = 32*EvalStages };
	static void setUp(const Weights &weights);
      };

      class BishopEffectPieceKingRelative : BishopEffectBase
      {
      public:
	enum { ONE_DIM = 19584, DIM = ONE_DIM * 2*EvalStages };
	static void setUp(const Weights & weights);
      };

      class BishopHead
      {
	friend class BishopHeadKingRelative;
      public:
	enum { ONE_DIM = 32, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static TripleInt eval(const NumEffectState &state);
      private:
	static int index(Player player, PtypeO ptypeO)
	{
	  if (player == WHITE && isPiece(ptypeO))
	  {
	    ptypeO = newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO));
	  }
	  return ptypeOIndex(ptypeO);
	}
	static int indexK(Player player, PtypeO ptypeO, int x_diff, int y_diff)
	{
	  if (player == WHITE && isPiece(ptypeO))
	  {
	    ptypeO = newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO));
	  }
	  if (player == WHITE)
	  {
	    y_diff = -y_diff;
	  }
	  return (ptypeOIndex(ptypeO) * 9 + x_diff) * 17 + y_diff + 8;
	}
	static CArray<TripleInt, 32> table;
	static CArray<TripleInt, 4896> king_table;
      };

      class BishopHeadKingRelative
      {
      public:
	enum { ONE_DIM = 4896, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };
      class KingRookBishop
      {
      public:
	enum { ONE_DIM = 374544, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static TripleInt eval(const NumEffectState &state);
      private:
	static CArray<TripleInt, 374544> table;
	template <Player King>
	static int index(const Position king, const Piece rook, const Piece bishop)
	{
	  const int rook_x = std::abs(king.x() - rook.position().x());
	  const int bishop_x = std::abs(king.x() - bishop.position().x());
	  const int rook_y = (King == BLACK ? rook.position().y() - king.y() : king.y() - rook.position().y());
	  const int bishop_y = (King == BLACK ? bishop.position().y() - king.y() : king.y() - bishop.position().y());
	  return bishop_y + 8 + 17 * (bishop_x + 9 * (rook_y + 8 + 17 * (rook_x + 9 * (bishop.owner() == King ? 1 : 0 + 2 * (rook.owner() == King ? 1 : 0 + 2 * (2 * (bishop.isPromoted() ? 1 : 0) + (rook.isPromoted() ? 1 : 0)))))));
	}
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_MAJORPIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
