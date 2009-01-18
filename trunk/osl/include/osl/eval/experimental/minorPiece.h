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
      class PawnDropOpening
      {
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };
      class PawnDropEnding
      {
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };

      class PawnDropYOpening
      {
      public:
	enum { ONE_DIM = 81, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };
      class PawnDropYEnding
      {
      public:
	enum { ONE_DIM = 81, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };

      class PawnDropBoth
      {
	friend class PawnDropOpening;
	friend class PawnDropEnding;
	friend class PawnDropYOpening;
	friend class PawnDropYEnding;
	friend class PawnDropX;
	friend class PawnDropPawnStand;
	friend class PawnDropPawnStandX;
	friend class PawnDropPawnStandY;
      private:
	static CArray<int, 9> attack_opening_table, attack_ending_table;
	static CArray<int, 9> defense_opening_table, defense_ending_table;
	static CArray<int, 81> attack_y_opening_table, attack_y_ending_table;
	static CArray<int, 81> defense_y_opening_table, defense_y_ending_table;
	static CArray<int, 90> opening_x_table, ending_x_table;
	static CArray<int, 18> opening_stand_table, ending_stand_table;
	static CArray<int, 90> opening_x_stand_table, ending_x_stand_table;
	static CArray<int, 162> opening_y_stand_table, ending_y_stand_table;
	static int indexY(const Piece king, int x)
	{
	  const int king_y = (king.owner() == BLACK ?
			      king.position().y() : 10 - king.position().y());
	  return std::abs(x - king.position().x()) * 9 + king_y - 1;
	}
	static int index(const Position king, int x)
	{
	  return std::abs(x - king.x());
	}
	template <bool Attack>
	static int indexX(const Piece king, int x)
	{
	  const int king_x = king.position().x();
	  const int target_x = (king_x > 5 ? 10 - king_x : king_x);
	  if (king_x >= 6 || (king.owner() == WHITE && king_x == 5))
	    x = 10 - x;
	  return (x - 1) * 5 + target_x - 1 + (Attack ? 0 : 45);
	}
      public:
	static CArray<int, 2> eval(const NumEffectState &state);
 	static CArray<int, 2> evalWithUpdate(const NumEffectState &state,
 					     Move moved,
 					     const CArray<int, 2> &last_value)
	{
	  Ptype captured = moved.capturePtype();
	  if (moved.ptype() == KING ||
	      (moved.isDrop() && moved.ptype() == PAWN &&
	       !state.hasPieceOnStand<PAWN>(moved.player())) ||
	      (captured != PTYPE_EMPTY &&
	       unpromote(captured) == PAWN &&
	       state.countPiecesOnStand<PAWN>(moved.player()) == 1))
	  {
	    return eval(state);
	  }

	  CArray<int, 2> result = last_value;
	  const Position king_bw[2] = { state.getKingPosition<BLACK>(), state.getKingPosition<WHITE>() };
	  const Player player = moved.player();
	  const Position kings[2] = { king_bw[playerToIndex(player)], king_bw[playerToIndex(alt(player))] };
	  const Piece king_piece[2] = { state.getKingPiece(player),
					state.getKingPiece(alt(player)) };
	  if (moved.oldPtype() == PAWN) 
	  {
	    if (moved.isDrop())
	    {
	      const int attack_index = index(kings[1], moved.to().x());
	      const int defense_index = index(kings[0], moved.to().x());
	      const int attack_index_y = indexY(king_piece[1], moved.to().x());
	      const int defense_index_y = indexY(king_piece[0], moved.to().x());
	      const int attack_index_x =
		indexX<true>(king_piece[1], moved.to().x());
	      const int defense_index_x =
		indexX<false>(king_piece[0], moved.to().x());

	      if (moved.player() == BLACK)
	      {
		result[0] -= (attack_opening_table[attack_index] +
			      defense_opening_table[defense_index] +
			      attack_y_opening_table[attack_index_y] +
			      defense_y_opening_table[defense_index_y] +
			      opening_x_table[attack_index_x] +
			      opening_x_table[defense_index_x]);
		result[1] -= (attack_ending_table[attack_index] +
			      defense_ending_table[defense_index] +
			      attack_y_ending_table[attack_index_y] +
			      defense_y_ending_table[defense_index_y] +
			      ending_x_table[attack_index_x] +
			      ending_x_table[defense_index_x]);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] -= (opening_stand_table[attack_index] +
				opening_stand_table[defense_index + 9] +
				opening_y_stand_table[attack_index_y] +
				opening_y_stand_table[defense_index_y + 81] +
				opening_x_stand_table[attack_index_x] +
				opening_x_stand_table[defense_index_x]);
		  result[1] -= (ending_stand_table[attack_index] +
				ending_stand_table[defense_index + 9] +
				ending_y_stand_table[attack_index_y] +
				ending_y_stand_table[defense_index_y + 81] +
				ending_x_stand_table[attack_index_x] +
				ending_x_stand_table[defense_index_x]);
		}
	      }
	      else
	      {
		result[0] += (attack_opening_table[attack_index] +
			      defense_opening_table[defense_index] +
			      attack_y_opening_table[attack_index_y] +
			      defense_y_opening_table[defense_index_y] +
			      opening_x_table[attack_index_x] +
			      opening_x_table[defense_index_x]);
		result[1] += (attack_ending_table[attack_index] +
			      defense_ending_table[defense_index] +
			      attack_y_ending_table[attack_index_y] +
			      defense_y_ending_table[defense_index_y] +
			      ending_x_table[attack_index_x] +
			      ending_x_table[defense_index_x]);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] += (opening_stand_table[attack_index] +
				opening_stand_table[defense_index + 9] +
				opening_y_stand_table[attack_index_y] +
				opening_y_stand_table[defense_index_y + 81] +
				opening_x_stand_table[attack_index_x] +
				opening_x_stand_table[defense_index_x]);
		  result[1] += (ending_stand_table[attack_index] +
				ending_stand_table[defense_index + 9] +
				ending_y_stand_table[attack_index_y] +
				ending_y_stand_table[defense_index_y + 81] +
				ending_x_stand_table[attack_index_x] +
				ending_x_stand_table[defense_index_x]);
		}
	      }
	    }
	    if (moved.isPromote())
	    {
	      const int attack_index = index(kings[1], moved.to().x());
	      const int defense_index = index(kings[0], moved.to().x());
	      const int attack_index_y = indexY(king_piece[1], moved.to().x());
	      const int defense_index_y = indexY(king_piece[0], moved.to().x());
	      const int attack_index_x =
		indexX<true>(king_piece[1], moved.to().x());
	      const int defense_index_x =
		indexX<false>(king_piece[0], moved.to().x());
	      if (moved.player() == BLACK)
	      {
		result[0] += (attack_opening_table[attack_index] +
			      defense_opening_table[defense_index] +
			      attack_y_opening_table[attack_index_y] +
			      defense_y_opening_table[defense_index_y] +
			      opening_x_table[attack_index_x] +
			      opening_x_table[defense_index_x]);
		result[1] += (attack_ending_table[attack_index] +
			      defense_ending_table[defense_index] +
			      attack_y_ending_table[attack_index_y] +
			      defense_y_ending_table[defense_index_y] +
			      ending_x_table[attack_index_x] +
			      ending_x_table[defense_index_x]);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] += (opening_stand_table[attack_index] +
				opening_stand_table[defense_index + 9] +
				opening_y_stand_table[attack_index_y] +
				opening_y_stand_table[defense_index_y + 81] +
				opening_x_stand_table[attack_index_x] +
				opening_x_stand_table[defense_index_x]);
		  result[1] += (ending_stand_table[attack_index] +
				ending_stand_table[defense_index + 9] +
				ending_y_stand_table[attack_index_y] +
				ending_y_stand_table[defense_index_y + 81] +
				ending_x_stand_table[attack_index_x] +
				ending_x_stand_table[defense_index_x]);
		}
	      }
	      else
	      {
		result[0] -= (attack_opening_table[attack_index] +
			      defense_opening_table[defense_index] +
			      attack_y_opening_table[attack_index_y] +
			      defense_y_opening_table[defense_index_y] +
			      opening_x_table[attack_index_x] +
			      opening_x_table[defense_index_x]);
		result[1] -= (attack_ending_table[attack_index] +
			      defense_ending_table[defense_index] +
			      attack_y_ending_table[attack_index_y] +
			      defense_y_ending_table[defense_index_y] +
			      ending_x_table[attack_index_x] +
			      ending_x_table[defense_index_x]);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] -= (opening_stand_table[attack_index] +
				opening_stand_table[defense_index + 9] +
				opening_y_stand_table[attack_index_y] +
				opening_y_stand_table[defense_index_y + 81] +
				opening_x_stand_table[attack_index_x] +
				opening_x_stand_table[defense_index_x]);
		  result[1] -= (ending_stand_table[attack_index] +
				ending_stand_table[defense_index + 9] +
				ending_y_stand_table[attack_index_y] +
				ending_y_stand_table[defense_index_y + 81] +
				ending_x_stand_table[attack_index_x] +
				ending_x_stand_table[defense_index_x]);
		}
	      }
	    }
	  }

	  if (captured == PAWN)
	  {
	    const int attack_index = index(kings[0], moved.to().x());
	    const int defense_index = index(kings[1], moved.to().x());
	    const int attack_index_y = indexY(king_piece[0], moved.to().x());
	    const int defense_index_y = indexY(king_piece[1], moved.to().x());
	    const int attack_index_x =
	      indexX<true>(king_piece[0], moved.to().x());
	    const int defense_index_x =
	      indexX<false>(king_piece[1], moved.to().x());
	    if (moved.player() == BLACK)
	    {
	      result[0] -= (attack_opening_table[attack_index] +
			    defense_opening_table[defense_index] +
			    attack_y_opening_table[attack_index_y] +
			    defense_y_opening_table[defense_index_y] +
			    opening_x_table[attack_index_x] +
			    opening_x_table[defense_index_x]);
	      result[1] -= (attack_ending_table[attack_index] +
			    defense_ending_table[defense_index] +
			    attack_y_ending_table[attack_index_y] +
			    defense_y_ending_table[defense_index_y] +
			    ending_x_table[attack_index_x] +
			    ending_x_table[defense_index_x]);
	      if (state.hasPieceOnStand<PAWN>(alt(moved.player())))
	      {
		result[0] -= (opening_stand_table[attack_index] +
			      opening_stand_table[defense_index + 9] +
			      opening_y_stand_table[attack_index_y] +
			      opening_y_stand_table[defense_index_y + 81] +
			      opening_x_stand_table[attack_index_x] +
			      opening_x_stand_table[defense_index_x]);
		result[1] -= (ending_stand_table[attack_index] +
			      ending_stand_table[defense_index + 9] +
			      ending_y_stand_table[attack_index_y] +
			      ending_y_stand_table[defense_index_y + 81] +
			      ending_x_stand_table[attack_index_x] +
			      ending_x_stand_table[defense_index_x]);
	      }
	    }
	    else
	    {
	      result[0] += (attack_opening_table[attack_index] +
			    defense_opening_table[defense_index] +
			    attack_y_opening_table[attack_index_y] +
			    defense_y_opening_table[defense_index_y] +
			    opening_x_table[attack_index_x] +
			    opening_x_table[defense_index_x]);
	      result[1] += (attack_ending_table[attack_index] +
			    defense_ending_table[defense_index] +
			    attack_y_ending_table[attack_index_y] +
			    defense_y_ending_table[defense_index_y] +
			    ending_x_table[attack_index_x] +
			    ending_x_table[defense_index_x]);
	      if (state.hasPieceOnStand<PAWN>(alt(moved.player())))
	      {
		result[0] += (opening_stand_table[attack_index] +
			      opening_stand_table[defense_index + 9] +
			      opening_y_stand_table[attack_index_y] +
			      opening_y_stand_table[defense_index_y + 81] +
			      opening_x_stand_table[attack_index_x] +
			      opening_x_stand_table[defense_index_x]);
		result[1] += (ending_stand_table[attack_index] +
			      ending_stand_table[defense_index + 9] +
			      ending_y_stand_table[attack_index_y] +
			      ending_y_stand_table[defense_index_y + 81] +
			      ending_x_stand_table[attack_index_x] +
			      ending_x_stand_table[defense_index_x]);
	      }
	    }
	  }
	  return result;
	}
      };

      class PawnDropX
      {
      public:
	enum { ONE_DIM = 90, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };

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
      class PawnDropPawnStand
      {
      public:
	enum { ONE_DIM = 18, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
      };
      class PawnDropPawnStandX
      {
      public:
	enum { ONE_DIM = 90, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
      };
      class PawnDropPawnStandY
      {
      public:
	enum { ONE_DIM = 162, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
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
	  if (black_pawn_count > 9 && !state.hasPieceOnStand<PAWN>(WHITE))
	    return -weight;
	  else if (black_pawn_count < 9 && !state.hasPieceOnStand<PAWN>(BLACK))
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
	enum
	{
	  DIM_BASE = PTYPEO_SIZE,
	  DIM_Y = PTYPEO_SIZE * 9,
	  DIM = DIM_BASE + DIM_Y,
	};
      private:
	static CArray<int, PTYPEO_SIZE> table;
	static CArray<int, PTYPEO_SIZE*9> y_table;
	static int index(const NumEffectState &state,
			 const Piece pawn,
			 const Piece target)
	{
	  return index(state, pawn.owner(), target.ptypeO());
	}
	static int index(const NumEffectState &state,
			 const Player owner,
			 const PtypeO target)
	{
	  if (target == PTYPEO_EMPTY || owner == BLACK)
	    return osl::ptypeOIndex(target);
	  return osl::ptypeOIndex(NEW_PTYPEO(alt(getOwner(target)), getPtype(target)));
	}
	static int indexY(const NumEffectState &state,
			  const Piece pawn,
			  const Piece target)
	{
	  return indexY(state, pawn.owner(), target.ptypeO(), pawn.position());
	}
	static int indexY(const NumEffectState &state,
			  const Player owner,
			  const PtypeO target,
			  const Position position)
	{
	  const int y = (owner == BLACK ? position.y() :
			 10 - position.y());
	  return index(state, owner, target) * 9 + y - 1;
	}
	static int value(const NumEffectState &state,
			 const Piece pawn,
			 const Piece target)
	{
	  return value(state, pawn.owner(), target.ptypeO(), pawn.position());
	}
	static int value(const NumEffectState &state,
			 const Player player,
			 const PtypeO target,
			 const Position position)
	{
	  return table[index(state, player, target)] +
	    y_table[indexY(state, player, target, position)];
	}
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

      class KnightCheck
      {
	friend class KnightCheckOpening;
	friend class KnightCheckEnding;
	friend class KnightCheckY;
      public:
	enum { ONE_DIM = 1, DIM = 2};
	static CArray<int, 2> eval(const NumEffectState &state);
	template <Player Defense>
	static bool canCheck(const NumEffectState &state)
	{
	  const Position king = state.getKingPosition<Defense>();
	  const Player offense = PlayerTraits<Defense>::opponent;
	  const Position ul =
	    king + DirectionPlayerTraits<UUL, Defense>::offset();
	  const Position ur =
	    king + DirectionPlayerTraits<UUR, Defense>::offset();
	  if (ul.isOnBoard())
	  {
	    const Piece p = state.getPieceAt(ul);
	    if (!state.hasEffectBy<Defense>(ul) &&
		((p.isEmpty() && state.hasPieceOnStand<KNIGHT>(offense)) ||
		 (!p.isOnBoardByOwner<offense>() &&
		  state.hasEffectByPtypeStrict<KNIGHT>(offense, ul))))
	      return true;
	  }
	  if (ur.isOnBoard())
	  {
	    const Piece p = state.getPieceAt(ur);
	    if (!state.hasEffectBy<Defense>(ur) &&
		((p.isEmpty() && state.hasPieceOnStand<KNIGHT>(offense)) ||
		 (!p.isOnBoardByOwner<offense>() &&
		  state.hasEffectByPtypeStrict<KNIGHT>(offense, ur))))
	      return true;
	  }
	  return false;
	}
      private:
	template <Player King>
	static int indexY(int y) 
	{
	  return (King == BLACK ? y - 1 : 9 - y) ;
	}
	static int opening, ending;
	static CArray<int, 9> opening_y_table, ending_y_table;
      };
      class KnightCheckOpening
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
      };
      class KnightCheckEnding
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
      };

      class KnightCheckY
      {
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
      };

      class KnightHead
      {
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
	static CArray<int, 2> eval(const NumEffectState &state);
      private:
	static CArray<int, 9> opening_table, ending_table;
      };

      class PawnPtypeOPtypeO
      {
	friend class PawnPtypeOPtypeOY;
      public:
	enum { ONE_DIM = 1024, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
	static CArray<int, 2> eval(const NumEffectState &state);
	static CArray<int, 2> evalWithUpdate(const NumEffectState &state,
					     Move moved,
					     const CArray2d<int, 2, 9> &pawns,
					     const CArray<int, 2> &last_value);
      private:
	static int index(Player P, PtypeO up, PtypeO up_up)
	{
	  if (P == WHITE)
	  {
	    if (isPiece(up))
	    {
	      up = newPtypeO(alt(getOwner(up)), getPtype(up));
	    }
	    if (isPiece(up_up))
	    {
	      up_up = newPtypeO(alt(getOwner(up_up)), getPtype(up_up));
	    }
	  }
	  return (up - PTYPEO_MIN) * 32 + (up_up - PTYPEO_MIN);
	}
	static int indexY(Player P, PtypeO up, PtypeO up_up, int y)
	{
	  const int y_index = (P == BLACK ? y - 1 : 9 - y);
	  return index(P, up, up_up) + 1024 * y_index;
	}
	static CArray<int, 1024> opening_table;
	static CArray<int, 1024> ending_table;
	static CArray<int, 9216> opening_y_table;
	static CArray<int, 9216> ending_y_table;
      };

      class PromotedMinorPieces
      {
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
	static CArray<int, 2> eval(const NumEffectState &state);
	static CArray<int, 2> evalWithUpdate(
	  const NumEffectState &state,
	  Move moved,
	  const CArray<int, 2> &last_values);
      private:
	template <Player P>
	static void evalOne(const NumEffectState &state,
			    const PieceMask promoted,
			    CArray<int, 2> &result);
	static CArray<int, 9> opening_table;
	static CArray<int, 9> ending_table;
      };

      class NonPawnAttacked
      {
      public:
	enum { ONE_DIM = 64, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
	// opening black turn, opening white turn,
	// ending black turn, ending white turn
	static CArray<int, 4> eval(const NumEffectState &state);
	static CArray<int, 4> evalWithUpdate(
	  const NumEffectState &state,
	  Move moved,
	  const CArray<PieceMask, 2> &effected_mask,
	  const CArray<int, 4> &last_value);
      private:
	static int index(bool same_turn, bool has_support, Ptype ptype)
	{
	  return ptype + (same_turn ? 0 : PTYPE_SIZE) +
	    (has_support ? 0 : PTYPE_SIZE * 2);
	}
	static CArray<int, 64> opening_table;
	static CArray<int, 64> ending_table;
      };

      class PawnPtypeOPtypeOY
      {
      public:
	enum { ONE_DIM = 9216, DIM = ONE_DIM * 2 };
	static void setUp(const Weights &weights);
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_MINORPIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
