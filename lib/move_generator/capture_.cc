/* generateCaptureMoves.cc
 */
#include "osl/move_generator/capture_.h"
#include "osl/move_generator/capture_.tcc"
#include "osl/move_action/store.h"
#include "osl/container/moveVector.h"
#include "osl/state/numEffectState.h"

namespace osl
{
  namespace move_generator
  {
    using namespace move_action;
    // explicit template instantiation
    template void GenerateCapture::generate(Player,const NumEffectState&, 
					    Position, Store&);
    template void GenerateCapture::generate1(Player,const NumEffectState&, 
					     Position, Store&);
    template void Capture<Store>::escapeByCapture<BLACK>
    (const NumEffectState&, Position, Piece, Store&);
    template void Capture<Store>::escapeByCapture<WHITE>
    (const NumEffectState&, Position, Piece, Store&);

    template void Capture<Store>::generate<BLACK>(NumEffectState const&, Position, Store&);
    template void Capture<Store>::generate<WHITE>(NumEffectState const&, Position, Store&);

    template void Capture<Store>::generate1<BLACK>(NumEffectState const&, Position, Store&);
    template void Capture<Store>::generate1<WHITE>(NumEffectState const&, Position, Store&);

  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
