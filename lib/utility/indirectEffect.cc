#include "osl/utility/indirectEffect.h"
#include "osl/pieceVector.h"

void osl::utility::
IndirectEffect::find(const NumEffectState&, 
		     Player pl, Position target, PieceVector& out)
{
}

int osl::utility::
IndirectEffect::count(const NumEffectState& state, Player pl, Position target)
{
  PieceVector result;
  find(state, pl, target, result);
  return result.size();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
