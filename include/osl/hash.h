#ifndef _HASH_H
#define _HASH_H
#if __GNUG__ >= 3
#  include <ext/hash_map>
#else
#  include <hash_map>
#endif
#
#include <iostream>
namespace osl{
  // HashKeyのクラス
  // とりあえず96bitでやってみる?
  class HashKey{
  public:
    unsigned int v[3];
    HashKey(int v0,int v1,int v2){
      v[0]=v0; v[1]=v1; v[2]=v2;
    }
    friend bool operator==(const HashKey& h1,const HashKey& h2){
      if(h1.v[1]!=h2.v[1]) return false;
      if(h1.v[2]!=h2.v[2]){
	std::cerr << "Hash collision detected" << std::endl;
	return false;
      }
      return true;
    }
  };
}
#if __GNUG__ >= 3
using namespace __gnu_cxx;
namespace __gnu_cxx
#else
using namespace std;
namespace std
#endif
{
  struct hash<osl::HashKey>{
    unsigned long operator()(const osl::HashKey& h) const{
      return h.v[0];
    }
  };
  // for icc
  static inline size_t hash_value(const osl::HashKey& val){
    return val.v[0];
  }
}
#endif /* _HASH_H */
