/* hashKey.h
 */
#ifndef _HASH_KEY_H
#define _HASH_KEY_H

#include "osl/piece.h"
#include "osl/move.h"

#ifndef NDEBUG
#  define HASH_KEY_128_BIT
#endif
namespace osl
{
  /**
   * HashKeyのクラス
   * とりあえず96bitでやってみる
   */
  class HashKey{
  private:
    /** v[0] の下位一ビットは手番用途に開けておく */
#ifdef HASH_KEY_128_BIT
    unsigned int v[4];
#else
    unsigned int v[3];
#endif
  public:
    /** make zero initialized key */
    HashKey();
    HashKey(int v0,int v1,int v2, int v3);
    HashKey(HashKey const& hashKey);
    void setRandom();
    void xorPlayer() {
      v[0]^=1;
    }
    void setPlayer(Player p) {
      v[0] |= playerToIndex(p);
    }
    bool isPlayerOfTurn(Player p) const
    {
      return static_cast<int>(v[0] & 1) == playerToIndex(p);
    }
    HashKey& operator+=(const HashKey& r){
      v[0] += r.v[0];
      v[1] += r.v[1];
      v[2] += r.v[2];
#ifdef HASH_KEY_128_BIT
      v[3] += r.v[3];
#endif
      return *this;
    }
    HashKey& operator-=(const HashKey& r){
      v[0] -= r.v[0];
      v[1] -= r.v[1];
      v[2] -= r.v[2];
#ifdef HASH_KEY_128_BIT
      v[3] -= r.v[3];
#endif
      return *this;
    }

    unsigned int value(int i) const { return v[i]; }
    template<typename State>
    static HashKey calcHash(State const& state);

    HashKey newHashWithMove(Move move) const;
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
  inline HashKey operator+(const HashKey& l,const HashKey& r){
    HashKey result(l);
    result += r;
    return result;
  }
  inline HashKey operator-(const HashKey& l,const HashKey& r){
    HashKey result(l);
    result -= r;
    return result;
  }

  template<typename State>
  HashKey HashKey::calcHash(State const& state){
    HashKey v;
    for(int num=0;num<40;num++){
      if(state.getOffBoardMask(BLACK).isSet(num)){
	hashGenTable.addHashKey(v,OFFBOARD,
				newPtypeO(BLACK,numTable.getPtype(num)));
      }
      else if(state.getOffBoardMask(WHITE).isSet(num)){
	hashGenTable.addHashKey(v,OFFBOARD,
				newPtypeO(WHITE,numTable.getPtype(num)));
      }
      else{
	Piece p=state.getPieceOf(num);
	//	PtypeO ptypeo=getPtypeO(p);
	hashGenTable.addHashKey(v,getPosition(p),getPtypeO(p));
      }
    }
    v.setPlayer(state.getTurn());
    return v;
  }

  class HashGenTable{
    CArray2d<HashKey,POSITION_SIZE,PTYPEO_SIZE> hashKey;
  public:
    HashGenTable();
    void addHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValid(ptypeo));
      hk+=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
    void subHashKey(HashKey& hk,Position pos,PtypeO ptypeo) const{
      assert(isValid(pos) && isValid(ptypeo));
      hk-=hashKey[pos][ptypeo-PTYPEO_MIN];
    }
  };
  extern const HashGenTable hashGenTable;

  /**
   * hash.h から移動し、メンバ関数にする
   */
  inline HashKey HashKey::newHashWithMove(Move move) const
  {
    HashKey ret(*this);
    Position from=getFrom(move);
    Position to=getTo(move);
    Ptype capturePtype=getCapturePtype(move);
    PtypeO ptypeO=getPtypeO(move);
    PtypeO oldPtypeO=getOldPtypeO(move) ;
    if(capturePtype!=PTYPE_EMPTY){
      PtypeO capturePtypeO=newPtypeO(alt(getPlayer(move)),capturePtype);
      PtypeO capturedPtypeO=captured(capturePtypeO);

      hashGenTable.subHashKey(ret,to,capturePtypeO);
      hashGenTable.addHashKey(ret,OFFBOARD,capturedPtypeO);

      hashGenTable.subHashKey(ret,from,oldPtypeO);
      hashGenTable.addHashKey(ret,to,ptypeO);
    }
    else{
      hashGenTable.subHashKey(ret,from,oldPtypeO);
      hashGenTable.addHashKey(ret,to,ptypeO);
    }
    ret.xorPlayer();
    return ret;
  }
  
} // namespace osl

#if __GNUG__ >= 3
using namespace __gnu_cxx;
namespace __gnu_cxx
#else
using namespace std;
namespace std
#endif
{
  template <typename T> struct hash;
  struct hash<osl::HashKey>{
    unsigned long operator()(const osl::HashKey& h) const{
      return h.value(0);
    }
  };
  // for icc
  static inline size_t hash_value(const osl::HashKey& val){
    return val.value(0);
  }
}


#endif /* _HASH_KEY_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
