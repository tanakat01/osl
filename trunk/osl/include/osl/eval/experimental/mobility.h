/* mobility.h
 */

#ifndef EVAL_EXPERIMENTAL_MOBILITY_H
#define EVAL_EXPERIMENTAL_MOBILITY_H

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
      template <bool Opening>
      class RookMobility
      {
	static CArray<int, 9> rook_vertical_table;
	static CArray<int, 9> rook_horizontal_table;
	static CArray<int, 9> prook_vertical_table;
	static CArray<int, 9> prook_horizontal_table;
      public:
	enum { DIM = 36 };
	RookMobility() { };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class RookMobilityOpening : public RookMobility<true>
      {
      };
      class RookMobilityEnding : public RookMobility<false>
      {
      };
      template <bool Opening>
      class BishopMobility
      {
	static CArray<int, 18> bishop_table;
	static CArray<int, 18> pbishop_table;
      public:
	enum { DIM = 36 };
	BishopMobility() { };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class BishopMobilityOpening : public BishopMobility<true>
      {
      };
      class BishopMobilityEnding : public BishopMobility<false>
      {
      };
      template <bool Opening>
      class LanceMobility
      {
	static CArray<int, 9> lance_table;
      public:
	enum { DIM = 9 };
	LanceMobility() { };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };
      class LanceMobilityOpening : public LanceMobility<true>
      {
      };
      class LanceMobilityEnding : public LanceMobility<false>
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
