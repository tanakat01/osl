#ifndef _PIECE_MASK_H
#define _PIECE_MASK_H
#include "osl/config.h"

#include "osl/mask.h"
#if OSL_WORDSIZE == 64
#  include "osl/pieceMask64.h"
#elif OSL_WORDSIZE == 32
#  include "osl/pieceMask32.h"
#endif

#include <iosfwd>

namespace osl
{

#if OSL_WORDSIZE == 64
  typedef PieceMask64 PieceMaskBase;
#elif OSL_WORDSIZE == 32
  typedef PieceMask32 PieceMaskBase;
#endif
  class PieceMask : public PieceMaskBase
  {
  public:
    PieceMask() {}
    PieceMask(const PieceMaskBase& base) : PieceMaskBase(base) {}
    static mask_t numToMask(int num) { 
      return static_cast<mask_t>
	(static_cast<mask_int_t>(1)<<PieceMask::numToOffset(num)); 
    }
    void setMask(int index,mask_t val) {
      getMask(index)=val;
    }
    mask_t& getMaskNum(int num) {
      return getMask(numToIndex(num));
    }
    const mask_t& getMaskNum(int num) const {
      return getMask(numToIndex(num));
    }
    void xorMask(int index,mask_t val) {
      getMask(index)^=val;
    }
    bool isSet(int num) const {
      return (getMaskNum(num)&numToMask(num))!=(mask_t)0;
    }
    void setNum(int num) {
      getMaskNum(num)|=numToMask(num);
    }
    void setNum0(int num) {
      getMaskNum(0)|=numToMask(num);
    }
    void setNum1(int num) {
      getMaskNum(1)|=numToMask(num);
    }
    void xorNum(int num) {
      getMaskNum(num)^=numToMask(num);
    }
    void xorNum0(int num) {
      getMaskNum(0)^=numToMask(num);
    }
    void xorNum1(int num) {
      getMaskNum(1)^=numToMask(num);
    }
    void clearNum(int num) {
      getMaskNum(num)&= ~numToMask(num);
    }
  };
  bool operator==(const PieceMask &m1, const PieceMask &m2);
  inline bool operator!=(const PieceMask &m1, const PieceMask &m2)
  {
    return ! (m1 == m2);
  }
  PieceMask operator&(const PieceMask &m1, const PieceMask &m2);
  std::ostream& operator<<(std::ostream& os,PieceMask const& pieceMask);
}


#endif /* _PIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
