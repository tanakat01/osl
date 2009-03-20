/* offset32.h
 */
#ifndef _OFFSET32_H
#define _OFFSET32_H

#include "osl/misc/loki.h"
#include "osl/position.h"

namespace osl 
{
  /**
   * 差が uniqになるような座標の差分.
   * x*32+y同士の差を取る
   * ちょっとだけ溢れても良い
   */
  class Offset32
  {
    enum {
      MIN = -(10*32+10),
      MAX = (10*32+10),
    };
  public:
    static const unsigned int SIZE=(Offset32::MAX-Offset32::MIN+1);
  private:
    int offset32;
    explicit Offset32(int o) : offset32(o)
    {
    }
  public:
    Offset32(Position to, Position from)
      : offset32(to.indexForOffset32()-from.indexForOffset32())
    {
      assert((to.x()-from.x() >= -10) && (to.x()-from.x() <= 10) 
	     && (to.y()-from.y() >= -10) && (to.y()-from.y() <= 10));
      assert(Offset32::MIN<=offset32 && offset32<=Offset32::MAX);
    }
    Offset32(int dx,int dy) : offset32(dx*32+dy) {
      assert(-10<=dx && dx<=10 && -10<=dy && dy<=10);
    }
    unsigned int index() const
    {
      return offset32 - Offset32::MIN;
    }
    bool isValid() const;
  private:
    const Offset32 blackOffset32(Int2Type<BLACK>) const { return *this; }
    const Offset32 blackOffset32(Int2Type<WHITE>) const { return Offset32(-offset32); }
  public:
    /**
     * Player P からみた offset を黒番のものに変更する
     */
    template<Player P>
    const Offset32 blackOffset32() const { return blackOffset32(Int2Type<P>()); }

    const Offset32 operator-() const { return Offset32(-offset32); }
  private:
    // these functions are *intentionally* unimplemented for the moment.
    // don't forget the fact that x or y can be negative.
    int dx(Offset32 offset32);
    int dy(Offset32 offset32);
  };
} // namespace osl


#endif /* _OFFSET32_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
