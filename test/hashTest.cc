#include <fstream>
#include <osl/record.h>
#include <osl/csa.h>
#include "hashTest.h"
using namespace osl;

void hashTest::testShow(){
  hash_map<HashKey,int> m; 
}

typedef HashState<BitSimpleState,HashKey> SimpleHashState;
static void testDiffFile(const std::string& fileName){
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  SimpleHashState hState(rec.getInitialState());
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    hState.doMove(move);
    CPPUNIT_ASSERT( hState.isConsistent() );
  }
  for(int i=(int)(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    hState.undoMove(move);
    CPPUNIT_ASSERT( hState.isConsistent() );
  }
}


void hashTest::testDiff(){
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  while(!ifs.eof() && ++i<100){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testDiffFile("./kifdat/" + fileName);
  }
}
#ifdef MAIN
int main(int ac,char **ag){
  CppUnit::TextTestRunner runner;
  runner.addTest( hashTest::suite());
  runner.run();
  return 0;
}
#endif
