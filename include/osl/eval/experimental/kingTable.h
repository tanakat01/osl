/* kingTable.h
 */

#ifndef EVAL_EXPERIMENTAL_KINGTABLE_H
#define EVAL_EXPERIMENTAL_KINGTABLE_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/midgame.h"
#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/misc/carray3d.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      struct KingPieceRelative
      {
	typedef CArray2d<int, PTYPE_SIZE, 17 * 9> table_t;
	static int index(const NumEffectState &,
			 Player owner,
			 const Position position,
			 Position king)
	{
	  return std::abs(position.x() - king.x()) * 17 +
	    (owner == BLACK ? (king.y() - position.y()) :
	     (position.y() - king.y())) + 8;
	}
	static int index(const NumEffectState &state,
			 Player owner,
			 const Position position,
			 bool same_king)
	{
	  const Position king = state.getKingPosition(
	    same_king ? owner : alt(owner));
	  return index(state, owner, position, king);
	}
	static int index(const NumEffectState &state,
			 PtypeO ptypeo,
			 const Position position,
			 bool same_king)
	{
	  return index(state, getOwner(ptypeo), position, same_king);
	}
	static int index(const NumEffectState &state,
			 const Piece piece,
			 bool same_king)
	{
	  return index(state, piece.owner(), piece.position(), same_king);
	}
	enum { DIM = ((osl::PTYPE_MAX - osl::PTYPE_PIECE_MIN + 1) *
		      (17 * 9)) * 2};
	enum { TABLE_DIM = DIM / 2};
	static void setUp(const Weights &weights, table_t& attack, table_t& defense);
	static int eval(const NumEffectState &state, const table_t&, const table_t&);
	static int evalWithUpdate(const NumEffectState &state,
				  Move moved, int last_value,
				  const table_t&, const table_t&);

	template <int Sign> 
	static void adjust(Ptype ptype, int index_attack, int index_defense, CArray<int,EvalStages>& value);
	static CArray<int,EvalStages> eval(const NumEffectState &state);
	static CArray<int,EvalStages> evalWithUpdate(const NumEffectState &state, Move moved, 
						     const CArray<int, EvalStages>& last_values);
	template <Player P>
	static CArray<int,EvalStages> evalWithUpdateMain(const NumEffectState &state, Move moved, 
							 const CArray<int, EvalStages>& last_values);
      };

      template <int Stage>
      struct KingPieceRelativeStage : public KingPieceRelative
      {
	static table_t attack_table, defense_table;
	static int eval(const NumEffectState &state)
	{
	  return KingPieceRelative::eval(state, attack_table, defense_table);
	}
	static int evalWithUpdate(const NumEffectState &state,
				  Move moved, int last_value)
	{
	  return KingPieceRelative::evalWithUpdate(state, moved, last_value,
						   attack_table, defense_table);
	}
	static void setUp(const Weights &weights) { KingPieceRelative::setUp(weights, attack_table, defense_table); }
      };
      struct KingPieceRelativeOpening : public KingPieceRelativeStage<0>
      {
      };
      struct KingPieceRelativeMidgame : public KingPieceRelativeStage<1>
      {
      };
      struct KingPieceRelativeEnding : public KingPieceRelativeStage<2>
      {
      };

      class KingPieceRelativeNoSupport
      {
      public:
	enum { ONE_DIM = 4284, DIM = ONE_DIM * EvalStages };
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static CArray<int, EvalStages> evalWithUpdate(
	  const NumEffectState &state,
	  Move moved,
	  const CArray<PieceMask, 2> &effected_mask,
	  const CArray<int, EvalStages> &last_values);
	static void setUp(const Weights &weights);
	template <int Sign>
	static void adjust(int attack, int defense, CArray<int, EvalStages>& out);
      private:
	static int index(const Player player, const Position king,
			 const Ptype ptype, const Position pos)
	{
	  const int x = std::abs(pos.x() - king.x());
	  const int y = (king.y() - pos.y()) *
	    (player == osl::BLACK ? 1 : -1) + 8;
	  return (ptype - osl::PTYPE_PIECE_MIN) * 17 * 9 + (x * 17 + y);
	}
	static int index(const Player player, const Position king,
			 const Piece piece)
	{
	  return index(player, king, piece.ptype(), piece.position());
	}
	static CArray<CArray<int, ONE_DIM>,NStages> table;
      };

      struct PtypeYY
      {
	enum { ONE_DIM = 2592, DIM = ONE_DIM * EvalStages};
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static CArray<int, EvalStages> evalWithUpdate(
	  const NumEffectState& state,
	  Move moved,
	  const CArray<int, EvalStages> &last_values);
	static CArray<CArray<int, 2592>,NStages> table;
	template <int Sign>
	static void adjust(int black, int white, CArray<int, EvalStages> &out);
      private:
	template <Player KingPlayer>
	static int index(const Piece p, const Position king)
	{
	  return index<KingPlayer>(p.ptypeO(), p.position(), king);
	}

	template <Player KingPlayer>
	static int index(const PtypeO ptypeO, const Position position,
			 const Position king)
	{
	  const int king_y = (KingPlayer == BLACK ? king.y() : 10 - king.y());
	  const int piece_y = (KingPlayer == BLACK ? position.y() :
			       10 - position.y());
	  return (king_y - 1) * 9 * 32 + (piece_y - 1) * 32 +
	    (KingPlayer == BLACK ? ptypeO :
	     newPtypeO(alt(getOwner(ptypeO)), getPtype(ptypeO))) - PTYPEO_MIN;
	}
      };

      class King25Effect
      {
      private:
	static void countEffectAndPieces(const osl::state::NumEffectState &state,
					 const osl::Player attack,
					 int &effect,
					 int &piece);
	static int index(int effect, int piece_count);
      public:
	enum { DIM = 17 * 128 };
	static CArray<int, DIM> table;
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };

      class King25EffectBoth
      {
      private:
	static int index(int effect, int piece_count)
	{
	  return effect + 128 * piece_count;
	}
      public:
	template <Player Attack>
	static void countEffectAndPiecesBoth(
	  const osl::state::NumEffectState &state,
	  PieceMask& effect25,
	  PieceMask& effect_supported,
	  int &attack_effect,
	  int &attack_piece,
	  int &defense_effect,
	  int &defence_piece,
	  int &attack_piece_supported);
	enum { DIM = 17 * 128 * 2};
	static CArray<int, DIM/2> attack_table;
	static CArray<int, DIM/2> defense_table;
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &,
			int black_attack_effect, int black_attack_piece,
			int white_attack_effect, int white_attack_piece,
			int black_defense_effect, int black_defense_piece,
			int white_defense_effect, int white_defense_piece)
	{
	  return attack_table[index(black_attack_effect, black_attack_piece)] -
	    attack_table[index(white_attack_effect, white_attack_piece)] +
	    defense_table[index(black_defense_effect, black_defense_piece)] -
	    defense_table[index(white_defense_effect, white_defense_piece)];
	}
      };

      template <int N>
      class King25EffectCount
      {
      private:
	static int index(int effect, int piece_count)
	{
	  return effect + 128 * piece_count;
	}
      public:
	enum { DIM = 17 * 128};
	static CArray<int, 17 * 128> table;
	static void setUp(const Weights &weights)
	{
	  for (size_t i = 0; i < weights.dimension(); ++i)
	  {
	    table[i] = weights.value(i);
	  }
	}
	static int eval(const NumEffectState &,
			int black_effect, int black_piece,
			int white_effect, int white_piece)
	{
	  return table[index(black_effect, black_piece)] -
	    table[index(white_effect, white_piece)];
	}
      };

      class King25EffectAttack : public King25EffectCount<-1>
      {
      };
      class King25EffectDefenseOpening : public King25EffectCount<0>
      {
      };
      class King25EffectDefenseMidgame : public King25EffectCount<1>
      {
      };
      class King25EffectDefenseEnding : public King25EffectCount<2>
      {
      };

      template <int N>
      class King25EffectCountY
      {
      private:
	static int index(int king_y, int effect, int piece_count)
	{
	  return effect + 128 * piece_count + (king_y - 1) * 128 * 17;
	}
      public:
	enum { DIM = 17 * 128 * 9};
	static CArray<int, 17 * 128 * 9> table;
	static void setUp(const Weights &weights)
	{
	  for (size_t i = 0; i < weights.dimension(); ++i)
	  {
	    table[i] = weights.value(i);
	  }
	}
	static int eval(const NumEffectState &state,
			int black_effect, int black_piece,
			int white_effect, int white_piece)
	{
	  // ugly hack.  -1 is attack.  0 >= is defense
	  if (N < 0)
	    return table[index(10 - state.getKingPosition<WHITE>().y(),
			       black_effect, black_piece)] -
	      table[index(state.getKingPosition<BLACK>().y(),
			  white_effect, white_piece)];
	  else
	    return table[index(state.getKingPosition<BLACK>().y(),
			       black_effect, black_piece)] -
	      table[index(10 - state.getKingPosition<WHITE>().y(),
			  white_effect, white_piece)];
	}
      };

      class King25EffectYAttack : public King25EffectCountY<-1>
      {
      };
      class King25EffectYDefenseOpening : public King25EffectCountY<0>
      {
      };
      class King25EffectYDefenseMidgame : public King25EffectCountY<1>
      {
      };
      class King25EffectYDefenseEnding : public King25EffectCountY<2>
      {
      };

      class King25EffectY
      {
      public:
	enum { DIM = 17 * 128 * 2 * 9};
      private:
	static int index(int king_y, int effect, int piece_count)
	{
	  return effect + 128 * piece_count + (king_y - 1) * 128 * 17;
	}
	static CArray<int, DIM/2> attack_table;
	static CArray<int, DIM/2> defense_table;
      public:
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state,
			int black_attack_effect, int black_attack_piece,
			int white_attack_effect, int white_attack_piece,
			int black_defense_effect, int black_defense_piece,
			int white_defense_effect, int white_defense_piece)
	{
	  return attack_table[index(10 - state.getKingPosition<WHITE>().y(),
				    black_attack_effect, black_attack_piece)] -
	    attack_table[index(state.getKingPosition<BLACK>().y(),
			       white_attack_effect, white_attack_piece)] +
	    defense_table[index(state.getKingPosition<BLACK>().y(),
				black_defense_effect, black_defense_piece)] -
	    defense_table[index(10 - state.getKingPosition<WHITE>().y(),
				white_defense_effect, white_defense_piece)];
	}
      };

      class King25Effect2
      {
      public:
	enum { ONE_DIM = 17 * 13 * 64, DIM = ONE_DIM * EvalStages };
      private:
	static int index(int effect, int piece_count,
			 int stand_count)
	{
	  return (effect + 64 * piece_count) * 13 + stand_count;
	}
	static CArray<CArray<int, ONE_DIM>, 3> table;
      public:
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(
	  const NumEffectState &state,
	  int black_attack_effect, int black_attack_piece,
	  int white_attack_effect, int white_attack_piece,
	  int black_stand_count, int white_stand_count)
	{
	  const int black_index = index(black_attack_effect,
					black_attack_piece,
					black_stand_count);
	  const int white_index = index(white_attack_effect,
					white_attack_piece,
					white_stand_count);
	  CArray<int, EvalStages> result =
	    {{
		table[0][black_index] - table[0][white_index],
		table[1][black_index] - table[1][white_index],
		table[2][black_index] - table[2][white_index],
	      }};
	  return result;
	}
      };
      class King25EffectY2
      {
      public:
	enum { ONE_DIM = 17 * 13 * 64 * 9, DIM = ONE_DIM * EvalStages };
      private:
	static int index(int king_y, int effect, int piece_count,
			 int stand_count)
	{
	  return ((effect + 64 * piece_count) * 13 + stand_count) * 9 +
	    (king_y - 1);
	}
	static CArray<CArray<int, ONE_DIM>, EvalStages> table;
      public:
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(
	  const NumEffectState &state,
	  int black_attack_effect, int black_attack_piece,
	  int white_attack_effect, int white_attack_piece,
	  int black_stand_count, int white_stand_count)
	{
	  const int black_index = index(10 - state.getKingPosition<WHITE>().y(),
					black_attack_effect, black_attack_piece,
					black_stand_count);
	  const int white_index = index(state.getKingPosition<BLACK>().y(),
					white_attack_effect, white_attack_piece,
					white_stand_count);
	  CArray<int, EvalStages> result =
	    {{
		table[0][black_index] - table[0][white_index],
		table[1][black_index] - table[1][white_index],
		table[2][black_index] - table[2][white_index],
	      }};
	  return result;
	}
      };
      class King25EffectSupported
      {
      public:
	enum { ONE_DIM = 17 * 17, DIM = ONE_DIM * EvalStages };
      private:
	static int index(int piece_count, int supported)
	{
	  return supported * 17 + piece_count;
	}
	static CArray<CArray<int, ONE_DIM>, 3> table;
      public:
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(
	  int black_attack_piece,
	  int white_attack_piece,
	  int black_attack_supported_piece, int white_attack_supported_piece)
	{
	  const int black_index = index(black_attack_piece,
					black_attack_supported_piece);
	  const int white_index = index(white_attack_piece,
					white_attack_supported_piece);
	  CArray<int, EvalStages> result =
	    {{
		table[0][black_index] - table[0][white_index],
		table[1][black_index] - table[1][white_index],
		table[2][black_index] - table[2][white_index],
	      }};
	  return result;
	}
      };
      class King25EffectSupportedY
      {
      public:
	enum { ONE_DIM = 17 * 17 * 9, DIM = ONE_DIM * EvalStages };
      private:
	static int index(int piece_count, int supported, int y)
	{
	  return (supported * 17 + piece_count) * 9 + y - 1;
	}
	static CArray<CArray<int, ONE_DIM>, 3> table;
      public:
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(
	  int black_attack_piece,
	  int white_attack_piece,
	  int black_attack_supported_piece, int white_attack_supported_piece,
	  int black_king_y, int white_king_y)
	{
	  const int black_index = index(black_attack_piece,
					black_attack_supported_piece,
					10 - white_king_y);
	  const int white_index = index(white_attack_piece,
					white_attack_supported_piece,
					black_king_y);
	  CArray<int, EvalStages> result =
	    {{
		table[0][black_index] - table[0][white_index],
		table[1][black_index] - table[1][white_index],
		table[2][black_index] - table[2][white_index],
	      }};
	  return result;
	}
      };
      struct King25EmptyPositionNoEffect
      {
	enum { DIM = 3 * 5 };
	template <Player defense>
	static int evalOne(const NumEffectState &state, const CArray<int, 15>& table);
	template <Player defense>
	static std::pair<int,int> evalOne(const NumEffectState &state, const CArray<int, 15>& opening, const CArray<int, 15>& ending);
	static std::pair<CArray<int,2>, CArray<int,2> >
	eval(const NumEffectState &state, const CArray<int, 15>& opening, const CArray<int, 15>& ending);
	static std::pair<CArray<int,2>, CArray<int,2> >
	evalWithUpdate(const NumEffectState &state, Move last_move,
		       const CArray<int, 15>& opening, const CArray<int, 15>& ending,
		       const CArray<int,2>& last_opening_value, const CArray<int,2>& last_ending_value);
	static int index(int rel_x, int rel_y)
	{
	  return (rel_y + 2) * 3 + std::abs(rel_x);
	}
	static void setUpBase(const Weights &weigths, CArray<int, 15>& table);
      };

      class King25EmptyPositionNoEffectOpening
	: public King25EmptyPositionNoEffect
      {
	static CArray<int, 15> table;
      public:
	static void setUp(const Weights &weigths) { setUpBase(weigths, table); }
	static const CArray<int,2> eval(const NumEffectState &state);
	static const CArray<int, 15>& weights() { return table; }
      };

      class King25EmptyPositionNoEffectEnding
	: public King25EmptyPositionNoEffect
      {
	static CArray<int, 15> table;
      public:
	static void setUp(const Weights &weigths) { setUpBase(weigths, table); }
	static const CArray<int,2> eval(const NumEffectState &state);
	static const CArray<int, 15>& weights() { return table; }
      };

      template <bool Opening>
      class King25EmptyAbs
      {
      public:
	enum { DIM = 5 * 5 * 5 * 9 };
      private:
	static CArray<int, 1125> table;
	template <Player player>
	static int index(Position king,
			 Position target);
	static int index(Position king,
			 Position target, Player player) {
	  if (player == BLACK)
	    return index<BLACK>(king, target);
	  else
	    return index<WHITE>(king, target);
	}
	template <Player Defense>
	static int evalOne(const osl::state::NumEffectState &state);
      public:
	static int evalWithUpdate(
	  const NumEffectState &state, osl::Move moved,
	  int last_value);
	static void setUp(const Weights &weigths);
	static int eval(const osl::state::NumEffectState &state);
      };

      class King25EmptyAbsOpening : public King25EmptyAbs<true>
      {
      };
      class King25EmptyAbsEnding : public King25EmptyAbs<false>
      {
      };

      enum EffectState
      {
	NO_ATTACK_DEFENSE_0,
	NO_ATTACK_DEFENSE_1,
	NO_ATTACK_DEFENSE_2,
	ATTACK_DIFF_N2,
	ATTACK_DIFF_N1,
	ATTACK_DIFF_0,
	ATTACK_DIFF_1,
	ATTACK_DIFF_2,
	STATE_MAX, // 8
      };
      template <int Stage>
      class King25EffectEach
      {
      public:
	enum { DIM = 5 * 3 * STATE_MAX * 3 };
      private:
	static CArray<int, 5 * 3 * 8 * 3> table;
	template <Player Defense>
	static EffectState effectState(const NumEffectState &state,
				       Position target);
	template <Player Defense>
	static int index(const NumEffectState &state, Position king,
			 Position target);
	template <osl::Player Defense>
	static int evalOne(const NumEffectState &state);
      public:
	static void setUp(const Weights &weigths);
	static int eval(const NumEffectState &state);
      };

      class King25EffectEachOpening : public King25EffectEach<0>
      {
      };
      class King25EffectEachMidgame : public King25EffectEach<1>
      {
      };
      class King25EffectEachEnding : public King25EffectEach<2>
      {
      };

      class King25EffectEachBothOpening
      {
      public:
	enum { DIM = 5 * 3 * STATE_MAX * 3 };
	static void setUp(const Weights &weigths);
      };
      class King25EffectEachBothMidgame
      {
      public:
	enum { DIM = 5 * 3 * STATE_MAX * 3 };
	static void setUp(const Weights &weigths);
      };
      class King25EffectEachBothEnding
      {
      public:
	enum { DIM = 5 * 3 * STATE_MAX * 3 };
	static void setUp(const Weights &weigths);
      };

      class King25EffectEachBoth
      {
	enum EffectState
	{
	  NO_ATTACK_DEFENSE_0,
	  NO_ATTACK_DEFENSE_1,
	  NO_ATTACK_DEFENSE_2,
	  ATTACK_DIFF_N2,
	  ATTACK_DIFF_N1,
	  ATTACK_DIFF_0,
	  ATTACK_DIFF_1,
	  ATTACK_DIFF_2,
	  STATE_MAX, // 8
	};
	friend class King25EffectEachBothOpening;
	friend class King25EffectEachBothMidgame;
	friend class King25EffectEachBothEnding;
	friend class King25EffectEachXY;
	friend class King25EffectEachKXY;
      private:
	static CArray<CArray<int, 5 * 3 * 8 * 3>,NStages> table;
	static CArray<CArray<int, 3000>,NStages> x_table;
	static CArray<CArray<int, 3240>,NStages> y_table;
	static CArray<CArray<int, 27000>,NStages> xy_table;
	static CArray<int, 256> effect_state_table;
	template <Player Defense>
	static int effectStateIndex3(const NumEffectState &state,
				     Position target);
	template <Player Defense>
	static void index(const NumEffectState &state, 
			  Position target,
			  int &index_x, int &index_y, int &index_xy,
			  int rel_x, int rel_y, int king_x, int king_y, int x_diff
	  );
	template <osl::Player Defense>
	static void evalOne(const NumEffectState &state,
			    CArray<int,EvalStages>& out);
      public:
	static void eval(const NumEffectState &state,
			 CArray<CArray<int, EvalStages>, 2> &out);
	static void
	evalWithUpdate(const NumEffectState &state, Move last_move,
		       CArray<CArray<int, EvalStages>, 2> & values);
      };

      class King25EffectEachXY
      {
      public:
	enum { X_DIM = 3000, Y_DIM = 3240, DIM = (X_DIM + Y_DIM) * EvalStages};
	static void setUp(const Weights &weigths);
      };

      class King25EffectEachKXY
      {
      public:
	enum { ONE_DIM = 27000, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weigths);
      };

      class King3Pieces
      {
	friend class King3PiecesXY;
      public:
	enum { ONE_DIM = 3072, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static CArray<int, EvalStages> evalWithUpdate(const NumEffectState &state,
						      Move last_move,
						      const CArray<int, EvalStages> &last_value);
      private:
	enum Direction
	{
	  HORIZONTAL = 0,
	  VERTICAL,
	  DIAGONAL,
	};
	template <Player King, Direction Dir>
	static int index(PtypeO p1, PtypeO p2)
	{
	  if (King == WHITE)
	  {
	    if (isPiece(p1))
	      p1 = newPtypeO(alt(getOwner(p1)), getPtype(p1));
	    if (isPiece(p2))
	      p2 = newPtypeO(alt(getOwner(p2)), getPtype(p2));
	  }
	  return ptypeOIndex(p1) * 32 + ptypeOIndex(p2) + 1024 * Dir;
	}
	template <Player King, Direction Dir>
	static int indexY(const Position king_position,
			  PtypeO p1, PtypeO p2)
	{
	  if (King == WHITE)
	  {
	    if (isPiece(p1))
	      p1 = newPtypeO(alt(getOwner(p1)), getPtype(p1));
	    if (isPiece(p2))
	      p2 = newPtypeO(alt(getOwner(p2)), getPtype(p2));
	  }
	  const int king_y = (King == BLACK ? king_position.y() :
			      10 - king_position.y());
	  return ptypeOIndex(p1) * 32 + ptypeOIndex(p2) + 1024 * Dir
	    + (king_y - 1) * 32 * 32 * 3;
	}
	template <Player King, Direction Dir>
	static int indexX(const Position king_position,
			  PtypeO p1, PtypeO p2)
	{
	  if (King == WHITE)
	  {
	    if (isPiece(p1))
	      p1 = newPtypeO(alt(getOwner(p1)), getPtype(p1));
	    if (isPiece(p2))
	      p2 = newPtypeO(alt(getOwner(p2)), getPtype(p2));
	  }
	  const int king_x = (king_position.x() > 5 ? 10 - king_position.x() :
			      king_position.x());
	  if (Dir == HORIZONTAL &&
	      ((King == BLACK && king_position.x() >= 6) ||
	       (King == WHITE && king_position.x() <= 4)))
	  {
	    PtypeO tmp = p1;
	    p1 = p2; p2 = tmp;
	  }
	  return ptypeOIndex(p1) * 32 + ptypeOIndex(p2) + 1024 * Dir
	    + (king_x - 1) * 32 * 32 * 3;
	}
	static int stageValue(int s, int vertical_index, int horizontal_index,
			      int diagonal_index1, int diagonal_index2,
			      int vertical_index_x,  int horizontal_index_x,
			      int diagonal_index1_x, int diagonal_index2_x,
			      int vertical_index_y , int horizontal_index_y,
			      int diagonal_index1_y, int diagonal_index2_y) 
	{
	  return table[s][vertical_index] + table[s][horizontal_index] +
	    table[s][diagonal_index1] + table[s][diagonal_index2] +
	    x_table[s][vertical_index_x] + x_table[s][horizontal_index_x] +
	    x_table[s][diagonal_index1_x] + x_table[s][diagonal_index2_x] +
	    y_table[s][vertical_index_y] + y_table[s][horizontal_index_y] +
	    y_table[s][diagonal_index1_y] + y_table[s][diagonal_index2_y];
	}
	
	template <Player King>
	static void evalOne(const NumEffectState &state,
			    CArray<int, EvalStages> &result);
	static CArray<CArray<int, 3072>,NStages> table;
	static CArray<CArray<int, 15360>,NStages> x_table;
	static CArray<CArray<int, 27648>,NStages> y_table;
      };

      class King3PiecesXY
      {
      public:
	enum
	{
	  X_DIM = 32 * 32 * 3 * 5,
	  Y_DIM = 32 * 32 * 3 * 9,
	  ONE_DIM = X_DIM + Y_DIM,
	  DIM = ONE_DIM * EvalStages,
	};
	static void setUp(const Weights &weights);
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_KINGTABLE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
