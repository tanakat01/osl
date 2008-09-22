/* king8.h
 */

#ifndef EVAL_EXPERIMENTAL_KING8_H
#define EVAL_EXPERIMENTAL_KING8_H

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
      protected:
	static int index(const Direction dir, EffectState state)
	{
	  return dir * 4 + state;
	}
      };
      template <bool Opening>
      class King8EffectEmptyPosition : public King8EffectBase
      {
	static table_t table;
      public:
	static void setUp(const Weights &weights);
	static const CArray<int,2> eval(const osl::state::NumEffectState &state)
	{
	  return King8EffectEmptyPosition<Opening>::template evalCommon<MakeEffectStateSimple>(state, table);
	}
	static const CArray<int,2> evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
						  const CArray<int,2>& last_value)
	{
	  return King8EffectEmptyPosition<Opening>::template evalWithUpdateCommon<MakeEffectStateSimple>
	    (new_state, last_move, last_value, table);
	}
      protected:
	struct MakeEffectStateSimple;
      };

      struct King8EffectEmptyPositionOpening
	: public King8EffectEmptyPosition<true>
      {
      };
      struct King8EffectEmptyPositionEnding
	: public King8EffectEmptyPosition<false>
      {
      };

      template <bool Opening>
      class King8EffectDefensePosition
	: public King8EffectBase
      {
	static CArray<int, 32> table;
      public:
	static void setUp(const Weights &weights);
	static const CArray<int,2> eval(const osl::state::NumEffectState &state)
	{
	  return King8EffectEmptyPosition<Opening>::template evalCommon<MakeEffectStateDefense>(state, table);
	}
	static const CArray<int,2> evalWithUpdate(const osl::state::NumEffectState &new_state, Move last_move, 
						  const CArray<int,2>& last_value)
	{
	  return King8EffectEmptyPosition<Opening>::template evalWithUpdateCommon<MakeEffectStateDefense>
	    (new_state, last_move, last_value, table);
	}
      protected:
	struct MakeEffectStateDefense;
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

      template <bool Opening>
      class KingXBlocked
      {
      public:
	enum { DIM = 10 };
	static void setUp(const Weights &weights);
	static int eval(const osl::state::NumEffectState &state);
	template <osl::Player P>
	static int index(const NumEffectState &state, Position king, int diff);
	template <osl::Player P>
	static bool isBlocked(const NumEffectState &state,
			      int diff);
      private:
	static CArray<int, 10> table;
      };

      class KingXBlockedOpening : public KingXBlocked<true>
      {
      };
      class KingXBlockedEnding : public KingXBlocked<false>
      {
      };

      template <bool Opening>
      class AnagumaEmpty
      {
      public:
	enum { DIM = 4 };
	static void setUp(const Weights &weights);
	static int eval(const osl::state::NumEffectState &state);
	static int index(const NumEffectState &state, Position king,
			 Position target);
	template <osl::Player Defense>
	static int evalOne(const NumEffectState &state);
      private:
	static CArray<int, 4> table;
      };
      class AnagumaEmptyOpening : public AnagumaEmpty<true>
      {
      };
      class AnagumaEmptyEnding : public AnagumaEmpty<false>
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
