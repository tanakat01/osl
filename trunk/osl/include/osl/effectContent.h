/* effectContent.h
 */
#ifndef _EFFECTCONTENT_H
#define _EFFECTCONTENT_H

#include "osl/offset.h"

namespace osl
{
  enum EffectContent{
  };
  
  /**
   * 短い利きがあるか，間がemptyなら長い利きがある
   */
  inline bool hasEffect(EffectContent eval)
  {
    return static_cast<int>(eval)!=0;
  }
  /**
   * 短い利きがある．長い利きの隣も含む
   */
  inline bool hasUnblockableEffect(EffectContent eval)
  {
    return (static_cast<int>(eval)&1)!=0;
  }
  /**
   * 返り値が0なら長い利きがない, あるいは方向は長い利きだが隣
   * 0以外なら辿るのに必要なoffset
   */
  inline const Offset effectOffset(EffectContent eval)
  {
    return Offset::makeDirect(static_cast<int>(eval)>>1);
  }
  inline bool hasBlockableEffect(EffectContent eval)
  {
    return ! effectOffset(eval).zero();
  }
  inline EffectContent directEffectVal() 
  {
    return static_cast<EffectContent>(1); 
  }
  inline EffectContent offsetEffectVal(Offset offset)
  {
    return static_cast<EffectContent>(offset.intValue() << 1);
  }
  
} // namespace osl

#endif /* _EFFECTCONTENT_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
