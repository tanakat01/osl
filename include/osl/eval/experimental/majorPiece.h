/* majorPiece.h
 */

#ifndef EVAL_EXPERIMENTAL_MAJORPIECE_H
#define EVAL_EXPERIMENTAL_MAJORPIECE_H

#include "osl/misc/carray.h"
#include "osl/state/numEffectState.h"
#include "osl/eval/experimental/weights.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      template <bool Opening, Ptype MajorBasic>
      class MajorY
      {
      private:
	static CArray<int, 18> table;
	static int index(Piece piece);
      public:
	enum { DIM = 18 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      };

      class RookYOpening : public MajorY<true, ROOK>
      {
      };
      class RookYEnding : public MajorY<false, ROOK>
      {
      };
      class BishopYOpening : public MajorY<true, BISHOP>
      {
      };
      class BishopYEnding : public MajorY<false, BISHOP>
      {
      };

      template <bool Opening>
      class RookPawn
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
	static int eval(const NumEffectState &state);
      private:
	static int weight;
      };
      class RookPawnOpening : public RookPawn<true>
      {
      };
      class RookPawnEnding : public RookPawn<false>
      {
      };

      template <bool Opening>
      class AllMajor
      {
      public:
	enum { DIM = 1 };
	static void setUp(const Weights &weights);
	static int eval(int black_major_count);
      private:
	static int weight;
      };

      class AllMajorOpening : public AllMajor<true>
      {
      };
      class AllMajorEnding : public AllMajor<false>
      {
      };
    }
  }
}

#endif // EVAL_EXPERIMENTAL_MAJORPIECE_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
