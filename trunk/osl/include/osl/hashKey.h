/* hashKey.h
 */
#ifndef _HASH_KEY_H
#define _HASH_KEY_H

#include "osl/piece.h"
#include <iostream>
namespace osl
{
  /**
   * HashKeyのクラス
   * とりあえず96bitでやってみる?
   */
  class HashKey{
    unsigned int v[3];
  public:
    unsigned int value(int i) const { return v[i]; }
    
    HashKey();
    HashKey(int v0,int v1,int v2);
    void setRandom();
    friend std::ostream& operator<<(std::ostream& os,const HashKey& h);
    friend bool operator==(const HashKey& h1,const HashKey& h2){
      if(h1.v[0]!=h2.v[0]) return false;
      if((h1.v[1]!=h2.v[1])||(h1.v[2]!=h2.v[2])){
	std::cerr << "Hash collision detected" << std::endl;
	return false;
      }
      return true;
    }
    friend bool operator!=(const HashKey& h1,const HashKey& h2){
      return !(h1==h2);
    }
    friend HashKey operator+(const HashKey& h1,const HashKey& h2){
      return HashKey(h1.v[0]+h2.v[0],h1.v[1]+h2.v[1],h1.v[2]+h2.v[2]);
    }
    friend HashKey operator-(const HashKey& h1,const HashKey& h2){
      return HashKey(h1.v[0]-h2.v[0],h1.v[1]-h2.v[1],h1.v[2]-h2.v[2]);
    }
    friend HashKey& operator+=(HashKey& h1,const HashKey& h2){
      h1.v[0]+=h2.v[0];
      h1.v[1]+=h2.v[1];
      h1.v[2]+=h2.v[2];
      return h1;
    }
    friend HashKey& operator-=(HashKey& h1,const HashKey& h2){
      h1.v[0]-=h2.v[0];
      h1.v[1]-=h2.v[1];
      h1.v[2]-=h2.v[2];
      return h1;
    }
    template<typename State>
    static HashKey calcHash(State const& state);
  };
  template<typename State>
  HashKey HashKey::calcHash(State const& state){
    HashKey v(0,0,0);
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
