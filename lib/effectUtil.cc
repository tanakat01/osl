/* effectUtil.cc
 */
#include "osl/effectUtil.h"
#include "osl/effectUtil.tcc"
#include "osl/numEffectState.h"

namespace osl
{
    template Piece 
    EffectUtil::cheapestEffectPiece(Player, const NumEffectState&, Position);
}
