#include "osl/move_generator/addEffectWithEffect.h"
#include "osl/move_generator/addEffectWithEffect.tcc"
#include "osl/move_action/store.h"
#include "osl/state/numEffectState.h"
#ifdef RELEASE
#include "osl/move_generator/open.tcc"
#endif

namespace osl{
  // explicit template instantiation
  namespace move_generator
  {
    typedef move_action::Store store_t;
    template void GenerateAddEffectWithEffect<true>::generate
    (Player, const NumEffectState&, Position, store_t&);
    template void GenerateAddEffectWithEffect<false>::generate
    (Player, const NumEffectState&, Position, store_t&);
    // for fixed depth search
    template void AddEffectWithEffect<BLACK, true>::generate(const NumEffectState&, Position, store_t&,bool&);
    template void AddEffectWithEffect<WHITE, true>::generate(const NumEffectState&, Position, store_t&,bool&);
    //
    template void AddEffectWithEffect<BLACK, false>::generate(const NumEffectState&, Position, store_t&,bool&);
    template void AddEffectWithEffect<WHITE, false>::generate(const NumEffectState&, Position, store_t&,bool&);

  } // namespace move_generator
} // namespace osl
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
