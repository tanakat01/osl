/* kingTable.h
 */

#ifndef EVAL_EXPERIMENTAL_PIECEAVL_H
#define EVAL_EXPERIMENTAL_PIECEAVL_H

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
      class KingPieceRelative
      {
      private:
	static CArray2d<int, PTYPE_SIZE, 17 * 9> attack_table;
	static CArray2d<int, PTYPE_SIZE, 17 * 9> defense_table;
	int index(const NumEffectState &state,
		  const PtypeO ptypeO,
		  const Position position,
		  bool same_king) const;
	int index(const NumEffectState &state,
		  const Piece piece,
		  bool same_king) const;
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
    }
  }
}
#endif // EVAL_EXPERIMENTAL_PIECEAVL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
