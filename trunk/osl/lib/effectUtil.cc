/* effectUtil.cc
 */
#include "osl/effectUtil.h"
#include "osl/effectUtil.tcc"
#include "osl/numEffectState.h"

namespace osl
{
    template Piece 
    EffectUtil::cheapestPiece(Player, const NumEffectState&, Position);
    template Piece 
    EffectUtil::promotablePiece(Player, const NumEffectState&, Position);
    template void
    EffectUtil::showEffect(const NumEffectState&, Position, std::ostream&);
}
