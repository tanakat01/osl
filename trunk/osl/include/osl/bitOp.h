#ifndef _BITOP_H
#define _BITOP_H

namespace osl
{
// non-0 の時に呼ぶべし
// やはりどう考えても遅い
  inline int slowbsf(unsigned int mask){
    int mask0= (static_cast<int>(-(mask&0xffff)))>>31;
    mask&=(mask0^0xffff0000);
    int mask1= (static_cast<int>(-(mask&0xff00ff)))>>31;
    mask&=(mask1^0xff00ff00);
    int mask2= (static_cast<int>(-(mask&0xf0f0f0f)))>>31;
    mask&=(mask2^0xf0f0f0f0);
    int mask3= (static_cast<int>(-(mask&0x33333333)))>>31;
    mask&=(mask3^0xcccccccc);
    int mask4= (static_cast<int>(-(mask&0x55555555)))>>31;
    return 31+(mask0&0xfffffff0)+(mask1&0xfffffff8)+
      (mask2&0xfffffffc)+(mask3&0xfffffffe)+mask4;
  }

#ifdef i386
#if 1
  inline int bsf(unsigned int mask){
    int ret;
    __asm__("bsfl %1,%0" : "=r"(ret) : "r"(mask));
    return ret;
  }
#else
  inline int bsf(unsigned int mask){
    return slowbsf(mask);
  }
#endif
#else
#ifdef __x86_64
  inline int bsf(unsigned int mask){
    int ret;
    __asm__("bsfl %1,%0" : "=r"(ret) : "r"(mask));
    return ret;
  }
  inline int bsf(unsigned long long mask){
    long long ret;
    __asm__("bsfq %1,%0" : "=r"(ret) : "r"(mask));
    return static_cast<int>(ret);
  }
#else
  inline int bsf(unsigned int mask){
#if 1
    return __builtin_ctzl(mask);
#else
#if 0
    return ffs(mask)-1;
#else
    return slowbsf(mask);
#endif
#endif
  }
#endif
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
} // namespace osl
#endif // _BITOP_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
