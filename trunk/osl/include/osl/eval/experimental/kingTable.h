/* kingTable.h
 */

#ifndef EVAL_EXPERIMENTAL_PIECEAVL_H
#define EVAL_EXPERIMENTAL_PIECEAVL_H

#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/misc/carray3d.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/experimental/weights.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template <int N>
      class KingPieceRelative
      {
      private:
	static CArray2d<int, PTYPE_SIZE, 17 * 9> attack_table;
	static CArray2d<int, PTYPE_SIZE, 17 * 9> defense_table;
	int index(const NumEffectState &state,
		  const PtypeO ptypeO,
		  const Position position,
		  bool same_king) const
	{
	  const Position king = state.getKingPosition(
	    same_king ? getOwner(ptypeO) : alt(getOwner(ptypeO)));
	  return std::abs(position.x() - king.x()) * 17 +
	    (getOwner(ptypeO) == BLACK ? (king.y() - position.y()) :
	     (position.y() - king.y())) + 8;
	}
	int index(const NumEffectState &state,
		  const Piece piece,
		  bool same_king) const
	{
	  return index(state, piece.ptypeO(), piece.position(), same_king);
	}
      public:
	enum { DIM = ((osl::PTYPE_MAX - osl::PTYPE_PIECE_MIN + 1) *
		      (17 * 9)) * 2};
	enum { TABLE_DIM = DIM / 2};
	KingPieceRelative() { };
	static void setUp(const Weights &weights);
	int eval(const NumEffectState &state) const;
	int evalWithUpdate(const NumEffectState &state,
			   Move moved, int last_value) const;
      };

      class KingPieceRelativeOpening : public KingPieceRelative<0>
      {
      public:
	KingPieceRelativeOpening() : KingPieceRelative<0>() { }
      };
      class KingPieceRelativeEnding : public KingPieceRelative<1>
      {
      public:
	KingPieceRelativeEnding() : KingPieceRelative<1>() { }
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
	  int &attack_effect,
	  int &attack_piece,
	  int &defense_effect,
	  int &defence_piece);
	enum { DIM = 17 * 128 * 2};
	static CArray<int, DIM/2> attack_table;
	static CArray<int, DIM/2> defense_table;
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state,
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

      template <bool Opening>
      class King25EmptyPositionNoEffect
      {
      public:
	enum { DIM = 3 * 5 };
      private:
	static CArray<int, 15> table;
	template <Player defense>
	static int evalOne(const NumEffectState &state);
	static int index(int rel_x, int rel_y)
	{
	  return (rel_y + 2) * 3 + std::abs(rel_x);
	}
      public:
	static void setUp(const Weights &weigths);
	static int eval(const NumEffectState &state);
      };

      class King25EmptyPositionNoEffectOpening
	: public King25EmptyPositionNoEffect<true>
      {
      };

      class King25EmptyPositionNoEffectEnding
	: public King25EmptyPositionNoEffect<false>
      {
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

      template <bool Opening>
      class King25EffectEach
      {
      public:
	enum { DIM = 5 * 3 * 9 * 3 };
      private:
	static CArray<int, 5 * 3 * 9 * 3> table;
	template <Player Defense>
	static int index(const NumEffectState &state, Position king,
			 Position target);
	template <osl::Player Defense>
	static int evalOne(const NumEffectState &state);
      public:
	static void setUp(const Weights &weigths);
	static int eval(const NumEffectState &state);
      };

      class King25EffectEachOpening : public King25EffectEach<true>
      {
      };
      class King25EffectEachEnding : public King25EffectEach<false>
      {
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIECEAVL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
