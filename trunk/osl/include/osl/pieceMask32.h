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
    CArray<mask_t,2> mask;
  public:
    static inline int numToIndex(int num)  { return num>>5; }
    static inline int numToOffset(int num) { return num&31; }

    PieceMask32()
    {
      clearAll();
    }
    PieceMask32(mask_t const& m1,mask_t const& m2)
    {
      mask[0]=m1; mask[1]=m2;
    }
    mask_t& getMask(int index)
    {
      return mask[index];
    }
    const mask_t& getMask(int index) const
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
      mask[0]=mask[1]=static_cast<mask_t>(0u);
    }
    void setAll()
    {
      mask[0]=static_cast<mask_t>(0xffffffffu); 
      mask[1]=static_cast<mask_t>(0xffu);
    }
    bool isEmpty() const
    {  
      return (static_cast<mask_int_t>(mask[0])|
	      static_cast<mask_int_t>(mask[1]))==0u;
    }
    bool hasMultipleBit() const
    {
      if (isEmpty()) return false;
      if (mask[0]==static_cast<mask_t>(0u)) return osl::hasMultipleBit(mask[1]);
      if (mask[1]==static_cast<mask_t>(0u)) return osl::hasMultipleBit(mask[0]);
      return true;
    }
    /**
     * bit の数を2まで数える
     * @return 0,1,2 (2の場合は2以上)
     */
    int countBit2() const 
    {
      if (isEmpty()) return 0;
      if (mask[0]==static_cast<mask_t>(0u)) 
	return osl::countBit2(mask[1]);
      if (mask[1]==static_cast<mask_t>(0u)) 
	return osl::countBit2(mask[0]);
      return 2;
    }
    int countBit() const 
    {
      return osl::countBit(mask[0]) + osl::countBit2(mask[1]);
    }
  };
} // namespace osl


#endif /* PIECEMASK32_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
