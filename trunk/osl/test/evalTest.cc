#include <osl/record.h>
#include <osl/csa.h>
#include <fstream>
#include "evalTest.h"
using namespace osl;
void evalTest::setUp(){
}

typedef EvalState<BitSimpleState,PieceEval<BitSimpleState> > SimpleEvalState;
static void testFileShow(std::string const& fileName){
  std::cout << "testFileShow(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  SimpleEvalState eState(state);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
    std::cout << eState;
    std::cout << eState.getVal() << std::endl;
    std::cout << Progress(eState).getVal() << std::endl << std::endl;
  }
}

void evalTest::testShow(){
  std::ifstream ifs("./kifdat/FILES");
  for(int i=0;i<5 && !ifs.eof() ; i++){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testFileShow("./kifdat/" + fileName);
  }
}

static void testFileConsistent(std::string const& fileName){
  std::cout << "testFileConsistent(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  SimpleEvalState eState(state);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
    CPPUNIT_ASSERT( eState.isConsistent() );
  }
  for(int i=(int)(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    eState.undoMove(move);
    CPPUNIT_ASSERT( eState.isConsistent() );
  }
}

void evalTest::testConsistent(){
  std::ifstream ifs("./kifdat/FILES");
  for(int i=0;i<100 && !ifs.eof() ; i++){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testFileConsistent("./kifdat/" + fileName);
  }
}

#ifdef MAIN
int main(int ac,char **ag){
  CppUnit::TextTestRunner runner;
  runner.addTest( evalTest::suite());
  runner.run();
  return 0;
}
#endif

