#ifndef _BITOP_H
#define _BITOP_H

#include <cassert>
namespace osl
{
#ifdef __x86_64
  inline int bsf(unsigned int mask) {
    assert(mask);
    int ret;
    __asm__("bsfl %1,%0" : "=r"(ret) : "r"(mask));
    return ret;
  }
  inline int bsf(unsigned long long mask) {
    assert(mask);
    long long ret;
    __asm__("bsfq %1,%0" : "=r"(ret) : "r"(mask));
    return static_cast<int>(ret);
  }
#else /* これ以下は 32bit 環境 */
  int bsf(unsigned int mask);
  // 64 bit 版はまとめて定義
  inline int bsf(unsigned long long mask) {
    assert(mask);
    unsigned int mask32 = static_cast<unsigned int>(mask);
    if (mask32)
      return bsf(mask32);
    mask32 = static_cast<unsigned int>(mask >> 32);
    return 32+bsf(mask32);
  }
#  ifdef i386
  inline int bsf(unsigned int mask) {
    assert(mask);
    int ret;
    __asm__("bsfl %1,%0" : "=r"(ret) : "r"(mask));
    return ret;
  }
#  else
  inline int bsf(unsigned int mask) {
    assert(mask);
    return __builtin_ctzl(mask);
  }
#  endif
#endif

  inline int countBit(unsigned int mask)
  {
    int count=0;
    while (mask) 
    {
      ++count;
      mask &= (mask-1);
    }
    return count;
  }
  inline int countBit(unsigned long long int mask)
  {
    int count=0;
    while (mask) 
    {
      ++count;
      mask &= (mask-1);
    }
    return count;
  }
#if 0
  /**
   * bit数が多い時は?
   * population countは
   * Cray, CDC Cyber series, Alliant FX/80.
   * UltraSPARC, Alpha 21264
   * Intel x86 has the parity of a byte
   *#define bitcount(n)                                                     \
   * (tmp = n - ((n >> 1) & 033333333333) - ((n >> 2) & 011111111111), \
   * tmp = ((tmp + (tmp >> 3)) & 030707070707),                        \
   * tmp =  (tmp + (tmp >> 6)),                                        \
   * tmp = (tmp + (tmp >> 12) + (tmp >> 24)) & 077)
   *
   */
  inline int countBitDense(unsigned int mask)
  {
    mask = ((mask>>1)&0x55555555)+(mask&0x55555555);
    mask = ((mask>>2)&0x33333333)+(mask&0x33333333);
    mask = ((mask>>4)+mask)&0xf0f0f0f;
    mask = (mask>>8)+mask;
    return ((mask>>16)+mask)&0x3f;
  }
#endif
} // namespace osl
#endif // _BITOP_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
