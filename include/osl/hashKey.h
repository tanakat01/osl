/* hashKey.h
 */
#ifndef _HASH_KEY_H
#define _HASH_KEY_H

#include "osl/piece.h"
// EXTRA_HASH_KEY は 128bit でも不安になったときに用いる
// #define EXTRA_HASH_KEY

namespace osl
{
  /**
   * HashKeyのクラス
   * とりあえず96bitでやってみる?
   * 現在 デバッグのために128bit に
   *
   * EXTRA_HASH_KEY は HashKey128 というクラスを作って，素の HashKey を二つ持たせると
   * コードを汚さずにすむし簡単
   */
  class HashKey{
  private:
    unsigned int v[4];
#ifdef EXTRA_HASH_KEY
    unsigned int extra[4];
#endif
  public:
    /** make zero initialized key */
    HashKey();
    HashKey(int v0,int v1,int v2, int v3
#ifdef EXTRA_HASH_KEY
	    ,int e0, int e1, int e2, int e3
#endif
      );
    void setRandom();
    void xorPlayer(Player p) {
      v[0]^=static_cast<unsigned int>(p);
    }
    HashKey& operator+=(const HashKey& r){
      v[0] += r.v[0];
      v[1] += r.v[1];
      v[2] += r.v[2];
      v[3] += r.v[3];
#ifdef EXTRA_HASH_KEY
      extra[0] += r.extra[0];
      extra[1] += r.extra[1];
      extra[2] += r.extra[2];
      extra[3] += r.extra[3];
#endif
      return *this;
    }
    HashKey& operator-=(const HashKey& r){
      v[0] -= r.v[0];
      v[1] -= r.v[1];
      v[2] -= r.v[2];
      v[3] -= r.v[3];
#ifdef EXTRA_HASH_KEY
      extra[0] -= r.extra[0];
      extra[1] -= r.extra[1];
      extra[2] -= r.extra[2];
      extra[3] -= r.extra[3];
#endif
      return *this;
    }

    unsigned int value(int i) const { return v[i]; }
#ifdef EXTRA_HASH_KEY
    unsigned int extraValue(int i) const { return extra[i]; }
#endif    
    template<typename State>
    static HashKey calcHash(State const& state);
  };

  std::ostream& operator<<(std::ostream& os,const HashKey& h);
  inline bool operator==(const HashKey& l,const HashKey& r){
    return (l.value(0)==r.value(0))
      && (l.value(1)==r.value(1))
      && (l.value(2)==r.value(2))
      && (l.value(3)==r.value(3));
  }
  inline bool operator<(const HashKey& l,const HashKey& r){
    for (int i=0; i<3; ++i)
      if (l.value(i)!=r.value(i))
	return l.value(i)<r.value(i);
    return l.value(3)<r.value(3);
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
    v.xorPlayer(state.getTurn());
    return v;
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
