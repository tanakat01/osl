/* pieceStand.h
 */
#ifndef _PIECESTAND_H
#define _PIECESTAND_H
#include "osl/ptype.h"
#include "osl/carray.h"
#include <cassert>
namespace osl
{
  /**
   * 片方の手番の持駒の枚数を記録するクラス
   * - bit field を使うべきか迷う
   * - 一応 king を持駒にして良いことにしておく
   * レイアウト
   * -  reserved : 1;31
   * -  carry    : 1;
   * -  KING     : 2;28
   * -  carry    : 1;
   * -  GOLD     : 3;24
   * -  carry    : 1;
   * -  PAWN     : 5;18
   * -  carry    : 1;
   * -  LANCE    : 3;14
   * -  carry    : 1;
   * -  KNIGHT   : 3;10
   * -  carry    : 1;
   * -  SILVER   : 3; 6
   * -  carry    : 1;
   * -  BISHOP   : 2; 3
   * -  carry    : 1; 
   * -  ROOK     : 2; 0
   */
  class PieceStand
  {
  public:
    static const CArray<unsigned char,PTYPE_MAX+1> shift;
    static const CArray<unsigned char,PTYPE_MAX+1> mask;
    static const unsigned int carryMask = 0x48822224;
  private:
    mutable unsigned int flags;
  public:
    PieceStand() : flags(0)
    {
    }
    unsigned int get(Ptype type) const
    {
      return (flags >> (shift[type])) & mask[type];
    }
    void carriesOff() const { flags &= (~carryMask); }
    void carriesOn()  const { flags |= carryMask; }
    unsigned int testCarries() const { return (flags & carryMask); }
    void add(Ptype type, unsigned int num)
    {
      assert(isBasic(type));
      assert(num == (num & mask[type]));
#ifndef NDEBUG
      carriesOff();
#endif
      flags += (num << (shift[type]));
#ifndef NDEBUG
      assert(testCarries() == 0);	// overflow 検出
#endif
    }
    void sub(Ptype type, unsigned int num)
    {
      assert(isBasic(type));
      assert(num == (num & mask[type]));
      assert(get(type) >= num);
      flags -= (num << (shift[type]));
    }
    bool isSuperiorOrEqualTo(PieceStand other) const
    {
      carriesOn();
      other.carriesOff();
      return (((flags - other.flags) & carryMask) == carryMask);
    }
    unsigned int getFlags() const { return flags; }
  };
  
} // namespace osl

#endif /* _PIECESTAND_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
