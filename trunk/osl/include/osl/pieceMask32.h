/* pieceMask32.h
 */
#ifndef PIECEMASK32_H
#define PIECEMASK32_H

#include "osl/carray.h"
#include "osl/mask.h"

namespace osl
{
  class PieceMask32
  {
  protected:
    CArray<Mask32,2> mask;
  public:
    static int numToIndex(int num)  { return num>>5; }
    static int numToOffset(int num) { return num&31; }

    PieceMask32()
    {
      clearAll();
    }
    PieceMask32(Mask32 const& m1,Mask32 const& m2)
    {
      mask[0]=m1; mask[1]=m2;
    }
  protected:
    Mask32& writableMask(int index) { return mask[index]; }
  public:
    const Mask32& getMask(int index) const
    {
      return mask[index];
    }
    PieceMask32& operator^=(const PieceMask32& o)
    {
      mask[0] ^= o.mask[0];
      mask[1] ^= o.mask[1];
      return *this;
    }
    void clearAll()
    {
      mask[0]=mask[1]=Mask32::makeDirect(0u);
    }
    void setAll()
    {
      mask[0]=Mask32::makeDirect(0xffffffffu); 
      mask[1]=Mask32::makeDirect(0xffu);
    }
    bool none() const
    {  
      return (mask[0]|mask[1]).none();
    }
    bool hasMultipleBit() const
    {
      if (isEmpty()) 
	return false;
      if (! mask[0].any()) 
	return mask[1].hasMultipleBit();
      if (! mask[1].any())
	return mask[0].hasMultipleBit();
      return true;
    }
    /**
     * bit の数を2まで数える
     * @return 0,1,2 (2の場合は2以上)
     */
    int countBit2() const 
    {
      if (isEmpty()) 
	return 0;
      if (! mask[0].any()) 
	return mask[1].countBit2();
      if (! mask[1].any()) 
	return mask[0].countBit2();
      return 2;
    }
    int countBit() const 
    {
      return mask[0].countBit() + mask[1].countBit();
    }
  };
} // namespace osl


#endif /* PIECEMASK32_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
