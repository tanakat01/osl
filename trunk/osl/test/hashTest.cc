#include "hashTest.h"
#include "osl/simpleHashState.h"
#include "osl/record.h"
#include "osl/csa.h"
#include <fstream>
#if __GNUG__ >= 3
#  include <ext/hash_map>
#else
#  include <hash_map>
#endif

CPPUNIT_TEST_SUITE_REGISTRATION(hashTest);

using namespace osl;

void hashTest::testShow(){
  hash_map<HashKey,int> m; 
}

//typedef HashState<BitSimpleState,HashKey> SimpleHashState;
static void testDiffFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  SimpleHashState hState(rec.getInitialState());
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];

    // isConsistent で十分な気がするが do/undo してもhash が変わらないことを強く確認してみる
    const HashKey before = hState.getHash();
    hState.doMove(move);
    hState.undoMove(move);
    CPPUNIT_ASSERT_EQUAL(before, hState.getHash());
    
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
