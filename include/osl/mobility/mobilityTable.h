/* mobilityTable.h
 */
#ifndef _MOBILITY_TABLE_H
#define _MOBILITY_TABLE_H
#include "osl/direction.h"
#include "osl/misc/carray.h"
#include "osl/state/simpleState.h"
#include <cassert>
#include <iosfwd>
#undef USE_MMX

namespace osl
{
  namespace mobility
  {
    typedef char v8qi __attribute__ ((vector_size (8)));
    union MMX {
      unsigned long long lv;
      CArray<unsigned char,8> uc;
      v8qi v8;
    }  __attribute__((aligned(8)));
    /**
     * 駒毎に指定の方向の利きを持つ最後のPosition
     * 自分の駒への利きも含む
     * EDGEまでいく
     * 方向は「黒」から見た方向に固定
     * そもそもそちらに利きがない場合はSTANDにある場合は0
     */
    class MobilityContent
    {
      MMX v;
    public:
      MobilityContent() {
	clear();
      }
      void clear(){
	v.lv=0ull;
      }
      const Position operator[](int num) const{
	assert(32<=num && num<=39);
	return Position::makeDirect(v.uc[num-32]);
      }
      void set(int num,Position pos){
	assert(32<=num && num<=39);
	v.uc[num-32]=static_cast<unsigned char>(pos.uintValue());
      }
      unsigned char getMask(const Position pos) const;
      unsigned long long getMask64(const Position pos) const;
    };
    std::ostream& operator<<(std::ostream& os,MobilityContent const& mc);

    class MMXTable {
      CArray<MMX,256> content __attribute__((aligned(8)));
    public:
      MMXTable();
      const MMX operator[](int i) const{
	return content[i];
      }
    };

    extern MMXTable MMX_Table;

    inline unsigned char osl::mobility::MobilityContent::getMask(Position pos) const{
#ifdef USE_MMX
      v8qi mask=__builtin_ia32_pcmpeqb(MMX_Table[pos.index()],(v8qi)(v.v8));
      return __builtin_ia32_pmovmskb(mask);
#else
      unsigned char ret=0;
      for(int i=0;i<8;i++)
	if(Position::makeDirect(v.uc[i])==pos)
	  ret|=(1<<i);
      return ret;
#endif
    }
    inline unsigned long long osl::mobility::MobilityContent::getMask64(Position pos) const{
      unsigned long long x=MMX_Table[pos.index()].lv^v.lv;
      unsigned long long y=(x&0x7f7f7f7f7f7f7f7full)+0x7f7f7f7f7f7f7f7full;
      return ~(x|y|0x7f7f7f7f7f7f7f7full);
    }
    /**
     * 駒番号からMobilityContentを得る
     */
    class MobilityTable
    {
      CArray<MobilityContent,8> table __attribute__((aligned(16)));
    public:
      MobilityTable(){}
      MobilityTable(SimpleState const& state);
      const MobilityContent& operator[](int d) const{
	assert(0<=d && d<=7);
	return table[d];
      }
      void set(int d,int num,Position pos){
	assert(0<=d && d<=7);
	return table[d].set(num,pos);
      }
      unsigned char getMask(int d,Position pos) const{
	assert(0<=d && d<=7);
	return table[d].getMask(pos);
      }
      unsigned long long getMask64(int d,Position pos) const{
	assert(0<=d && d<=7);
	return table[d].getMask64(pos);
      }
      friend bool operator==(const MobilityTable& mt1,const MobilityTable& mt2);
    };
    std::ostream& operator<<(std::ostream& os,MobilityTable const& mt);
    bool operator==(const MobilityTable&,const MobilityTable&);
  }
}
#endif /* _MOBILITY_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
/* mobilityTable.h
 */
#ifndef _MOBILITY_TABLE_H
#define _MOBILITY_TABLE_H
#include "osl/direction.h"
#include "osl/misc/carray.h"
#include "osl/state/simpleState.h"
#include <cassert>
#include <iosfwd>
#undef USE_MMX

namespace osl
{
  namespace mobility
  {
    typedef char v8qi __attribute__ ((vector_size (8)));
    union MMX {
      unsigned long long lv;
      CArray<unsigned char,8> uc;
      v8qi v8;
    }  __attribute__((aligned(8)));
    /**
     * 駒毎に指定の方向の利きを持つ最後のPosition
     * 自分の駒への利きも含む
     * EDGEまでいく
     * 方向は「黒」から見た方向に固定
     * そもそもそちらに利きがない場合はSTANDにある場合は0
     */
    class MobilityContent
    {
      MMX v;
    public:
      MobilityContent() {
	clear();
      }
      void clear(){
	v.lv=0ull;
      }
      const Position operator[](int num) const{
	assert(32<=num && num<=39);
	return Position::makeDirect(v.uc[num-32]);
      }
      void set(int num,Position pos){
	assert(32<=num && num<=39);
	v.uc[num-32]=static_cast<unsigned char>(pos.uintValue());
      }
      unsigned char getMask(const Position pos) const;
      unsigned long long getMask64(const Position pos) const;
    };
    std::ostream& operator<<(std::ostream& os,MobilityContent const& mc);

    class MMXTable {
      CArray<MMX,256> content __attribute__((aligned(8)));
    public:
      MMXTable();
      const MMX operator[](int i) const{
	return content[i];
      }
    };

    extern MMXTable MMX_Table;

    inline unsigned char osl::mobility::MobilityContent::getMask(Position pos) const{
#ifdef USE_MMX
      v8qi mask=__builtin_ia32_pcmpeqb(MMX_Table[pos.index()],(v8qi)(v.v8));
      return __builtin_ia32_pmovmskb(mask);
#else
      unsigned char ret=0;
      for(int i=0;i<8;i++)
	if(Position::makeDirect(v.uc[i])==pos)
	  ret|=(1<<i);
      return ret;
#endif
    }
    inline unsigned long long osl::mobility::MobilityContent::getMask64(Position pos) const{
      unsigned long long x=MMX_Table[pos.index()].lv^v.lv;
      unsigned long long y=(x&0x7f7f7f7f7f7f7f7full)+0x7f7f7f7f7f7f7f7full;
      return ~(x|y|0x7f7f7f7f7f7f7f7full);
    }
    /**
     * 駒番号からMobilityContentを得る
     */
    class MobilityTable
    {
      CArray<MobilityContent,8> table __attribute__((aligned(16)));
    public:
      MobilityTable(){}
      MobilityTable(SimpleState const& state);
      const MobilityContent& operator[](int d) const{
	assert(0<=d && d<=7);
	return table[d];
      }
      void set(int d,int num,Position pos){
	assert(0<=d && d<=7);
	return table[d].set(num,pos);
      }
      unsigned char getMask(int d,Position pos) const{
	assert(0<=d && d<=7);
	return table[d].getMask(pos);
      }
      unsigned long long getMask64(int d,Position pos) const{
	assert(0<=d && d<=7);
	return table[d].getMask64(pos);
      }
      friend bool operator==(const MobilityTable& mt1,const MobilityTable& mt2);
    };
    std::ostream& operator<<(std::ostream& os,MobilityTable const& mt);
    bool operator==(const MobilityTable&,const MobilityTable&);
  }
}
#endif /* _MOBILITY_TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
