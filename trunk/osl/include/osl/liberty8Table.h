/* liberty8Table.h
 */
#ifndef _LIBERTY8TABLE_H
#define _LIBERTY8TABLE_H
#include "osl/carray.h"
#include "osl/board.h"
#include "osl/ptype.h"
#include "osl/nearMask.h"
#include <iosfwd>
namespace osl{

  /**
   * 黒が攻めていて, 白の玉+ smallOffsetの位置が一番近い
   */
  struct LongEffect8{
    friend std::ostream& operator<<(std::ostream& os,LongEffect8 const& longEffect); 
#if 1
    /**
     * こちらの素直な実装の方が速いようだ。
     */
    char smallOffset;
    unsigned char mask[3];
  public:
    LongEffect8():smallOffset(0){
      mask[0]=mask[1]=mask[2]=0;
    }
    Offset getOffset() const{
      return static_cast<Offset>(smallOffset);
    }
    void setOffset(Offset o){
      smallOffset=static_cast<char>(o);
    }
    unsigned int getMask(int index) const{
      return static_cast<unsigned int>(mask[index]);
    }
    void setMask(int index,unsigned int val) {
      mask[index]=static_cast<unsigned char>(val);
    }
#else
    int val;
  public:
    LongEffect8():val(0){}
    Offset getOffset() const{
      return static_cast<Offset>(val>>24);
    }
    void setOffset(Offset o){
      val=(val&0xffffff)|(o<<24);
    }
    unsigned int getMask(int index) const{
      return static_cast<unsigned int>((val>>(index*8))&0xff);
    }
    void setMask(int index,unsigned int mask){
      val=(val& ~(0xff<<(index*8)))|(mask<<(index*8));
    }
#endif
  };
  class Liberty8Table{
    CArray<unsigned char,OFFSET32_SIZE> shortMask[PTYPE_SIZE];
    CArray<LongEffect8,OFFSET32_SIZE> longEffect[PTYPE_SIZE];
    CArray<LongEffect8,OFFSET32_SIZE> longEffect2;
    LongEffect8 longEffectOf(Ptype ptype,int dx,int dy);
  public:
    Liberty8Table();
    /**
     * P側のptypeのfromにある駒がtoにある Pの反対側の駒の周囲
     * にどういう短い利き(長い利きの隣で利きを伸ばすと8近傍内に
     * 伸ばせる場合を除く)を持つかを返す
     * directでなくても,targetの駒を挟んだ反対側ならOKとする
     * 利きがあるところは0でそうでないところは1とする
     */
     template<Player P>
    NearMask getShortMask(Ptype ptype,Position from, Position to) const{
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return static_cast<NearMask>(shortMask[ptype][static_cast<int>(offset32)-OFFSET32_MIN]);
    }
    /**
     * P側のptypeのfromにある駒がtoにある Pの反対側の駒の周囲
     * にどういう長い利き(長い利きの隣で利きを伸ばすと8近傍内に
     * 伸ばせる場合を含む)を持つかを返す
     */
    template<Player P>
    LongEffect8 getLongEffect(Ptype ptype,Position from, Position to) const{
      assert(isValid(ptype) && isOnBoard(from) && isOnBoard(to));
      assert(ptypeTable.hasLongMove(ptype));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return longEffect[ptype][static_cast<int>(offset32)-OFFSET32_MIN];
    }
    /**
     * 飛車, 龍が王の斜めの位置にいて, 両方向に長い利きを持つ場合の
     * テーブル
     */
    template<Player P>
    LongEffect8 getLongEffect2(Position from, Position to) const{
      assert(isOnBoard(from) && isOnBoard(to));
      Offset32 offset32=makeBlackOffset32<P>(positionDiff(to,from));
      return longEffect2[static_cast<int>(offset32)-OFFSET32_MIN];
    }
  };

  extern Liberty8Table liberty8Table;
}
#endif /* _LIBERTY8TABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

