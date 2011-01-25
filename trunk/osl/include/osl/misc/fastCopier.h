/* fastCopier.h
 */
#ifndef OSL_FAST_COPIER_H
#define OSL_FAST_COPIER_H
namespace osl{
  namespace effect{
    class NumSimpleEffectTable;
  }
  namespace state{
    class NumEffectState;
  }
}
namespace osl
{
  namespace misc
  {
    struct FastCopier{
      static void copy(osl::state::NumEffectState *dst, const osl::state::NumEffectState *src);
      static void copy(osl::effect::NumSimpleEffectTable *dst, const osl::effect::NumSimpleEffectTable *src);
    };
  }
}
#endif /* _FAST_COPIER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
