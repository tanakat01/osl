/* effectContent.h
 */
#ifndef _EFFECTCONTENT_H
#define _EFFECTCONTENT_H

#include "osl/offset.h"

namespace osl
{
  class EffectContent
  {
    int effect;
    EffectContent(int value) : effect(value)
    {
    }
  public:
    EffectContent() : effect(0)
    {
    }
    explicit EffectContent(Offset offset)
      : effect(offset.intValue() << 1)
    {
    }
    static const EffectContent DIRECT() { return EffectContent(1); }
    static const EffectContent ZERO() { return EffectContent(0); }
    /**
     * 短い利きがあるか，間がemptyなら長い利きがある
     */
    bool hasEffect() const { return effect != 0; }
    /**
     * 短い利きがある．長い利きの隣も含む
     */
    bool hasUnblockableEffect() const { return (effect & 1) != 0; }
    /**
     * 返り値が0なら長い利きがない, あるいは方向は長い利きだが隣.
     * 0以外なら辿るのに必要なoffset
     */
    const Offset offset() const { return Offset::makeDirect(effect >> 1); }
    bool hasBlockableEffect() const { return ! offset().zero(); }
    int intValue() const { return effect; }
  };

  inline bool operator==(EffectContent l, EffectContent r)
  {
    return l.intValue() == r.intValue();
  }
  inline bool operator!=(EffectContent l, EffectContent r)
  {
    return ! (l == r);
  }
  inline bool operator<(EffectContent l, EffectContent r)
  {
    return l.intValue() < r.intValue();
  }
  
} // namespace osl

#endif /* _EFFECTCONTENT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
