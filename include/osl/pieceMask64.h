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
    Mask64 mask;
  public:
    static int numToIndex(int num){ return 0; }
    static int numToOffset(int num){ return num; }
    PieceMask64()
    {
      clearAll();
    }
    explicit PieceMask64(Mask64 const& m):mask(m)
    {
    }
  protected:
    Mask64& writableMask(int index) { return mask; }
  public:
    const Mask64& getMask(int index) const { return mask; }
    void clearAll()
    {
      mask=Mask64::makeDirect(0uLL);
    }
    void setAll()
    {
      mask=Mask64::makeDirect(0xffffffffffuLL);
    }
    PieceMask64& operator^=(const PieceMask64& o)
    {
      mask ^= o.mask;
      return *this;
    }
    bool none() const { return mask.none(); }
    bool hasMultipleBit() const
    {
      if (none()) 
	return false;
      return mask.hasMultipleBit();
    }
    /**
     * bit の数を2まで数える
     * @return 0,1,2 (2の場合は2以上)
     */
    int countBit2() const 
    {
      if (none()) 
	return 0;
      return mask.countBit2();
    }
    int countBit() const 
    {
      return mask.countBit();
    }
  };
}


#endif /* PIECEMASK64_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
