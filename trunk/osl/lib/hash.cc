#include "osl/hash.h"
#include <boost/random/mersenne_twister.hpp>
// #include <cstdlib>
#include <iomanip>

namespace osl{

  static boost::mt11213b mtRandom;
  const HashGenTable hashGenTable;

std::ostream& operator<<(std::ostream& os,const osl::HashKey& h){
  os << std::setfill('0') << std::setbase(16) << std::setw(8);
  for (int i=0; i<3; ++i)
    os << ':' << h.value(i);
#ifdef HASH_KEY_128_BIT
  os << ':' << h.value(3);
#endif
  return os << ':' << std::setbase(10);
}

osl::HashKey::HashKey(){
  v[0]=0;
  v[1]=0;
  v[2]=0;
#ifdef HASH_KEY_128_BIT
  v[3]=0;
#endif
}

osl::HashKey::HashKey(int v0,int v1,int v2, int v3){
  v[0]=v0; v[1]=v1; v[2]=v2; 
#ifdef HASH_KEY_128_BIT
  v[3]=v3;
#endif
}

osl::HashKey::HashKey(HashKey const& hash){
  v[0]=hash.v[0]; v[1]=hash.v[1]; v[2]=hash.v[2]; 
#ifdef HASH_KEY_128_BIT
  v[3]=hash.v[3];
#endif
}

void osl::HashKey::setRandom(){
  v[0]=((unsigned int)mtRandom() & (~1)); // 下位一ビットは手番用途に開けておく
  v[1]=(unsigned int)mtRandom(); 
  v[2]=(unsigned int)mtRandom();
#ifdef HASH_KEY_128_BIT
  v[3]=(unsigned int)mtRandom();
#endif
}

osl::HashGenTable::HashGenTable(){
  // srandom(0);
  for(int j=0;j<PTYPEO_SIZE;j++){
    for(int i=0;i<POSITION_SIZE;i++)
      hashKey[i][j].setRandom();
  }
}
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
