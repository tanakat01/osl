#include <osl/record.h>
#include <osl/csa.h>
#include <osl/perfmon.h>
#include <iomanip>
#include <fstream>
#include <vector>
#include "effectTest.h"
using namespace osl;

void effectTest::setUp(){
#if __GNUC__==2
  std::istrstream 
#else
  std::istringstream 
#endif
  iss(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n");
  ICsaRecordStream irs(iss);
  Record rec;
  irs.load(&rec);
  state=irs.getState();
}

void effectTest::testShow(){
  std::cout << "Ruke Mask=0x" << std::setbase(16) << PtypeTraits<RUKE>::moveMask << std::endl;
  std::cout << "Ruke Mask=0x" << std::setbase(16) << ptypeTable.getMoveMask(RUKE)<< std::endl;
  for(int i=PTYPEO_MIN;i<=PTYPEO_MAX;i++){
    PtypeO ptypeO=static_cast<PtypeO>(i);
    std::cout << ptypeO << ",0x" << std::setbase(16) <<
      ptypeOToEffectPass.getEffectPass(ptypeO) << std::endl;
  }
}
void effectTest::testMove(){
  EffectState<BitSimpleState,NumBitmapEffectTable> eState(state);
  std::cout << eState;
  // まずは，simple moveを
  // 先手玉を動かす
  eState.doSimpleMove(newPosition(2,9),newPosition(1,8),0);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // knightをpromote
  eState.doSimpleMove(newPosition(1,6),newPosition(2,8),0x80000);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // goldをput
  eState.doPutMove(newPosition(2,9),GOLD);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  // knightでGOLDを取る
  eState.doCaptureMove(newPosition(2,8),newPosition(2,9),eState.getPieceAt(newPosition(2,9)),0);
  eState.setTurn(alt(eState.getTurn()));
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));

  eState.setTurn(alt(eState.getTurn()));
  eState.undoCaptureMove(newPosition(2,8),newPosition(2,9),GOLD,0);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));



  eState.setTurn(alt(eState.getTurn()));
  eState.undoPutMove(newPosition(2,9),GOLD);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));
  eState.setTurn(alt(eState.getTurn()));

  eState.undoSimpleMove(newPosition(1,6),newPosition(2,8),0x80000);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));
  eState.setTurn(alt(eState.getTurn()));
  eState.undoSimpleMove(newPosition(2,9),newPosition(1,8),0);
  std::cout << eState;
  CPPUNIT_ASSERT(eState.isConsistent(true));
}

static void testFile(const std::string& fileName){
  //  std::cout << "testFile(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  EffectState<BitSimpleState,NumBitmapEffectTable> eState(state);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
    CPPUNIT_ASSERT(eState.isConsistent(true) || (std::cout << eState << std::endl, 0));
  }
  //  std::cout << eState << std::endl;
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    eState.undoMove(move);
    CPPUNIT_ASSERT(eState.isConsistent(true));
  }
}

void effectTest::testCsaFiles(){
  std::ifstream ifs("./kifdat/FILES");
  while(!ifs.eof()){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testFile("./kifdat/" + fileName);
  }
}

static void testFileSpeed(const std::string& fileName){
  std::cout << "testSpeed(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  EffectState<BitSimpleState,RotBitmap> rState(state);
  std::cout << rState;
  EffectState<BitSimpleState,NumBitmapEffectTable> eState(state);
  std::vector<osl::Move> moves=rec.getMoves();
  clock_start();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    eState.undoMove(move);
  }
  clock_stop("effect",moves.size()*2);


  long long dummy[81];
  long long dummy1[81];
  clock_start();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
    for(int j=0;j<81;j++){
      dummy[j]=dummy1[j];
    }
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    eState.undoMove(move);
  }
  clock_stop("dummy",moves.size()*2);

  clock_start();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    state.doMove(move);
  }
  for(int i=static_cast<int>(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    state.undoMove(move);
  }
  clock_stop("No effect",moves.size()*2);

}

void effectTest::testSpeed(){
  std::ifstream ifs("./kifdat/FILES");
  while(!ifs.eof()){
    std::string fileName;
    ifs >> fileName;
    if(fileName == "") break;
    testFileSpeed("./kifdat/" + fileName);
  }
}
