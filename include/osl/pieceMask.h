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
    static const mask_t numToMask(int num) { 
      return mask_t::makeDirect(1) << PieceMask::numToOffset(num); 
    }
    void setMask(int index,mask_t val) {
      writableMask(index)=val;
    }
  private:
    mask_t& writableMaskNum(int num) {
      return writableMask(numToIndex(num));
    }
  public:
    const mask_t& getMaskNum(int num) const {
      return getMask(numToIndex(num));
    }
    void xorMask(int index,mask_t val) {
      writableMask(index)^=val;
    }
    bool isSet(int num) const {
      return (getMaskNum(num)&numToMask(num)).any();
    }
    void setNum(int num) {
      writableMaskNum(num)|=numToMask(num);
    }
    void setNum0(int num) {
      writableMaskNum(0)|=numToMask(num);
    }
    void setNum1(int num) {
      writableMaskNum(1)|=numToMask(num);
    }
    void xorNum(int num) {
      writableMaskNum(num)^=numToMask(num);
    }
    void xorNum0(int num) {
      writableMaskNum(0)^=numToMask(num);
    }
    void xorNum1(int num) {
      writableMaskNum(1)^=numToMask(num);
    }
    void clearNum(int num) {
      writableMaskNum(num)&= ~numToMask(num);
    }
    bool any() const { return ! none(); }
  };

  // TODO: PieceMask32 ¤È PieceMask64 ¤ËÊ¬Î¥
  inline const PieceMask operator&(const PieceMask &m1, const PieceMask &m2) {
#if OSL_WORDSIZE == 64
    return PieceMask64(m1.getMask(0)&m2.getMask(0));
#elif OSL_WORDSIZE == 32
    return PieceMask32(m1.getMask(0)&m2.getMask(0),
		       m1.getMask(1)&m2.getMask(1));
#endif
  }

  inline bool operator==(const PieceMask &m1, const PieceMask &m2){
    return m1.getMask(0)==m2.getMask(0) && m1.getMask(1)==m2.getMask(1);
  }
  inline bool operator!=(const PieceMask &m1, const PieceMask &m2)
  {
    return ! (m1 == m2);
  }
  std::ostream& operator<<(std::ostream& os,PieceMask const& pieceMask);
}


#endif /* _PIECE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
