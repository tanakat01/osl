#include "osl/move_generator/addEffect.h"
#include "osl/move_generator/addEffect.tcc"
#include "osl/move_action/store.h"
#include "osl/pawnMaskState.h"
#include "osl/numEffectState.h"
#ifdef RELEASE
#include "osl/move_generator/open.tcc"
#endif
#include "osl/move_action/safeFilter.h"

namespace osl{
  // explicit template instantiation
  namespace move_generator
  {
    typedef move_action::Store store_t;
    typedef move_action::SafeFilter<BLACK,NumEffectState,store_t> safe_black_t;
    typedef move_action::SafeFilter<WHITE,NumEffectState,store_t> safe_white_t;

    // 作って意味があるのは PawnMaskState か SimpleState
    template void AddEffect<BLACK,false>::generate(const PawnMaskState&, Position,
						   store_t&);
    template void AddEffect<WHITE,false>::generate(const PawnMaskState&, Position, 
						   store_t&);

    template void AddEffect<BLACK,true>::generate(const PawnMaskState&, Position,
						  safe_black_t&);
    template void AddEffect<WHITE,true>::generate(const PawnMaskState&, Position, 
						  safe_white_t&);
    
  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
