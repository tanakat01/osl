/* fromEffect.h
 */
#ifndef OSL_EVAL_FROMEFFECT_H
#define OSL_EVAL_FROMEFFECT_H

#include "osl/eval/experimental/weights.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace eval
  {
    namespace experimental
    {
      class FromEffect
      {
      public:
	static std::pair<int,int> count(Player me, const NumEffectState& state, Position position);
	enum { DIM = 9 };
	FromEffect();
	~FromEffect();
	int eval(const NumEffectState&, const Weights& values) const;
	int evalWithUpdate(const NumEffectState& state, Move moved, int last_value, const Weights& values) const;

	int pieceValue(const NumEffectState& state, Piece p, const Weights& values) const;
	static int index(Piece p, const NumEffectState& state)
	{
	  std::pair<int,int> ad = count(p.owner(), state, p.position());
	  return ad.first*3+ad.second;
	}
	static double scale(PtypeO);
      };
    }
  }
}

#endif /* OSL_EVAL_FROMEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
