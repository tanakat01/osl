/* hashKey32.h
 */
#ifndef _HASH_KEY32_H
#define _HASH_KEY32_H

#include "osl/mtRandom.h"
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/pieceStand.h"
#include "osl/simpleState.h"
#include "osl/carray.h"

namespace osl
{
  /**
   * 局面(手番，持駒含む)を不可逆圧縮して符号化する.
   * 盤上の駒の zoblist hash
   * v[0] の下位一ビットは手番用途に用いる 
   * v[2] は 先手の持駒として使用する
   * v[3]-[5] は盤面の保険
   * (駒落戦の情報がテーブルに混じらない限り，後手の持駒の管理は冗長) 
   */
  class HashKey32
  {
  private:
    CArray<unsigned int,6> v;
  public:
    /** make zero initialized key */
    HashKey32()
    {
      v[0]=0;
      v[1]=0;
      v[2]=0;
      v[3]=0;
      v[4]=0;
      v[5]=0;
    }
    HashKey32(unsigned int v0,unsigned int v1,unsigned int v2, unsigned int v3,
	      unsigned int v4, unsigned int v5)
    {
      v[0]=v0; v[1]=v1; v[2]=v2; v[3]=v3; v[4]=v4; v[5]=v5; 
    }

    bool isSameBoard(const HashKey32& key) const
    {
      return (v[0] == key.v[0]) && (v[1] == key.v[1])
	// v[2] は駒台
	&& (v[3] == key.v[3])
	&& (v[4] == key.v[4])
	&& (v[5] == key.v[5])
	;
    }


    HashKey32& operator+=(const HashKey32& r)
    {
      v[0] += r.v[0];   v[1] += r.v[1]; v[2] += r.v[2];
      v[3] += r.v[3];	v[4] += r.v[4]; v[5] += r.v[5];
      return *this;
    }
    HashKey32& operator-=(const HashKey32& r)
    {
      v[0] -= r.v[0];   v[1] -= r.v[1]; v[2] -= r.v[2];
      v[3] -= r.v[3];	v[4] -= r.v[4]; v[5] -= r.v[5];
      return *this;
    }

    PieceStand blackStand() const { return PieceStand(v[2]); }
      
    void changeTurn() { v[0]^=1; }
    /**
     * setされていない状況でだけ使うべし．
     */
    void setPlayer(Player p) 
    { 
      assert((v[0]&1)==0);
      v[0] |= playerToIndex(p); 
    }
    bool isPlayerOfTurn(Player p) const
    {
      return static_cast<int>(v[0] & 1) == playerToIndex(p);
    }
    size_t value(unsigned int i) const 
    {
      assert(i<v.capacity()); 
      return v[i]; 
    }
    unsigned int size() const
    {
      return v.capacity();
    }
    void setRandom(){
      v[0]=((unsigned int)mtRandom() & (~1)); // 下位一ビットは手番用途に開けておく
      v[1]=(unsigned int)mtRandom(); 
      v[2]=0;			// reserved for PieceStand
      v[3]=(unsigned int)mtRandom();
      v[4]=(unsigned int)mtRandom();
      v[5]=(unsigned int)mtRandom();
    }
  };

  inline bool operator==(const HashKey32& l,const HashKey32& r)
  {
    return (l.value(0)==r.value(0))
      && (l.value(1)==r.value(1))
      && (l.value(2)==r.value(2))
      && (l.value(3)==r.value(3))
      && (l.value(4)==r.value(4))
      && (l.value(5)==r.value(5));
  }
  inline bool operator<(const HashKey32& l,const HashKey32& r)
  {
    const size_t capacity = l.size();
    for (size_t i=0; i<capacity-1; ++i)
      if (l.value(i) != r.value(i))
	return l.value(i) < r.value(i);
    return l.value(capacity-1) < r.value(capacity-1);
  }
  inline bool operator!=(const HashKey32& h1,const HashKey32& h2)
  {
    return !(h1==h2);
  }
}
#endif /* _HASH_KEY32_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
