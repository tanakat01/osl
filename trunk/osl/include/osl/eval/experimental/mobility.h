/* mobility.h
 */

#ifndef EVAL_EXPERIMENTAL_MOBILITY_H
#define EVAL_EXPERIMENTAL_MOBILITY_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/midgame.h"
#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      struct RookMobilityAll
      {
	template <int Sign>
	static void adjust(bool promoted, int vertical, int horizontal, CArray<int,EvalStages>& value);
	static void eval(const NumEffectState&, CArray<int,EvalStages>& out);
      };
      template <int Stage>
      class RookMobility
      {
	static CArray<int, 9> rook_vertical_table;
	static CArray<int, 9> rook_horizontal_table;
	static CArray<int, 9> prook_vertical_table;
	static CArray<int, 9> prook_horizontal_table;
	friend class RookMobilityAll;
      public:
	enum { DIM = 36 };
	RookMobility() { };
	static void setUp(const Weights &weights);
      };
      class RookMobilityOpening : public RookMobility<0>
      {
      };
      class RookMobilityMidgame : public RookMobility<1>
      {
      };
      class RookMobilityEnding : public RookMobility<2>
      {
      };

      struct BishopMobilityAll
      {
	template <int Sign>
	static void adjust(bool promoted, int index, CArray<int,EvalStages>& value);
	static void eval(const NumEffectState&, CArray<int,EvalStages>& out);
      };
      template <int Stage>
      class BishopMobility
      {
	friend class BishopMobilityAll;
	static CArray<int, 18> bishop_table;
	static CArray<int, 18> pbishop_table;
      public:
	enum { DIM = 36 };
	BishopMobility() { };
	static void setUp(const Weights &weights);
      };
      class BishopMobilityOpening : public BishopMobility<0>
      {
      };
      class BishopMobilityMidgame : public BishopMobility<1>
      {
      };
      class BishopMobilityEnding : public BishopMobility<2>
      {
      };

      struct LanceMobilityAll
      {
	template <int Sign>
	static void adjust(int index, CArray<int,EvalStages>& value);
	static void eval(const NumEffectState&, CArray<int,EvalStages>& out);
      };
      template <int Stage>
      class LanceMobility
      {
	static CArray<int, 9> lance_table;
	friend class LanceMobilityAll;
      public:
	enum { DIM = 9 };
	LanceMobility() { };
	static void setUp(const Weights &weights);
      };
      class LanceMobilityOpening : public LanceMobility<0>
      {
      };
      class LanceMobilityMidgame : public LanceMobility<1>
      {
      };
      class LanceMobilityEnding : public LanceMobility<2>
      {
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_MOBILITY_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
