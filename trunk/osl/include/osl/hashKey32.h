/* hashKey32.h
 */
#ifndef _HASH_KEY32_H
#define _HASH_KEY32_H

#include "osl/piece.h"
#include "osl/move.h"
#include "osl/pieceStand.h"
#include "osl/simpleState.h"
#include "osl/carray.h"

#ifndef NDEBUG
#  define HASH_KEY_128_BIT
#endif

namespace osl
{
  /**
   * 局面(手番，持駒含む)を不可逆圧縮して符号化する.
   * 盤上の駒の zoblist hash
   * v[0] の下位一ビットは手番用途に用いる 
   * v[2] は 先手の持駒として使用する
   * (駒落戦の情報がテーブルに混じらない限り，後手の持駒の管理は冗長) 
   */
  class HashKey32
  {
  private:
#ifdef HASH_KEY_128_BIT
    CArray<unsigned int,4> v;
#else
    CArray<unsigned int,3> v;
#endif
  public:
    /** make zero initialized key */
    HashKey32()
    {
      v[0]=0;
      v[1]=0;
      v[2]=0;
#ifdef HASH_KEY_128_BIT
      v[3]=0;
#endif
    }
    HashKey32(unsigned int v0,unsigned int v1,unsigned int v2, unsigned int v3)
    {
      v[0]=v0; v[1]=v1; v[2]=v2; 
#ifdef HASH_KEY_128_BIT
      v[3]=v3;
#endif
    }

    bool isSameBoard(const HashKey32& key) const
    {
      return (v[0] == key.v[0])
	&& (v[1] == key.v[1]);
    }


    HashKey32& operator+=(const HashKey32& r)
    {
      v[0] += r.v[0];      v[1] += r.v[1];      v[2] += r.v[2];
#ifdef HASH_KEY_128_BIT
      v[3] += r.v[3];
#endif
      return *this;
    }
    HashKey32& operator-=(const HashKey32& r)
    {
      v[0] -= r.v[0];      v[1] -= r.v[1];      v[2] -= r.v[2];
#ifdef HASH_KEY_128_BIT
      v[3] -= r.v[3];
#endif
      return *this;
    }

    PieceStand blackStand() const { return PieceStand(v[2]); }
      
   void changeTurn() { v[0]^=1; }
    void setPlayer(Player p) { 
      /**
       * setされていない状況でだけ使うべし．
       */
      assert((v[0]&1)==0);
      v[0] |= playerToIndex(p); 
    }
    bool isPlayerOfTurn(Player p) const
    {
      return static_cast<int>(v[0] & 1) == playerToIndex(p);
    }
     unsigned int value(int i) const { return v[i]; }
     void setValue(int i,unsigned int val) { v[i]=val; }
     int size() const{
#ifdef HASH_KEY_128_BIT
       return 4;
#else
       return 3;
#endif
     }

  };

  inline bool operator==(const HashKey32& l,const HashKey32& r){
    return (l.value(0)==r.value(0))
      && (l.value(1)==r.value(1))
      && (l.value(2)==r.value(2))
#ifdef HASH_KEY_128_BIT
      && (l.value(3)==r.value(3))
#endif
      ;
  }
  inline bool operator<(const HashKey32& l,const HashKey32& r){
#ifdef HASH_KEY_128_BIT
    const int maxid = 3;
#else
    const int maxid = 2;
#endif    
    for (int i=0; i<maxid; ++i)
      if (l.value(i)!=r.value(i))
	return l.value(i)<r.value(i);
    return l.value(maxid)<r.value(maxid);
  }
  inline bool operator!=(const HashKey32& h1,const HashKey32& h2){
    return !(h1==h2);
  }
}
#endif /* _HASH_KEY32_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
