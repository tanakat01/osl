/* pieceMask64.h
 */
#ifndef PIECEMASK64_H
#define PIECEMASK64_H

#include "osl/mask.h"

namespace osl
{
  class PieceMask64
  {
  protected:
    mask_t mask;
  public:
    static inline int numToIndex(int num){ return 0; }
    static inline int numToOffset(int num){ return num; }
    PieceMask64()
    {
      clearAll();
    }
    explicit PieceMask64(mask_t const& m):mask(m)
    {
    }
    mask_t& getMask(int index) { return mask; }
    const mask_t& getMask(int index) const { return mask; }
    void clearAll()
    {
      mask=static_cast<mask_t>(0uLL);
    }
    void setAll()
    {
      mask=static_cast<mask_t>(0xffffffffffuLL);
    }
    PieceMask64& operator^=(const PieceMask64& o)
    {
      mask ^= o.mask;
      return *this;
    }

    bool isEmpty() const
    { 
      return mask==static_cast<mask_t>(0uLL);
    }
    bool hasMultipleBit() const
    {
      if (isEmpty()) 
	return false;
      return osl::hasMultipleBit(mask);
    }
    /**
     * bit の数を2まで数える
     * @return 0,1,2 (2の場合は2以上)
     */
    int countBit2() const 
    {
      if (isEmpty()) 
	return 0;
      return osl::countBit2(mask);
    }
    int countBit() const 
    {
      return osl::countBit(mask);
    }
  };
}


#endif /* PIECEMASK64_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
