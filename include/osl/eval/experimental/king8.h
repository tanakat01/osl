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
      class King8EffectEmptyPosition
      {
      public:
	enum { DIM = 32 };
      private:
	static CArray<int, DIM> table;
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
	int eval(const osl::state::NumEffectState &state) const;
      protected:
	virtual EffectState effectState(const NumEffectState &state,
					const Player defense,
					const Direction dir) const;
	int index(const Direction dir,
		  EffectState state) const;
      };
      class King8EffectDefensePosition : public King8EffectEmptyPosition
      {
	static CArray<int, DIM> table;
      public:
	static void setUp(const Weights &weights);
	King8EffectDefensePosition() : King8EffectEmptyPosition() { }
      protected:
	virtual EffectState effectState(const NumEffectState &state,
					const Player defense,
					const Direction dir) const;
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_KING8_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
