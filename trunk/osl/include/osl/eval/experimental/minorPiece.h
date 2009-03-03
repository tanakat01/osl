/* testEval.h
 */

#ifndef EVAL_EXPERIMENTAL_MINORPIECE_H
#define EVAL_EXPERIMENTAL_MINORPIECE_H

#include "osl/eval/experimental/midgame.h"
#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/evalStagePair.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template <int S>
      class PawnDrop
      {
      public:
	static const int Stage = S;
	enum { ONE_DIM = 9, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };
      class PawnDropOpening : public PawnDrop<0>
      {
      };
      class PawnDropMidgame : public PawnDrop<1>
      {
      };
      class PawnDropEnding : public PawnDrop<2>
      {
      };

      template <int Stage>
      class PawnDropY
      {
      public:
	enum { ONE_DIM = 81, DIM = ONE_DIM * 2};
	static void setUp(const Weights &weights);
      };
      class PawnDropYOpening : public PawnDropY<0>
      {
      };
      class PawnDropYMidgame : public PawnDropY<1>
      {
      };
      class PawnDropYEnding : public PawnDropY<2>
      {
      };

      class PawnDropBoth
      {
	friend class PawnDrop<0>;
	friend class PawnDrop<1>;
	friend class PawnDrop<2>;
	friend class PawnDropY<0>;
	friend class PawnDropY<1>;
	friend class PawnDropY<2>;
	friend class PawnDropX;
	friend class PawnDropPawnStand;
	friend class PawnDropPawnStandX;
	friend class PawnDropPawnStandY;
      private:
	static CArray<CArray<int, 9>,NStages> attack_table, defense_table;
	static CArray<CArray<int, 81>,NStages> attack_y_table, defense_y_table;
	static CArray<CArray<int, 90>,NStages> x_table;
	static CArray<CArray<int, 18>,NStages> stand_table;
	static CArray<CArray<int, 90>,NStages> x_stand_table;
	static CArray<CArray<int, 162>,NStages> y_stand_table;
	template <Player Owner>
	static int indexY(const Piece king, int x)
	{
	  assert(Owner == king.owner());
	  const int king_y = (Owner == BLACK ?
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
	static int value(int stage,
			 int attack_index, int defense_index, 
			 int attack_index_y, int defense_index_y,
			 int attack_index_x, int defense_index_x)
	{
	  return (attack_table[stage][attack_index] +
		  defense_table[stage][defense_index] +
		  attack_y_table[stage][attack_index_y] +
		  defense_y_table[stage][defense_index_y] +
		  x_table[stage][attack_index_x] +
		  x_table[stage][defense_index_x]);
	}
	static int standValue(int stage,
			      int attack_index, int defense_index, 
			      int attack_index_y, int defense_index_y,
			      int attack_index_x, int defense_index_x)
	{
	  return (stand_table[stage][attack_index] +
		  stand_table[stage][defense_index + 9] +
		  y_stand_table[stage][attack_index_y] +
		  y_stand_table[stage][defense_index_y + 81] +
		  x_stand_table[stage][attack_index_x] +
		  x_stand_table[stage][defense_index_x]);
	}
	static CArray<int, EvalStages> eval(const NumEffectState &state);
 	static CArray<int, EvalStages> evalWithUpdate(const NumEffectState &state,
 					     Move moved,
 					     const CArray<int, EvalStages> &last_value)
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

	  CArray<int, EvalStages> result = last_value;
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
	      const int attack_index_x =
		indexX<true>(king_piece[1], moved.to().x());
	      const int defense_index_x =
		indexX<false>(king_piece[0], moved.to().x());

	      if (player == BLACK)
	      {
		const int attack_index_y = indexY<WHITE>(king_piece[1], moved.to().x());
		const int defense_index_y = indexY<BLACK>(king_piece[0], moved.to().x());
		result[0] -= value(0, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[1] -= value(1, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[EndgameIndex] -= value(2, attack_index, defense_index, attack_index_y, 
					      defense_index_y, attack_index_x, defense_index_x);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] -= standValue(0, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[1] -= standValue(1, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[EndgameIndex] -= standValue(2, attack_index, defense_index, attack_index_y, 
						     defense_index_y, attack_index_x, defense_index_x);
		}
	      }
	      else
	      {
		const int attack_index_y = indexY<BLACK>(king_piece[1], moved.to().x());
		const int defense_index_y = indexY<WHITE>(king_piece[0], moved.to().x());
		result[0] += value(0, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[1] += value(1, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[EndgameIndex] += value(2, attack_index, defense_index, attack_index_y, 
					      defense_index_y, attack_index_x, defense_index_x);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] += standValue(0, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[1] += standValue(1, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[EndgameIndex] += standValue(2, attack_index, defense_index, attack_index_y, 
						     defense_index_y, attack_index_x, defense_index_x);
		}
	      }
	    }
	    if (moved.isPromote())
	    {
	      const int attack_index = index(kings[1], moved.to().x());
	      const int defense_index = index(kings[0], moved.to().x());
	      const int attack_index_x =
		indexX<true>(king_piece[1], moved.to().x());
	      const int defense_index_x =
		indexX<false>(king_piece[0], moved.to().x());
	      if (player == BLACK)
	      {
		const int attack_index_y = indexY<WHITE>(king_piece[1], moved.to().x());
		const int defense_index_y = indexY<BLACK>(king_piece[0], moved.to().x());
		result[0] += value(0, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[1] += value(1, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[EndgameIndex] += value(2, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] += standValue(0, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[1] += standValue(1, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[EndgameIndex] += standValue(2, attack_index, defense_index, attack_index_y, 
						     defense_index_y, attack_index_x, defense_index_x);
		}
	      }
	      else
	      {
		const int attack_index_y = indexY<BLACK>(king_piece[1], moved.to().x());
		const int defense_index_y = indexY<WHITE>(king_piece[0], moved.to().x());
		result[0] -= value(0, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[1] -= value(1, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		result[EndgameIndex] -= value(2, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
		if (state.hasPieceOnStand<PAWN>(moved.player()))
		{
		  result[0] -= standValue(0, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[1] -= standValue(1, attack_index, defense_index, attack_index_y, 
					  defense_index_y, attack_index_x, defense_index_x);
		  result[EndgameIndex] -= standValue(2, attack_index, defense_index, attack_index_y, 
						     defense_index_y, attack_index_x, defense_index_x);
		}
	      }
	    }
	  }

	  if (captured == PAWN)
	  {
	    const int attack_index = index(kings[0], moved.to().x());
	    const int defense_index = index(kings[1], moved.to().x());
	    const int attack_index_x =
	      indexX<true>(king_piece[0], moved.to().x());
	    const int defense_index_x =
	      indexX<false>(king_piece[1], moved.to().x());
	    if (player == BLACK)
	    {
	      const int attack_index_y = indexY<BLACK>(king_piece[0], moved.to().x());
	      const int defense_index_y = indexY<WHITE>(king_piece[1], moved.to().x());
	      result[0] -= value(0, attack_index, defense_index, attack_index_y, 
				 defense_index_y, attack_index_x, defense_index_x);
	      result[1] -= value(1, attack_index, defense_index, attack_index_y, 
				 defense_index_y, attack_index_x, defense_index_x);
	      result[EndgameIndex] -= value(2, attack_index, defense_index, attack_index_y, 
					    defense_index_y, attack_index_x, defense_index_x);
	      if (state.hasPieceOnStand<PAWN>(alt(moved.player())))
	      {
		result[0] -= standValue(0, attack_index, defense_index, attack_index_y, 
					defense_index_y, attack_index_x, defense_index_x);
		result[1] -= standValue(1, attack_index, defense_index, attack_index_y, 
					defense_index_y, attack_index_x, defense_index_x);
		result[EndgameIndex] -= standValue(2, attack_index, defense_index, attack_index_y, 
						   defense_index_y, attack_index_x, defense_index_x);
	      }
	    }
	    else
	    {
	      const int attack_index_y = indexY<WHITE>(king_piece[0], moved.to().x());
	      const int defense_index_y = indexY<BLACK>(king_piece[1], moved.to().x());
	      result[0] += value(0, attack_index, defense_index, attack_index_y, 
				 defense_index_y, attack_index_x, defense_index_x);
	      result[1] += value(1, attack_index, defense_index, attack_index_y, 
				 defense_index_y, attack_index_x, defense_index_x);
	      result[EndgameIndex] += value(2, attack_index, defense_index, attack_index_y, 
				   defense_index_y, attack_index_x, defense_index_x);
	      if (state.hasPieceOnStand<PAWN>(alt(moved.player())))
	      {
		result[0] += standValue(0, attack_index, defense_index, attack_index_y, 
					defense_index_y, attack_index_x, defense_index_x);
		result[1] += standValue(1, attack_index, defense_index, attack_index_y, 
					defense_index_y, attack_index_x, defense_index_x);
		result[EndgameIndex] += standValue(2, attack_index, defense_index, attack_index_y, 
						   defense_index_y, attack_index_x, defense_index_x);
	      }
	    }
	  }
	  return result;
	}
      };

      class PawnDropX
      {
      public:
	enum { ONE_DIM = 90, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };

      class PawnDropPawnStand
      {
      public:
	enum { ONE_DIM = 18, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };
      class PawnDropPawnStandX
      {
      public:
	enum { ONE_DIM = 90, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };
      class PawnDropPawnStandY
      {
      public:
	enum { ONE_DIM = 162, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };

      template <int Stage>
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

      class NoPawnOnStandOpening : public NoPawnOnStand<0>
      {
      };
      class NoPawnOnStandMidgame : public NoPawnOnStand<1>
      {
      };
      class NoPawnOnStandEnding : public NoPawnOnStand<2>
      {
      };

      struct PawnAdvanceUtil
      {
	static int index(Player P, Position pos)
	{
	  return (P == BLACK ? (pos.y() - 1) : (9 - pos.y()));
	}
	static bool cantAdvance(const NumEffectState &state, const Piece pawn)
	{
	  return cantAdvance(state, pawn.ptypeO(), pawn.position());
	}
	static bool cantAdvance(const NumEffectState &state,
				const PtypeO ptypeO, const Position position)
	{
	  assert(getPtype(ptypeO) == PAWN);
	  return state.getPieceAt(Board_Table.nextPosition(getOwner(ptypeO),
							   position,
							   U)).isOnBoardByOwner(getOwner(ptypeO));
	}
      };
      struct PawnAdvanceAll : public PawnAdvanceUtil
      {
	template <osl::Player P> 
	static void adjust(int index, CArray<int,EvalStages>& values);
	template <Player P>
	static void evalWithUpdateMain(const NumEffectState &state, Move moved,
				       CArray<int,EvalStages>& last_value);
	static void evalWithUpdateBang(const NumEffectState &state, Move moved,
				       CArray<int,EvalStages>& last_value);
      };
      template <int Stage>
      class PawnAdvance : public PawnAdvanceUtil
      {
      public:
	enum { DIM = 9 };
      private:
	static CArray<int, 9> table;
	friend class PawnAdvanceAll;
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };

      class PawnAdvanceOpening : public PawnAdvance<0>
      {
      };
      class PawnAdvanceMidgame : public PawnAdvance<1>
      {
      };
      class PawnAdvanceEnding : public PawnAdvance<2>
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
      template <int Stage>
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
      class SilverRetreatOpening : public SilverRetreat<0>
      {
      };
      class SilverRetreatMidgame : public SilverRetreat<1>
      {
      };
      class SilverRetreatEnding : public SilverRetreat<2>
      {
      };
      struct SilverRetreatBoth : public SilverRetreatBase
      {
	static const CArray<int,EvalStages> eval(const NumEffectState &state);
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
      template <int Stage>
      class GoldRetreat : public GoldRetreatBase
      {
	friend class GoldRetreatBoth;
	static table_t table;
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class GoldRetreatOpening : public GoldRetreat<0>
      {
      };
      class GoldRetreatMidgame : public GoldRetreat<1>
      {
      };
      class GoldRetreatEnding : public GoldRetreat<2>
      {
      };
      struct GoldRetreatBoth : public GoldRetreatBase
      {
	static const CArray<int,EvalStages> eval(const NumEffectState &state);
      };

      template <int Stage>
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
      class KnightAdvanceOpening : public KnightAdvance<0>
      {
      };
      class KnightAdvanceMidgame : public KnightAdvance<1>
      {
      };
      class KnightAdvanceEnding : public KnightAdvance<2>
      {
      };
      template <int Stage>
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

      class AllGoldOpening : public AllGold<0>
      {
      };
      class AllGoldMidgame : public AllGold<1>
      {
      };
      class AllGoldEnding : public AllGold<2>
      {
      };

      template <int Stage>
      class PtypeY
      {
      public:
	enum { DIM = PTYPE_SIZE * 9 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &, Move moved,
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

      class PtypeYOpening : public PtypeY<0>
      {
      };
      class PtypeYMidgame : public PtypeY<1>
      {
      };
      class PtypeYEnding : public PtypeY<2>
      {
      };

      template <int Stage>
      class PtypeX
      {
      public:
	enum { DIM = PTYPE_SIZE * 5 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
	static int evalWithUpdate(const NumEffectState &, Move moved,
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

      class PtypeXOpening : public PtypeX<0>
      {
      };
      class PtypeXMidgame : public PtypeX<1>
      {
      };
      class PtypeXEnding : public PtypeX<2>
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
	static int index(const Piece pawn,
			 const Piece target)
	{
	  return index(pawn.owner(), target.ptypeO());
	}
	static int index(const Player owner,
			 const PtypeO target)
	{
	  if (target == PTYPEO_EMPTY || owner == BLACK)
	    return osl::ptypeOIndex(target);
	  return osl::ptypeOIndex(NEW_PTYPEO(alt(getOwner(target)), getPtype(target)));
	}
	static int indexY(const Piece pawn,
			  const Piece target)
	{
	  return indexY(pawn.owner(), target.ptypeO(), pawn.position());
	}
	static int indexY(const Player owner,
			  const PtypeO target,
			  const Position position)
	{
	  const int y = (owner == BLACK ? position.y() :
			 10 - position.y());
	  return index(owner, target) * 9 + y - 1;
	}
	static int value(const Piece pawn,
			 const Piece target)
	{
	  return value(pawn.owner(), target.ptypeO(), pawn.position());
	}
	static int value(const Player player,
			 const PtypeO target,
			 const Position position)
	{
	  return table[index(player, target)] +
	    y_table[indexY(player, target, position)];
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

      template <int Stage> class KnightCheckBase;
      class KnightCheck
      {
	friend class KnightCheckBase<0>;
	friend class KnightCheckBase<1>;
	friend class KnightCheckBase<2>;
	friend class KnightCheckY;
      public:
	enum { ONE_DIM = 1, DIM = EvalStages};
	static CArray<int, EvalStages> eval(const NumEffectState &state);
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
	static int opening(int index_y) { return weight[0] + y_table[0][index_y]; }
	static int midgame(int index_y) { return weight[1] + y_table[1][index_y]; }
	static int endgame(int index_y) { return weight[2] + y_table[2][index_y]; }
      private:
	static CArray<int,NStages> weight;
	template <Player King>
	static int indexY(int y) 
	{
	  return (King == BLACK ? y - 1 : 9 - y) ;
	}
	static CArray<CArray<int, 9>,NStages> y_table;
      };
      template <int Stage> class KnightCheckBase
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
      };
      class KnightCheckOpening : public KnightCheckBase<0>
      {
      };
      class KnightCheckMidgame : public KnightCheckBase<1>
      {
      };
      class KnightCheckEnding : public KnightCheckBase<2>
      {
      };

      class KnightCheckY
      {
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };

      class KnightHead
      {
	friend class KnightHeadOppPiecePawnOnStand;
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * EvalStages};
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state);
      private:
	static CArray<CArray<int, 9>,NStages> table;
	static CArray<CArray<int, 144>,NStages> opp_table;
      };

      class KnightHeadOppPiecePawnOnStand
      {
      public:
	enum { ONE_DIM = 9 * 16, DIM = ONE_DIM * EvalStages};
	static void setUp(const Weights &weights);
      private:
      };

      class PawnPtypeOPtypeO
      {
	friend class PawnPtypeOPtypeOY;
      public:
	enum { ONE_DIM = 1024, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static CArray<int, EvalStages> evalWithUpdate(const NumEffectState &state,
					     Move moved,
					     const CArray2d<int, 2, 9> &pawns,
					     const CArray<int, EvalStages> &last_value);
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
	static CArray<CArray<int, 1024>, NStages> table;
	static CArray<CArray<int, 9216>, NStages> y_table;
	template <int Sign>
	static void adjust(int i, int i_y, CArray<int, EvalStages> &value);
      };

      class PromotedMinorPieces
      {
	friend class PromotedMinorPiecesY;
      public:
	enum { ONE_DIM = 9, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static CArray<int, EvalStages> evalWithUpdate(
	  const NumEffectState &state,
	  Move moved,
	  const CArray<int, EvalStages> &last_values);
	template <int Sign>
	static void adjust(int index, int index_attack, int index_defense,
			   CArray<int, EvalStages> &result);
      private:
	template <Player P>
	static void evalOne(const NumEffectState &state,
			    const PieceMask promoted,
			    CArray<int, EvalStages> &result);
	template <bool attack, Player owner>
	static int indexY(const Position king, int x_diff)
	{
	  const int y = (owner == BLACK ? king.y() : 10 - king.y());
	  return x_diff + (y - 1) * 9 + (attack ? 0 : 81);
	}
	static CArray<CArray<int, 9>, NStages> table;
	static CArray<CArray<int, 162>, NStages> y_table;
      };
      class NonPawnAttacked
      {
	friend class NonPawnAttackedKingRelative;
      public:
	enum { ONE_DIM = 64, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static void eval(const NumEffectState &state, PairEvalStage& out);
	static void evalWithUpdateBang(
	  const NumEffectState &state,
	  Move moved,
	  const CArray<PieceMask, 2> &effected_mask,
	  PairEvalStage &last_value_and_out);
	template <int Sign>
	static void adjust(int black, int white,
			int black_turn_king_attack,
			int black_turn_king_defense,
			int white_turn_king_attack,
			int white_turn_king_defense,
			   PairEvalStage &result);
      private:
	static int index(bool same_turn, bool has_support, Ptype ptype)
	{
	  return ptype + (same_turn ? 0 : PTYPE_SIZE) +
	    (has_support ? 0 : PTYPE_SIZE * 2);
	}
	template <bool Attack>
	static int indexK(Position king, bool same_turn, bool has_support,
			  Position position, Player owner, Ptype ptype)
	{
	  const int x_diff = std::abs(position.x() - king.x());
	  const int y_diff = (owner == BLACK ?
			      position.y() - king.y() :
			      king.y() - position.y());
	  return ((ptype + (same_turn ? 0 : PTYPE_SIZE) +
		   (has_support ? 0 : PTYPE_SIZE * 2)) * 9 + x_diff) * 17 +
	    y_diff + 8 + (Attack ? 0 : 9792);
	}
	template <bool Attack>
	static int indexK(Position king, bool same_turn, bool has_support,
			  Piece piece)
	{
	  return indexK<Attack>(king, same_turn, has_support,
				piece.position(), piece.owner(),
				piece.ptype());
	}

	template <Player Attacked>
	static void updateEffectChanged(
	  const NumEffectState &state,
	  const CArray<PieceMask, 2> &effected_mask,
	  const CArray<PieceMask, 2> &new_mask,
	  int moved_piece_number,
	  PairEvalStage &result)
	{
	  CArray<Position, 2> kings = {{ state.getKingPosition<BLACK>(),
					 state.getKingPosition<WHITE>() }};
	  // old without, new with
	  PieceMask black_old = (~effected_mask[PlayerTraits<Attacked>::opponent]) & new_mask[PlayerTraits<Attacked>::opponent] & state.getOnBoardMask(Attacked);
	  black_old.reset(moved_piece_number);
	  while (black_old.any())
	  {
	    const Piece piece = state.getPieceOf(black_old.takeOneBit());
	    const bool has_support =
	      new_mask[Attacked].test(piece.number());
	    const int index_black_turn =
	      index(Attacked == BLACK, has_support, piece.ptype());
	    const int index_white_turn =
	      index(Attacked == WHITE, has_support, piece.ptype());
	    const int index_king_black_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == BLACK, has_support, piece);
	    const int index_king_white_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == WHITE, has_support, piece);
	    const int index_king_black_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == BLACK, has_support, piece);
	    const int index_king_white_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == WHITE, has_support, piece);
	    adjust<Attacked == BLACK ? 1 : -1>(
	      index_black_turn, index_white_turn,
	      index_king_black_turn_attack, index_king_black_turn_defense,
	      index_king_white_turn_attack, index_king_white_turn_defense,
	      result);
	  }

	  // old with, new without
	  PieceMask black_new = effected_mask[PlayerTraits<Attacked>::opponent] & (~new_mask[PlayerTraits<Attacked>::opponent]) & state.getOnBoardMask(Attacked);
	  black_new.reset(moved_piece_number);
	  while (black_new.any())
	  {
	    const Piece piece = state.getPieceOf(black_new.takeOneBit());
	    const bool has_support =
	      effected_mask[PlayerTraits<Attacked>::index].test(piece.number());
	    const int index_black_turn =
	      index(Attacked == BLACK, has_support, piece.ptype());
	    const int index_white_turn =
	      index(Attacked == WHITE, has_support, piece.ptype());
	    const int index_king_black_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == BLACK, has_support, piece);
	    const int index_king_white_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == WHITE, has_support, piece);
	    const int index_king_black_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == BLACK, has_support, piece);
	    const int index_king_white_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == WHITE, has_support, piece);
	    adjust<Attacked == BLACK ? -1 : 1>(
	      index_black_turn, index_white_turn,
	      index_king_black_turn_attack, index_king_black_turn_defense,
	      index_king_white_turn_attack, index_king_white_turn_defense,
	      result);
	  }
	  // old with, new with, self with, self without
	  PieceMask black_self_old = effected_mask[PlayerTraits<Attacked>::opponent] & new_mask[PlayerTraits<Attacked>::opponent] &
	    effected_mask[Attacked] & (~new_mask[Attacked]) & state.getOnBoardMask(Attacked);
	  black_self_old.reset(moved_piece_number);
	  while (black_self_old.any())
	  {
	    const Piece piece = state.getPieceOf(black_self_old.takeOneBit());
	    const int index_black_turn =
	      index(Attacked == BLACK, false, piece.ptype());
	    const int index_white_turn =
	      index(Attacked == WHITE, false, piece.ptype());
	    const int index_king_black_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == BLACK, false, piece);
	    const int index_king_white_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == WHITE, false, piece);
	    const int index_king_black_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == BLACK, false, piece);
	    const int index_king_white_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == WHITE, false, piece);
	    const int index_black_turn_old =
	      index(Attacked == BLACK, true, piece.ptype());
	    const int index_white_turn_old =
	      index(Attacked == WHITE, true, piece.ptype());
	    const int index_king_black_turn_attack_old =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == BLACK, true, piece);
	    const int index_king_white_turn_attack_old =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == WHITE, true, piece);
	    const int index_king_black_turn_defense_old =
	      indexK<false>(kings[Attacked], Attacked == BLACK, true, piece);
	    const int index_king_white_turn_defense_old =
	      indexK<false>(kings[Attacked], Attacked == WHITE, true, piece);
	    adjust<Attacked == BLACK ? -1 : 1>(
	      index_black_turn_old, index_white_turn_old,
	      index_king_black_turn_attack_old, index_king_black_turn_defense_old,
	      index_king_white_turn_attack_old, index_king_white_turn_defense_old,
	      result);
	    adjust<Attacked == BLACK ? 1 : -1>(
	      index_black_turn, index_white_turn,
	      index_king_black_turn_attack, index_king_black_turn_defense,
	      index_king_white_turn_attack, index_king_white_turn_defense,
	      result);
	  }
	  // old with, new with, self without, self with
	  PieceMask black_self_new = effected_mask[PlayerTraits<Attacked>::opponent] & new_mask[PlayerTraits<Attacked>::opponent] &
	    (~effected_mask[Attacked]) & new_mask[Attacked] & state.getOnBoardMask(Attacked);
	  black_self_new.reset(moved_piece_number);
	  while (black_self_new.any())
	  {
	    const Piece piece = state.getPieceOf(black_self_new.takeOneBit());
	    const int index_black_turn =
	      index(Attacked == BLACK, true, piece.ptype());
	    const int index_white_turn =
	      index(Attacked == WHITE, true, piece.ptype());
	    const int index_king_black_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == BLACK, true, piece);
	    const int index_king_white_turn_attack =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == WHITE, true, piece);
	    const int index_king_black_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == BLACK, true, piece);
	    const int index_king_white_turn_defense =
	      indexK<false>(kings[Attacked], Attacked == WHITE, true, piece);
	    const int index_black_turn_old =
	      index(Attacked == BLACK, false, piece.ptype());
	    const int index_white_turn_old =
	      index(Attacked == WHITE, false, piece.ptype());
	    const int index_king_black_turn_attack_old =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == BLACK, false, piece);
	    const int index_king_white_turn_attack_old =
	      indexK<true>(kings[PlayerTraits<Attacked>::opponent], Attacked == WHITE, false, piece);
	    const int index_king_black_turn_defense_old =
	      indexK<false>(kings[Attacked], Attacked == BLACK, false, piece);
	    const int index_king_white_turn_defense_old =
	      indexK<false>(kings[Attacked], Attacked == WHITE, false, piece);

	    adjust<Attacked == BLACK ? -1 : 1>(
	      index_black_turn_old, index_white_turn_old,
	      index_king_black_turn_attack_old, index_king_black_turn_defense_old,
	      index_king_white_turn_attack_old, index_king_white_turn_defense_old,
	      result);
	    adjust<Attacked == BLACK ? 1 : -1>(
	      index_black_turn, index_white_turn,
	      index_king_black_turn_attack, index_king_black_turn_defense,
	      index_king_white_turn_attack, index_king_white_turn_defense,
	      result);
	  }
	}
	static CArray<int, 64> opening_table;
	static CArray<int, 64> ending_table;
	static CArray<CArray<int, 64>,NStages> table;
	static CArray<CArray<int, 19584>,NStages> king_table;
      };

      class NonPawnAttackedKingRelative
      {
      public:
	enum { ONE_DIM = 19584, DIM = ONE_DIM * EvalStages};
	static void setUp(const Weights &weights);
      };

      class PromotedMinorPiecesY
      {
      public:
	enum { ONE_DIM = 162, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };

      class PawnPtypeOPtypeOY
      {
      public:
	enum { ONE_DIM = 9216, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };

      class NonPawnAttackedPtype
      {
      public:
	enum { ONE_DIM = 1024, DIM = ONE_DIM * EvalStages};
	static void setUp(const Weights &weights);
	static void eval(const NumEffectState &state,
			 CArray<PieceMask, 40> &attacked_mask,
			 PairEvalStage& out);
	static void evalWithUpdateBang(
	  const NumEffectState &state,
	  Move moved,
	  const CArray<PieceMask, 2> &effected_mask,
	  CArray<PieceMask, 40> &attacked_mask,
	  PairEvalStage &last_value_and_out);
      private:
	static int index(bool same_turn, bool has_support, Ptype ptype,
			 Ptype attack_ptype)
	{
	  return (ptype + (same_turn ? 0 : PTYPE_SIZE) +
		  (has_support ? 0 : PTYPE_SIZE * 2)) * 16 + attack_ptype;
	}
	template <int Sign>
	static void adjust(int black, int white, PairEvalStage &result)
	{
	  result[0][BLACK] += Sign * table[0][black];
	  result[0][WHITE] += Sign * table[0][white];
	  result[1][BLACK] += Sign * table[1][black];
	  result[1][WHITE] += Sign * table[1][white];
	  result[EndgameIndex][BLACK] += Sign * table[2][black];
	  result[EndgameIndex][WHITE] += Sign * table[2][white];
	}
	template <bool Plus>
	static void evalOnePiece(const Player player,
				 const Ptype ptype,
				 const Ptype attack_ptype,
				 bool with_support,
				 PairEvalStage &result)
	{
	  const int index_black_turn = index(BLACK == player, with_support,
					     ptype, attack_ptype);
	  const int index_white_turn = index(WHITE == player, with_support,
					     ptype, attack_ptype);
	  if (Plus)
	    adjust<1>(index_black_turn, index_white_turn, result);
	  else
	    adjust<-1>(index_black_turn, index_white_turn, result);
	}
	template <Player P>
	static void updateChanged(const NumEffectState &state,
				  const Piece p,
				  Move moved,
				  int captured_number,
				  const CArray<PieceMask, 2> &effected_mask,
				  const CArray<PieceMask, 2> &new_mask,
				  CArray<PieceMask, 40> &attacked_mask,
				  PairEvalStage &result)
	{
	  // old without, new with
	  PieceMask old = (~effected_mask[PlayerTraits<P>::opponent]) & new_mask[PlayerTraits<P>::opponent] & state.getOnBoardMask(P);
	  old.reset(p.number());
	  while (old.any())
	  {
	    const Piece piece = state.getPieceOf(old.takeOneBit());
	    const bool has_support =
	      new_mask[PlayerTraits<P>::index].test(piece.number());
	    PieceMask attacking =
	      state.getEffect(piece.position()) &
	      state.getOnBoardMask(PlayerTraits<P>::opponent);
	    attacked_mask[piece.number()] = attacking;
	    while (attacking.any())
	    {
	      const Piece attack = state.getPieceOf(attacking.takeOneBit());
	      evalOnePiece<P == BLACK>(P, piece.ptype(), attack.ptype(),
				       has_support, result);
	    }
	  }
	  // old with, new without
	  PieceMask new_without = effected_mask[PlayerTraits<P>::opponent] & (~new_mask[PlayerTraits<P>::opponent]) & state.getOnBoardMask(P);
	  new_without.reset(p.number());
	  while (new_without.any())
	  {
	    const Piece piece = state.getPieceOf(new_without.takeOneBit());
	    const bool has_support =
	      effected_mask[PlayerTraits<P>::index].test(piece.number());
	    PieceMask attacking = attacked_mask[piece.number()];
	    if (moved.isPromote() && attacking.test(p.number()))
	    {
	      evalOnePiece<P != BLACK>(P, piece.ptype(), moved.oldPtype(),
				       has_support, result);
	      attacking.reset(p.number());
	    }
	    if (captured_number != -1 && attacking.test(captured_number))
	    {
	      evalOnePiece<P != BLACK>(P, piece.ptype(), moved.capturePtype(),
				       has_support, result);
	      attacking.reset(captured_number);
	    }
	    while (attacking.any())
	    {
	      const Piece attack = state.getPieceOf(attacking.takeOneBit());
	      evalOnePiece<P != BLACK>(P, piece.ptype(), attack.ptype(),
				       has_support, result);
	    }
	  }
	  // old with, new with, self with, self without
	  PieceMask self_old = effected_mask[PlayerTraits<P>::opponent] &
	    new_mask[PlayerTraits<P>::opponent] &
	    effected_mask[P] & (~new_mask[P]) & state.getOnBoardMask(P);
	  self_old.reset(p.number());
	  while (self_old.any())
	  {
	    const Piece piece = state.getPieceOf(self_old.takeOneBit());
	    PieceMask old_attacking = attacked_mask[piece.number()];
	    if (moved.isPromote() && old_attacking.test(p.number()))
	    {
	      evalOnePiece<P != BLACK>(P, piece.ptype(), moved.oldPtype(),
				       true, result);
	      old_attacking.reset(p.number());
	    }
	    if (captured_number != -1 && old_attacking.test(captured_number))
	    {
	      evalOnePiece<P != BLACK>(P, piece.ptype(), moved.capturePtype(),
				       true, result);
	      old_attacking.reset(captured_number);
	    }
	    while (old_attacking.any())
	    {
	      const Piece attack = state.getPieceOf(old_attacking.takeOneBit());
	      evalOnePiece<P != BLACK>(P, piece.ptype(), attack.ptype(),
				       true, result);
	    }
	    PieceMask new_attacking = state.getEffect(piece.position())
	      & state.getOnBoardMask(PlayerTraits<P>::opponent);
	    attacked_mask[piece.number()] = new_attacking;
	    while (new_attacking.any())
	    {
	      const Piece attack = state.getPieceOf(new_attacking.takeOneBit());
	      evalOnePiece<P == BLACK>(P, piece.ptype(), attack.ptype(),
				       false, result);
	    }
	  }
	  // old with, new with, self without, self with
	  PieceMask self_new_with = effected_mask[PlayerTraits<P>::opponent] &
	    new_mask[PlayerTraits<P>::opponent] &
	    (~effected_mask[P]) & new_mask[P] & state.getOnBoardMask(P);
	  self_new_with.reset(p.number());
	  while (self_new_with.any())
	  {
	    const Piece piece = state.getPieceOf(self_new_with.takeOneBit());
	    PieceMask old_attacking = attacked_mask[piece.number()];
	    if (moved.isPromote() && old_attacking.test(p.number()))
	    {
	      evalOnePiece<P != BLACK>(P, piece.ptype(), moved.oldPtype(),
				       false, result);
	      old_attacking.reset(p.number());
	    }
	    if (captured_number != -1 && old_attacking.test(captured_number))
	    {
	      evalOnePiece<P != BLACK>(P, piece.ptype(), moved.capturePtype(),
				       false, result);
	      old_attacking.reset(captured_number);
	    }
	    while (old_attacking.any())
	    {
	      const Piece attack = state.getPieceOf(old_attacking.takeOneBit());
	      evalOnePiece<P != BLACK>(P, piece.ptype(), attack.ptype(),
				       false, result);
	    }
	    PieceMask new_attacking = state.getEffect(piece.position())
	      & state.getOnBoardMask(PlayerTraits<P>::opponent);
	    attacked_mask[piece.number()] = new_attacking;
	    while (new_attacking.any())
	    {
	      const Piece attack = state.getPieceOf(new_attacking.takeOneBit());
	      evalOnePiece<P == BLACK>(P, piece.ptype(), attack.ptype(),
				       true, result);
	    }
	  }
	  // old with, new with, support unchanged, attack changed
	  PieceMask effected = effected_mask[P];
	  effected ^= new_mask[P];
	  effected = ~effected;
	  PieceMask attack_changed = effected_mask[PlayerTraits<P>::opponent] &
	    new_mask[PlayerTraits<P>::opponent] &
	    effected & state.getOnBoardMask(P) &
	    state.effectedChanged(PlayerTraits<P>::opponent);
	  attack_changed.reset(p.number());
	  while (attack_changed.any())
	  {
	    const Piece attacked = state.getPieceOf(attack_changed.takeOneBit());
	    PieceMask attack_old_mask = attacked_mask[attacked.number()];
	    PieceMask attack_new_mask = state.getEffect(attacked.position()) & state.getOnBoardMask(PlayerTraits<P>::opponent);
	    if (captured_number != -1 &&
		attack_old_mask.test(captured_number))
	    {
	      evalOnePiece<P != BLACK>(P, attacked.ptype(),
				       moved.capturePtype(),
				       new_mask[P].test(attacked.number()),
				       result);
	      attack_old_mask.reset(captured_number);
	    }
	    if (moved.isPromote() &&
		attack_old_mask.test(p.number()))
	    {
	      evalOnePiece<P != BLACK>(P, attacked.ptype(),
				       moved.oldPtype(),
			       new_mask[P].test(attacked.number()),
				       result);
	      attack_old_mask.reset(p.number());
	    }
	    if (moved.isPromote() &&
		attack_new_mask.test(p.number()))
	    {
	      evalOnePiece<P == BLACK>(P, attacked.ptype(),
				       moved.ptype(),
				       new_mask[P].test(attacked.number()),
				       result);
	      attack_new_mask.reset(p.number());
	    }
	    PieceMask gone = attack_old_mask & (~attack_new_mask);
	    while (gone.any())
	    {
	      const Piece attacking = state.getPieceOf(gone.takeOneBit());
	      evalOnePiece<P != BLACK>(P, attacked.ptype(),
				       attacking.ptype(),
				       effected_mask[P].test(attacked.number()),
				       result);
	    }
	    PieceMask added = (~attack_old_mask) & attack_new_mask;
	    while (added.any())
	    {
	      const Piece attacking = state.getPieceOf(added.takeOneBit());
	      evalOnePiece<P == BLACK>(P, attacked.ptype(),
				       attacking.ptype(),
				       new_mask[P].test(attacked.number()),
				       result);
	    }

	    attacked_mask[attacked.number()] = state.getEffect(attacked.position()) & state.getOnBoardMask(PlayerTraits<P>::opponent);
	  }
	}

	static CArray<CArray<int, 1024>, 3> table;
      };

      class PtypeCount
      {
      public:
	enum { ONE_DIM = 160, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static void eval(const CArray2d<int, 2, PTYPE_SIZE> &ptype_count,
			 const CArray2d<int, 2, PTYPE_SIZE> &ptype_board_count,
			 CArray<int, EvalStages> &out);
	static void evalWithUpdateBang(
	  Move last_move,
	  CArray2d<int, 2, PTYPE_SIZE> &ptype_count,
	  CArray2d<int, 2, PTYPE_SIZE> &ptype_board_count,
	  CArray<int, EvalStages> &last_value_and_out);
      private:
	static int indexCount(Ptype ptype, int count)
	{
	  return unpromote(ptype) + isPromoted(ptype) ? 40 : 0 +
	    count - 1;
	}
	static int indexBoardCount(Ptype ptype, int count)
	{
	  return unpromote(ptype) + isPromoted(ptype) ? 40 : 0 + 80 +
	    count - 1;
	}
	template <int Sign>
	static void adjust(int index, CArray<int, EvalStages> &value)
	{
	  value[0] += table[0][index] * Sign;
	  value[1] += table[1][index] * Sign;
	  value[EndgameIndex] += table[EndgameIndex][index] * Sign;
	}
	static CArray<CArray<int, 160>,NStages> table;
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_MINORPIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
