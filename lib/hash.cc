#include "osl/hash.h"
#include <boost/random/mersenne_twister.hpp>
// #include <cstdlib>
#include <iomanip>

namespace osl{

  static boost::mt11213b mtRandom;
  const HashGenTable hashGenTable;
}

std::ostream& osl::operator<<(std::ostream& os,const HashKey& h){
  os << std::setbase(16) << std::setfill('0') << std::setw(8);
  for (int i=0; i<4; ++i)
    os << ':' << h.value(i);
#ifdef EXTRA_HASH_KEY
  for (int i=5; i<8; ++i)
    os << ':' << h.value(i);
#endif
  return os << ':' << std::setbase(10);
}

osl::HashKey::HashKey(){
  v[0]=0;
  v[1]=0;
  v[2]=0;
  v[3]=0;
#ifdef EXTRA_HASH_KEY
  extra[0] = 0;
  extra[1] = 0;
  extra[2] = 0;
  extra[3] = 0;
#endif
}

osl::HashKey::HashKey(int v0,int v1,int v2, int v3
#ifdef EXTRA_HASH_KEY
		      ,int e0, int e1, int e2, int e3
#endif
  ){
  v[0]=v0; v[1]=v1; v[2]=v2; v[3]=v3;
#ifdef EXTRA_HASH_KEY
  extra[0] = e0;
  extra[1] = e1;
  extra[2] = e2;
  extra[3] = e3;
#endif
}

void osl::HashKey::setRandom(){
  v[0]=(unsigned int)mtRandom(); 
  v[1]=(unsigned int)mtRandom(); 
  v[2]=(unsigned int)mtRandom();
  v[3]=(unsigned int)mtRandom();
#ifdef EXTRA_HASH_KEY
  extra[0] = mtRandom();
  extra[1] = mtRandom();
  extra[2] = mtRandom();
  extra[3] = mtRandom();
#endif
}

osl::HashGenTable::HashGenTable(){
  // srandom(0);
  for(int j=0;j<PTYPEO_SIZE;j++){
    for(int i=0;i<POSITION_SIZE;i++)
      hashKey[i][j].setRandom();
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
