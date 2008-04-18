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

	static int eval(const NumEffectState& state, const Weights& values);
	static int evalWithUpdate(const NumEffectState& state, Move moved, int last_value, const Weights& values)
	{
	  if (moved.player() == BLACK)
	    return evalWithUpdate<BLACK>(state, moved, last_value, values);
	  else
	    return evalWithUpdate<WHITE>(state, moved, last_value, values);
	}
	template <Player P>
	static int evalWithUpdate(const NumEffectState& state, Move moved, int last_value, const Weights& values);

	static int pieceValue(const NumEffectState& state, Piece p, const Weights& values);
	static int index(Piece p, const NumEffectState& state)
	{
	  std::pair<int,int> ad = count(p.owner(), state, p.position());
	  return ad.first*3+ad.second;
	}
	template <Player P>
	static int index(Piece p, const NumEffectState& state)
	{
	  assert(p.owner() == P);
	  std::pair<int,int> ad = count(P, state, p.position());
	  return ad.first*3+ad.second;
	}
	static double scale(PtypeO);
	static void init(const Weights& values);
      };
    }
  }
}

#endif /* OSL_EVAL_FROMEFFECT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
