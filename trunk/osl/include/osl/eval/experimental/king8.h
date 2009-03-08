/* king8.h
 */

#ifndef EVAL_EXPERIMENTAL_KING8_H
#define EVAL_EXPERIMENTAL_KING8_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/evalStagePair.h"
#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class King8Effect
      {
      public:
	enum { DIM = 32 + 32 + 288 + 288 };
	static void setUp(const Weights &weights);
	static int eval(const osl::state::NumEffectState &state);
      private:
	enum EffectState
	{
	  NOT_EMPTY = -1,
	  NO_EFFECT = 0,
	  LESS_EFFECT,
	  MORE_EFFECT,
	  MORE_EFFECT_KING_ONLY
	};
	static CArray<int, 32> empty_table;
	static CArray<int, 32> defense_table;
	static CArray<int, 288> empty_y_table;
	static CArray<int, 288> defense_y_table;
	static int index(const Direction dir,
			 EffectState state);
	static int indexY(Piece king,
			  const Direction dir,
			  EffectState state);
	static void effectState(const NumEffectState &state,
				const Player defense,
				const Direction dir,
				EffectState &empty,
				EffectState &/*defense*/);
      };


      class King8EffectBase
      {
      public:
	enum { DIM = 32 };
	typedef CArray<int, 32> table_t;
	enum EffectState
	{
	  NOT_EMPTY = -1,
	  NO_EFFECT = 0,
	  LESS_EFFECT,
	  MORE_EFFECT,
	  MORE_EFFECT_KING_ONLY
	};
	template <class MakeEffectState>
	static const CArray<int,2> evalCommon(const osl::state::NumEffectState &state, const table_t&);
	template <class MakeEffectState>
	static const CArray<int,2> evalWithUpdateCommon(const osl::state::NumEffectState &new_state, Move last_move, 
							const CArray<int,2>& last_value, const table_t&);

	template <class MakeEffectState>
	static std::pair<CArray<int,2>, CArray<int,2> >
	evalWithUpdateCommon(const NumEffectState &new_state, Move last_move, 
			     const CArray<int,2>& last_value_opening, const CArray<int,2>& last_value_ending, 
			     const table_t&, const table_t&);

	struct MakeEffectStateSimple;
	struct MakeEffectStateDefense;
      protected:
	static int index(const Direction dir, EffectState state)
	{
	  return dir * 4 + state;
	}
      };
      class King8EffectEmptyPositionBoth;
      template <bool Opening>
      class King8EffectEmptyPosition : public King8EffectBase
      {
	friend class King8EffectEmptyPositionBoth;
	static table_t table;
      public:
	static void setUp(const Weights &weights);
	static const CArray<int,2> eval(const osl::state::NumEffectState &state);
	static const CArray<int,2> evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
						  const CArray<int,2>& last_value);
      };

      struct King8EffectEmptyPositionBoth : public King8EffectBase
      {
	static std::pair<CArray<int,2>, CArray<int,2> >
	evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
		       const CArray<int,2>& last_value_opening,
		       const CArray<int,2>& last_value_ending);
      };
      struct King8EffectEmptyPositionOpening
	: public King8EffectEmptyPosition<true>
      {
      };
      struct King8EffectEmptyPositionEnding
	: public King8EffectEmptyPosition<false>
      {
      };

      class King8EffectDefensePositionBoth;
      template <bool Opening>
      class King8EffectDefensePosition
	: public King8EffectBase
      {
	friend class King8EffectDefensePositionBoth;
	static CArray<int, 32> table;
      public:
	static void setUp(const Weights &weights);
	static const CArray<int,2> eval(const osl::state::NumEffectState &state);
	static const CArray<int,2> evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
						  const CArray<int,2>& last_value);
      };
      struct King8EffectDefensePositionBoth : public King8EffectBase
      {
	static std::pair<CArray<int,2>, CArray<int,2> >
	evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
		       const CArray<int,2>& last_value_opening,
		       const CArray<int,2>& last_value_ending);
      };

      struct King8EffectDefensePositionOpening
	: public King8EffectDefensePosition<true>
      {
      };
      struct King8EffectDefensePositionEnding
	: public King8EffectDefensePosition<false>
      {
      };

      class King8EffectAll
      {
      public:
	enum { ONE_DIM = 32, DIM = 32 * 5 * 2};
      private:
	static CArray<int, ONE_DIM> base_table;
	static CArray<int, ONE_DIM> u_table;
	static CArray<int, ONE_DIM> d_table;
	static CArray<int, ONE_DIM> l_table;
	static CArray<int, ONE_DIM> r_table;
	static CArray<int, ONE_DIM> base_defense_piece_table;
	static CArray<int, ONE_DIM> u_defense_piece_table;
	static CArray<int, ONE_DIM> d_defense_piece_table;
	static CArray<int, ONE_DIM> l_defense_piece_table;
	static CArray<int, ONE_DIM> r_defense_piece_table;
      public:
	enum EffectState
	{
	  NOT_EMPTY = -1,
	  NO_EFFECT = 0,
	  LESS_EFFECT,
	  MORE_EFFECT,
	  MORE_EFFECT_KING_ONLY
	};
	static void setUp(const Weights &weights);
	King8EffectAll() { }
	static int eval(const osl::state::NumEffectState &state,
			PieceMask black_mask, PieceMask white_mask);
	static void effectState(const NumEffectState &state,
				const Player defense,
				const Direction dir,
				EffectState &empty,
				EffectState &/*defense*/);
	static int index(const Direction dir, EffectState state);
      };

      struct KingXBlockedBase
      {
	enum { DIM = 10 };
	typedef CArray<int, 10> table_t;
	static const CArray<int,2> eval(const NumEffectState &state,
					const table_t& table);
	template <osl::Player P>
	static int index(Position king, int diff);
	template <osl::Player P>
	static bool isBlocked(const NumEffectState &state,
			      int diff);
	static std::pair<CArray<int,2>,CArray<int,2> > 
	evalWithUpdate(const NumEffectState &new_state, Move last_move,
		       const CArray<int,2>& last_value_o,
		       const CArray<int,2>& last_value_e,
		       const table_t& table_o, const table_t& table_e);
      };
      class KingXBlockedBoth;
      template <int Stage>
      class KingXBlocked : public KingXBlockedBase
      {
	friend class KingXBlockedBoth;
	friend class KingXBlockedYBase;
      public:
	static void setUp(const Weights &weights);
	static const CArray<int,2> eval(const osl::state::NumEffectState &state)
	{
	  return KingXBlockedBase::eval(state, table);
	}
      private:
	static table_t table;
      };

      class KingXBlockedOpening : public KingXBlocked<0>
      {
      };
      class KingXBlockedMidgame : public KingXBlocked<1>
      {
      };
      class KingXBlockedEnding : public KingXBlocked<2>
      {
      };

      struct KingXBlockedYBase// : public KingXBlockedBase
      {
	enum { DIM = 90 };
	typedef CArray<int, 90> table_t;
	static const CArray<int,2> eval(const NumEffectState &state,
					const table_t& table);
	static void
	evalWithUpdateBang(const NumEffectState &state, Move laste_move,
			   EvalStagePair &last_values_and_out);
	template <osl::Player P>
	static int index(Position king, int diff);
      private:
	template <int Sign>
	static void adjust(int index, int index_y, CArray<int,EvalStages> &out);
      };

      template <int Stage>
      class KingXBlockedY : public KingXBlockedYBase
      {
	friend class KingXBlockedBoth;
	friend class KingXBlockedYBase;
      public:
	static void setUp(const Weights &weights);
	static const CArray<int,2> eval(const NumEffectState &state)
	{
	  return KingXBlockedYBase::eval(state, table);
	}
      private:
	static table_t table;
      };

      class KingXBlockedYOpening : public KingXBlockedY<0>
      {
      };
      class KingXBlockedYMidgame : public KingXBlockedY<1>
      {
      };
      class KingXBlockedYEnding : public KingXBlockedY<2>
      {
      };

      struct KingXBlockedBoth : public KingXBlockedBase
      {
	static void
	evalWithUpdateBang(const NumEffectState &new_state, Move last_move,
			   EvalStagePair& last_values_and_out);
      };

      class KingXBothBlocked
      {
	friend class KingXBlockedYBase;
      public:
	enum { ONE_DIM = 5, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
	static EvalStagePair eval(const NumEffectState &state);
      private:
	static CArray<CArray<int, ONE_DIM>,NStages> table;
	static int index(const Position king)
	{
	  const int x = king.x();
	  return (x > 5 ? 9 - x : x - 1);;
	}
	template <Player P>
	static int indexY(const Position king)
	{
	  const int x = king.x();
	  const int y = (P == BLACK ? king.y() : 10 - king.y());
	  return (y - 1) * 5 + (x > 5 ? 9 - x : x - 1);
	}
	template <int Sign>
	static void adjust(int index, int index_y, CArray<int,EvalStages> &out);
      };

      class KingXBothBlockedY
      {
	friend class KingXBlockedYBase;
	friend class KingXBothBlocked;
      public:
	enum { ONE_DIM = 5 * 9, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      private:
	static CArray<CArray<int, ONE_DIM>,NStages> table;
      };

      class KingXBlocked3
      {
	friend class KingXBlocked3Y;
      public:
	enum { ONE_DIM = 80, DIM = ONE_DIM * EvalStages };
	static CArray<int, EvalStages> eval(const NumEffectState &state);
	static void setUp(const Weights &weights);
      private:
	template <int Sign>
	static void adjust(int index, int index_y,
			   CArray<int, EvalStages> &result)
	{
	  result[0] += Sign * (table[0][index] + y_table[0][index_y]);
	  result[1] += Sign * (table[1][index] + y_table[1][index_y]);
	  result[EndgameIndex] += Sign * (table[EndgameIndex][index] +
					  y_table[EndgameIndex][index_y]);
	}
	template <Player P>
	static int index(const Position king, bool is_l,
		  bool u_blocked, bool opp_u_blocked, bool opp_blocked)
	{
	  int x = king.x();
	  if (x >= 6)
	  {
	    x = 10 - x;
	    if (P == BLACK)
	    {
	      is_l = !is_l;
	    }
	  }
	  else if (P == WHITE && x <= 4)
	  {
	    is_l = !is_l;
	  }
	  return x - 1 + 5 * (is_l ? 1 : 0 + 2 * (u_blocked ? 1 : 0 + 2 * (opp_u_blocked ? 1  : 0 + 2 * (opp_blocked ? 1 : 0))));
	}
	template <Player P>
	static int indexY(const Position king, bool is_l,
			  bool u_blocked, bool opp_u_blocked,
			  bool opp_blocked)
	{
	  int x = king.x();
	  const int y = (P == BLACK ? king.y() : 10 - king.y());
	  if (x >= 6)
	  {
	    x = 10 - x;
	    if (P == BLACK)
	    {
	      is_l = !is_l;
	    }
	  }
	  else if (P == WHITE && x <= 4)
	  {
	    is_l = !is_l;
	  }
	  return x - 1 + 5 * (y - 1 + 9 * (is_l ? 1 : 0 + 2 * (u_blocked ? 1 : 0 + 2 * (opp_u_blocked ? 1  : 0 + 2 * (opp_blocked ? 1 : 0)))));
	}
	static CArray<CArray<int, 80>, NStages> table;
	static CArray<CArray<int, 720>, NStages> y_table;
      };

      class KingXBlocked3Y
      {
      public:
	enum { ONE_DIM = 720, DIM = ONE_DIM * EvalStages };
	static void setUp(const Weights &weights);
      };

      template <int Stage>
      class AnagumaEmpty
      {
      public:
	enum { DIM = 4 };
	static void setUp(const Weights &weights);
	static int eval(const osl::state::NumEffectState &state);
	static int index(Position king, Position target);
	template <osl::Player Defense>
	static int evalOne(const NumEffectState &state);
      private:
	static CArray<int, 4> table;
      };
      class AnagumaEmptyOpening : public AnagumaEmpty<0>
      {
      };
      class AnagumaEmptyMidgame : public AnagumaEmpty<1>
      {
      };
      class AnagumaEmptyEnding : public AnagumaEmpty<2>
      {
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_KING8_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
