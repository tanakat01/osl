#include <osl/hash.h>
#if __GNUG__ >= 3
#  include <ext/hash_map>
#else
#  include <hash_map>
#endif
#include <cstdlib>
#include <iomanip>

namespace osl{

  const HashGenTable hashGenTable;

  hash_map<int,int> ii;
  hash_map<HashKey,int> m;
}

std::ostream& osl::operator<<(std::ostream& os,const HashKey& h){
  return os << std::setbase(16) << std::setfill('0') << std::setw(8) <<
    h.v[0] << ':' << h.v[1] << ':' << h.v[2] << std::setbase(10);
}

void osl::HashKey::setRandom(){
  v[0]=(unsigned int)random(); 
  v[1]=(unsigned int)random(); 
  v[2]=(unsigned int)random();
}

osl::HashGenTable::HashGenTable(){
  srandom(0);
  for(int j=0;j<PTYPEO_SIZE;j++){
    for(int i=0;i<POSITION_SIZE;i++)
      hashKey[i][j].setRandom();
  }
}
