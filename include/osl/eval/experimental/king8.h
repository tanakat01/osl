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

      template <bool Opening>
      class King8EffectEmptyPosition
      {
      public:
	enum { DIM = 32 };
      private:
	static CArray<int, 32> table;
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
	King8EffectEmptyPosition() { }
	template <class MakeEffectState>
	int evalCommon(const osl::state::NumEffectState &state) const;
      protected:
	struct MakeEffectStateSimple;
	int index(const Direction dir, EffectState state) const
	{
	  return dir * 4 + state;
	}
      };

      class King8EffectEmptyPositionOpening
	: public King8EffectEmptyPosition<true>
      {
      public:
	King8EffectEmptyPositionOpening() : King8EffectEmptyPosition<true>() { }
	int eval(const osl::state::NumEffectState &state) const;
      };
      class King8EffectEmptyPositionEnding
	: public King8EffectEmptyPosition<false>
      {
      public:
	King8EffectEmptyPositionEnding() : King8EffectEmptyPosition<false>() { }
	int eval(const osl::state::NumEffectState &state) const;
      };

      template <bool Opening>
      class King8EffectDefensePosition
	: public King8EffectEmptyPosition<Opening>
      {
	static CArray<int, 32> table;
      public:
	static void setUp(const Weights &weights);
	King8EffectDefensePosition() : King8EffectEmptyPosition<Opening>() { }
	int eval(const osl::state::NumEffectState &state) const
	{
	  return this->template evalCommon<MakeEffectStateDefense>(state);
	}
      protected:
	struct MakeEffectStateDefense;
      };

      class King8EffectDefensePositionOpening
	: public King8EffectDefensePosition<true>
      {
      public:
	King8EffectDefensePositionOpening() : King8EffectDefensePosition<true>() { }
      };
      class King8EffectDefensePositionEnding
	: public King8EffectDefensePosition<false>
      {
      public:
	King8EffectDefensePositionEnding() : King8EffectDefensePosition<false>() { }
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
