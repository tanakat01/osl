/* hashKey64.h
 */
#ifndef _HASH_KEY64_H
#define _HASH_KEY64_H

#include "osl/piece.h"
#include "osl/move.h"
#include "osl/pieceStand.h"
#include "osl/simpleState.h"
#include "osl/carray.h"
#include "osl/mtRandom.h"

namespace osl
{
  /**
   * 局面(手番，持駒含む)を不可逆圧縮して符号化する.
   *
   * 
   *
   * 盤上の駒の zoblist hash
   * v[0] の下位一ビットは手番用途に用いる 
   * v[1] は 先手の持駒として使用する
   * (駒落戦の情報がテーブルに混じらない限り，後手の持駒の管理は冗長) 
   */
  class HashKey64
  {
  private:
    CArray<unsigned long long,2> v;
  public: 
    // HashKey32 に比べてビット数が少ないので直すまで使用禁止
    /** make zero initialized key */
    HashKey64()
    {
      v[0]=0uLL;
      v[1]=0uLL;
    }
    HashKey64(unsigned int v0,unsigned int v1,unsigned int v2, 
	      unsigned int v3,unsigned int v4,unsigned int v5)
    {
      v[0]=(static_cast<unsigned long long>(v1)<<32uLL)|
	static_cast<unsigned long long>(v0);
      v[1]=(static_cast<unsigned long long>(v3)<<32uLL)|
	static_cast<unsigned long long>(v2);
    }
  public:

    bool isSameBoard(const HashKey64& key) const
    {
      return (v[0] == key.v[0]);
    }


    HashKey64& operator+=(const HashKey64& r)
    {
      v[0] += r.v[0];      v[1] += r.v[1];
      return *this;
    }
    HashKey64& operator-=(const HashKey64& r)
    {
      v[0] -= r.v[0];      v[1] -= r.v[1];
      return *this;
    }

    PieceStand blackStand() const { 
      return PieceStand((unsigned int)(v[1]&0xffffffffuLL)); 
    }
      
    void changeTurn() { v[0]^=1uLL; }
    /**
     * setされていない状況でだけ使うべし．
     */
    void setPlayer(Player p) 
    { 
      assert((v[0]&1uLL)==0uLL);
      v[0] |= playerToIndex(p); 
    }
    bool isPlayerOfTurn(Player p) const
    {
      return static_cast<int>(v[0] & 1uLL) == playerToIndex(p);
    }
    unsigned long long value(int i) const { 
      assert(i<2);
      return v[i]; 
    }
    unsigned int size() const{
      return v.capacity();
    }
    void setRandom(){
      v[0]=(((unsigned long long)mtRandom()&0xffffffffuLL)<<32)|
    (((unsigned long long)mtRandom()&0xffffffffuLL) & (~1)); // 下位一ビットは手番用途に開けておく
      v[1]=(((unsigned long long)mtRandom()&0xffffffffuLL)<<32); // reserved for PieceStand
    }
    static HashKey64 calcHash(const SimpleState& state);

  };


  inline bool operator==(const HashKey64& l,const HashKey64& r){
    return (l.value(0)==r.value(0))
      && (l.value(1)==r.value(1));
  }
  inline bool operator<(const HashKey64& l,const HashKey64& r){
    if (l.value(0)!=r.value(0))
      return l.value(0)<r.value(0);
#if 1
    return l.value(1)<r.value(1);
#else
    return (l.value(1)&0xffffffffuLL)<(r.value(1)&0xffffffffuLL);
#endif
  }
  inline bool operator!=(const HashKey64& h1,const HashKey64& h2){
    return !(h1==h2);
  }
}
#endif /* _HASH_KEY64_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
