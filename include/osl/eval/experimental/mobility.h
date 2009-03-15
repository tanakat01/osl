/* mobility.h
 */

#ifndef EVAL_EXPERIMENTAL_MOBILITY_H
#define EVAL_EXPERIMENTAL_MOBILITY_H

#include "osl/eval/experimental/weights.h"
#include "osl/eval/experimental/midgame.h"
#include "osl/ptype.h"
#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/container/tripleInt.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      struct RookMobilityAll
      {
	template<int Sign>
	static void adjust(bool promoted, int vertical, int horizontal, TripleInt& value);
	static void eval(const NumEffectState&, TripleInt& out);
      };
      class RookMobility
      {
	static CArray<TripleInt, 9> rook_vertical_table;
	static CArray<TripleInt, 9> rook_horizontal_table;
	static CArray<TripleInt, 9> prook_vertical_table;
	static CArray<TripleInt, 9> prook_horizontal_table;
	friend class RookMobilityAll;
      public:
	enum { DIM = 36 };
	RookMobility() { };
	static void setUp(const Weights &weights,int stage);
      };

      struct BishopMobilityAll
      {
	template<int Sign>
	static void adjust(bool promoted, int index, TripleInt& value);
	static void eval(const NumEffectState&, TripleInt& out);
      };
      class BishopMobility
      {
	friend class BishopMobilityAll;
	static CArray<TripleInt, 18> bishop_table;
	static CArray<TripleInt, 18> pbishop_table;
      public:
	enum { DIM = 36 };
	BishopMobility() { };
	static void setUp(const Weights &weights,int stage);
      };

      struct LanceMobilityAll
      {
	template<int Sign>
	static void adjust(int index, TripleInt& value);
	static void eval(const NumEffectState&, TripleInt& out);
      };
      class LanceMobility
      {
	static CArray<TripleInt, 9> lance_table;
	friend class LanceMobilityAll;
      public:
	enum { DIM = 9 };
	LanceMobility() { };
	static void setUp(const Weights &weights,int stage);
      };
    }
  }
}
#endif // EVAL_EXPERIMENTAL_MOBILITY_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
