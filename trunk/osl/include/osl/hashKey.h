/* hashKey.h
 */
#ifndef _HASH_KEY_H
#define _HASH_KEY_H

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
  class HashKey
  {
  private:
#ifdef HASH_KEY_128_BIT
    CArray<unsigned int,4> v;
#else
    CArray<unsigned int,3> v;
#endif
  public:
    /** make zero initialized key */
    HashKey()
    {
      v[0]=0;
      v[1]=0;
      v[2]=0;
#ifdef HASH_KEY_128_BIT
      v[3]=0;
#endif
    }
    HashKey(int v0,int v1,int v2, int v3)
    {
      v[0]=v0; v[1]=v1; v[2]=v2; 
#ifdef HASH_KEY_128_BIT
      v[3]=v3;
#endif
    }

    bool isSameBoard(const HashKey& key) const
    {
      return (v[0] == key.v[0])
	&& (v[1] == key.v[1]);
    }

    void setRandom();
    void changeTurn() { v[0]^=1; }
    void setPlayer(Player p) { v[0] |= playerToIndex(p); }

    HashKey& operator+=(const HashKey& r)
    {
      v[0] += r.v[0];      v[1] += r.v[1];      v[2] += r.v[2];
#ifdef HASH_KEY_128_BIT
      v[3] += r.v[3];
#endif
      return *this;
    }
    HashKey& operator-=(const HashKey& r)
    {
      v[0] -= r.v[0];      v[1] -= r.v[1];      v[2] -= r.v[2];
#ifdef HASH_KEY_128_BIT
      v[3] -= r.v[3];
#endif
      return *this;
    }

    bool isPlayerOfTurn(Player p) const
    {
      return static_cast<int>(v[0] & 1) == playerToIndex(p);
    }
    unsigned int value(int i) const { return v[i]; }
    PieceStand blackStand() const { return PieceStand(v[2]); }
      
    static HashKey calcHash(const SimpleState& state);

    HashKey newHashWithMove(Move move) const;

    PtypeO doSimpleMove(const SimpleState& state,
			Position from, Position to, int promoteMask);
    void doDropMove(const SimpleState&, Position to,Ptype ptype);
    void doCaptureMove(const SimpleState& state,
		       Position from, Position to, Piece p1, int promoteMask);
  };

  std::ostream& operator<<(std::ostream& os,const HashKey& h);

  inline bool operator==(const HashKey& l,const HashKey& r){
    return (l.value(0)==r.value(0))
      && (l.value(1)==r.value(1))
      && (l.value(2)==r.value(2))
#ifdef HASH_KEY_128_BIT
      && (l.value(3)==r.value(3))
#endif
      ;
  }
  inline bool operator<(const HashKey& l,const HashKey& r){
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
  inline bool operator!=(const HashKey& h1,const HashKey& h2){
    return !(h1==h2);
  }

  class HashGenTable
  {
    CArray2d<HashKey,POSITION_SIZE,PTYPEO_SIZE> hashKey;
  public:
    HashGenTable();
    void addHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValidPtypeO(ptypeo));
      hk+=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
    void subHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValidPtypeO(ptypeo));
      hk-=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
  };
  extern const HashGenTable hashGenTable;

  inline 
  PtypeO HashKey::
  doSimpleMove(const SimpleState& state,
	       Position from, Position to, int promoteMask) 
  {
    const PtypeO ptypeo=getPtypeO(state.getPieceAt(from));
    const PtypeO newPtypeo=promoteWithMask(ptypeo,promoteMask);
    hashGenTable.subHashKey(*this,from,ptypeo);
    hashGenTable.addHashKey(*this,to,newPtypeo);
    return newPtypeo;
  }
  inline
  void HashKey::
  doDropMove(const SimpleState& state, Position to,Ptype ptype)
  {
    const Player p=state.getTurn();
    hashGenTable.subHashKey(*this,OFFBOARD,newPtypeO(p,ptype));
    hashGenTable.addHashKey(*this,to,newPtypeO(p,ptype));
  }
  inline
  void HashKey::
  doCaptureMove(const SimpleState& state,
		Position from, Position to, Piece p1, int promoteMask)
  {
    const Ptype capturePtype=getPtype(p1);
    const Piece p0=state.getPieceAt(from);
    const Piece newPiece=promoteWithMask(p0,promoteMask);
    const Player p=state.getTurn();
    // 取った駒
    hashGenTable.subHashKey(*this,to,newPtypeO(alt(p),capturePtype));
    hashGenTable.addHashKey(*this,OFFBOARD,newPtypeO(p,unpromote(capturePtype)));
    // 移動した駒
    hashGenTable.subHashKey(*this,from,getPtypeO(p0));
    hashGenTable.addHashKey(*this,to,getPtypeO(newPiece));
  }
} // namespace osl


#if __GNUG__ >= 3
namespace __gnu_cxx
#else
namespace std
#endif
{
  template <typename T> struct hash;
  template <>
  struct hash<osl::HashKey>{
    unsigned long operator()(const osl::HashKey& h) const{
      return h.value(0);
    }
  };
  // for icc
  inline size_t hash_value(const osl::HashKey& val){
    return val.value(0);
  }
}

#endif /* _HASH_KEY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
