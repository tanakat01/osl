/* bitXmask.h
 */
#ifndef _BITXMASK_H
#define _BITXMASK_H

#include "osl/position.h"
#include "osl/misc/carray.h"
#include <iosfwd>

namespace osl 
{
  namespace container
  {
    /**
     * XºÂÉ¸¤Îbitset
     */
  class BitXmask
  {
    int mask;
  public:
    BitXmask() : mask(0) {}
    void clearAll() { mask = 0; }
    void set(int x)   { mask |= (1 << x); }
    void clear(int x) { mask &=  ~(1 << x); }

    void set(Position position)   { set(position.x()); }
    void clear(Position position) { clear(position.x()); }
  
    bool isSet(int x) const { return mask & (1<<x); }

    int intValue() const { return mask; }
  };

  inline bool operator==(BitXmask l, BitXmask r)
  {
    return l.intValue() == r.intValue();
  }
  inline bool operator!=(BitXmask l, BitXmask r)
  {
    return ! (l == r);
  }
  inline bool operator<(BitXmask l, BitXmask r)
  {
    return l < r;
  }
  
  std::ostream& operator<<(std::ostream&,const BitXmask);
  } // namespace container
  using container::BitXmask;
} // namespace osl

#endif /* _BITXMASK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
