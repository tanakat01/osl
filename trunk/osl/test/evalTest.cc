#include "evalTest.h"
#include "osl/eval.h"
#include "osl/record.h"
#include "osl/csa.h"
#include "osl/hash.h"
#include "osl/numComplexEffect.h"
#include <fstream>
using namespace osl;
void evalTest::setUp(){
#if __GNUC__==2
  std::istrstream 
#else
  std::istringstream 
#endif
  iss1(
"P1-KY-KE-GI-KI *  * -HI-KE-KY\n"
"P2 * -HI *  * -KA-OU *  *  * \n"
"P3-FU * -FU-FU-FU * -GI-FU-FU\n"
"P4 *  *  *  *  * -FU *  *  * \n"
"P5 * -FU * +KA *  *  *  *  * \n"
"P6 *  * +FU *  *  * +FU * +FU\n"
"P7+FU+FU * +FU+FU+FU+KE *  * \n"
"P8 * +GI+KI *  *  * +GI *  * \n"
"P9+KY+KE *  * +OU+KI *  * +KY\n"
"P+00FU\n"
"P+00FU\n"
"P+00KI\n"
"+\n");
  ICsaRecordStream irs1(iss1);
  Record rec1;
  irs1.load(&rec1);
  state=irs1.getState();
}

typedef EffectState<BitSimpleState,NumComplexEffectTable<BitSimpleState> > NumEffectState;
typedef HashState<NumEffectState,HashKey> EffectHashState;
typedef EvalState<EffectHashState,PieceEval > EffectEvalState; 

static void testFileShow(std::string const& fileName){
  std::cout << "testFileShow(" << fileName << ")" << std::endl;
  std::ifstream ifs(fileName.c_str());
  ICsaRecordStream irs(ifs);
  Record rec;
  irs.load(&rec);
  BitSimpleState state=rec.getInitialState();
  NumEffectState neState(state);
  EffectHashState hState(neState);
  EffectEvalState eState(hState);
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
  NumEffectState neState(state);
  EffectHashState hState(neState);
  EffectEvalState eState(hState);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    eState.doMove(move);
    CPPUNIT_ASSERT( eState.isConsistent(true) ||
		    (std::cout << eState << move << std::endl,0)
		    );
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


void evalTest::testSimpleEval(){
  NumEffectState neState(state);
  EffectHashState hState(neState);
  EffectEvalState eState(hState);
  int ret=eState.getVal();
  CPPUNIT_ASSERT(-500==ret ||(std::cout << "ret\t" << ret << std::endl,0));
}


void evalTest::testSoma(){
  NumEffectState neState(state);
  EffectHashState hState(neState);
  EffectEvalState eState(hState);
  int ret=eState.template getValWithMove<BLACK>( newMove(newPosition(6,5),newPosition(2,1),PBISHOP,KNIGHT,true,BLACK) );
  CPPUNIT_ASSERT(-1300==ret ||(std::cout << "ret\t" << ret << std::endl,0));
  int ret1=eState.template getValWithMove<BLACK>( newMove(newPosition(6,5),newPosition(5,4),BISHOP,PTYPE_EMPTY,false,BLACK) );
  CPPUNIT_ASSERT(-2100==ret1 ||(std::cout << "ret\t" << ret1 << std::endl,0));
}
