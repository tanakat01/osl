/* boardMask.h
 */
#ifndef _BOARDMASK_H
#define _BOARDMASK_H

#include "osl/position.h"
#include "osl/directionTraits.h"
#include "osl/misc/carray.h"
#include "osl/misc/cstdint.h"
#include <iosfwd>

namespace osl 
{
  namespace container
  {
    class BoardMask;
    bool operator==(const BoardMask&, const BoardMask&);
    std::ostream& operator<<(std::ostream&, const BoardMask&);
    /** 11 x 12 */
    class BoardMask
    {
      /** the third one is only for edge */
      CArray<uint64_t,3> contents;
    public:
      BoardMask() { invalidate(); }
      BoardMask(const BoardMask& src) { 
	contents[0] = src.contents[0]; 
	contents[1] = src.contents[1]; 
      }
      BoardMask& operator=(const BoardMask& src) { 
	if (this != &src) {
	  contents[0] = src.contents[0]; 
	  contents[1] = src.contents[1]; 
	}
	return *this;
      }
      void clear() { contents[0]=contents[1]=0; }
      void invalidate() { contents[0] = static_cast<uint64_t>(-1); }
      bool isInvalid() const { return contents[0] == static_cast<uint64_t>(-1); }
      void set(unsigned int i) {
	int j=(i>>6);
	contents[j]|=(1ull<<(i&63));
      }
      void set(Position pos) {
	set(index(pos));
      }
      bool test(unsigned int i) const {
	int j=(i>>6);
	return (contents[j]&(1ull<<(i&63)))!=0;
      }
      bool test(Position pos) const { return test(index(pos)); }
      bool anyInRange(const BoardMask& mask) const
      {
	return (contents[0] & mask.contents[0]) 
	  || (contents[1] & mask.contents[1]);
      }
      BoardMask& operator|=(const BoardMask& mask)
      {
	contents[0] |= mask.contents[0];
	contents[1] |= mask.contents[1];
	return *this;
      }
      static int index(int x,int y){ return x*12+y+1; }
      static int index(Position pos) {
	int v=pos.index();
	return v-((v>>2)&0x3c);
      }
      template<Direction Dir,Player P>
      static int getIndexOffset() {
	int blackDx=DirectionTraitsGen<Dir>::blackDx;
	int blackDy=DirectionTraitsGen<Dir>::blackDy;
	int val=blackDx*12+blackDy;
	if(P==BLACK) return val;
	else return -val;
      }
      friend bool operator==(const BoardMask&, const BoardMask&);
    };
    inline const BoardMask operator|(const BoardMask& l, const BoardMask& r)
    {
      BoardMask result = l;
      result |= r;
      return result;
    }
    inline bool operator==(const BoardMask& l, const BoardMask& r)
    {
      return l.contents[0] == r.contents[0]
	&& l.contents[1] == r.contents[1];
    }
    class BoardMaskTable5x5 
    {
      CArray<BoardMask, Position::SIZE> data;
    public:
      BoardMaskTable5x5();
      /** p中心の5x5 の範囲のbitを立てたもの, centeringなし*/
      const BoardMask& mask(Position p) const { return data[p.index()]; }
    };
    extern const BoardMaskTable5x5 Board_Mask_Table5x5;

    class BoardMaskTable3x3 
    {
      CArray<BoardMask, Position::SIZE> data;
    public:
      BoardMaskTable3x3();
      /** p中心の3x3 の範囲のbitを立てたもの, centeringなし*/
      const BoardMask& mask(Position p) const { return data[p.index()]; }
    };
    extern const BoardMaskTable3x3 Board_Mask_Table3x3;

    class BoardMaskTable5x3Center
    {
      CArray<BoardMask, Position::SIZE> data;
    public:
      BoardMaskTable5x3Center();
      /** p中心の5x3 の範囲のbitを立てたもの, centering*/
      const BoardMask& mask(Position p) const { return data[p.index()]; }
    };
    extern const BoardMaskTable5x3Center Board_Mask_Table5x3_Center;
  } // namespace container
  using container::BoardMask;
  using container::Board_Mask_Table5x5;
  using container::Board_Mask_Table5x3_Center;
  using container::Board_Mask_Table3x3;
} // namespace osl


#endif /* _BOARDMASK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
