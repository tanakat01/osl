#include "evalTest.h"
#include "recursiveDoUndoMove.h"
#include "osl/record.h"
#include "osl/csaString.h"
#include "osl/csa.h"
#include "osl/evalHashEffectState.h"
#include <fstream>

CPPUNIT_TEST_SUITE_REGISTRATION(evalTest);

using namespace osl;
void evalTest::setUp(){
  state=CsaString(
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
"+\n").getInitialState();
}

void evalTest::testShow(){
  for(int i=PTYPEO_MIN;i<=PTYPEO_MAX;i++){
    PtypeO ptypeO=static_cast<PtypeO>(i);
    std::cout << ptypeO << ",val=" << ptypeEvalTable.getVal(ptypeO);
    if(isPiece(ptypeO)){
      std::cout << ", captureVal=" <<  ptypeEvalTable.getCaptureVal(ptypeO) << std::endl;
      if(isPromoted(ptypeO))
	std::cout << ", promoteVal=" <<  ptypeEvalTable.getPromoteVal(ptypeO);
    }
    std::cout << std::endl;
  }
}

static void testFileConsistent(std::string const& fileName){
  //  std::cout << "testFileConsistent(" << fileName << ")" << std::endl;
  Record rec=CsaFile(fileName).getRecord();
  BitSimpleState state=rec.getInitialState();
  NumEffectState neState(state);
  HashEffectState hState(neState);
  EvalHashEffectState eState(hState);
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
  std::string fileName;
  for(int i=0;i<100 && (ifs >> fileName) ; i++){
    if(fileName == "") 
      break;
    testFileConsistent("./kifdat/" + fileName);
  }
}


void evalTest::testSimpleEval(){
  NumEffectState neState(state);
  HashEffectState hState(neState);
  EvalHashEffectState eState(hState);
  int ret=eState.getVal();
  CPPUNIT_ASSERT(-500==ret ||(std::cout << "ret\t" << ret << std::endl,0));
}


void evalTest::testSoma(){
  NumEffectState neState(state);
  HashEffectState hState(neState);
  EvalHashEffectState eState(hState);
  int ret=eState.template computeValWithMove<BLACK>( newMove(newPosition(6,5),newPosition(2,1),PBISHOP,KNIGHT,true,BLACK) );
  CPPUNIT_ASSERT(-1300==ret ||(std::cout << "ret\t" << ret << std::endl,0));
  int ret1=eState.template computeValWithMove<BLACK>( newMove(newPosition(6,5),newPosition(5,4),BISHOP,PTYPE_EMPTY,false,BLACK) );
  CPPUNIT_ASSERT(-2100==ret1 ||(std::cout << "ret\t" << ret1 << std::endl,0));
}
void evalTest::testBug(){
  BitSimpleState bugState=CsaString(
"P1-KY-KE * -KI *  *  * -KE-KY\n"
"P2 * -OU-GI * -KI * -HI *  * \n"
"P3 * -FU *  * -FU-GI-KA * -FU\n"
"P4 *  * -FU-FU * -FU-FU-FU * \n"
"P5-FU *  *  *  *  *  *  *  * \n"
"P6 *  * +FU * +FU+GI+FU * +FU\n"
"P7 * +FU * +FU * +FU *  *  * \n"
"P8 * +KA+OU * +KI+GI * +HI * \n"
"P9+KY+KE * +KI *  *  * +KE+KY\n"
"P-00FU00FU\n"
"+\n").getInitialState();
  NumEffectState neState(bugState);
  HashEffectState hState(neState);
  EvalHashEffectState eState(hState);
  int ret=eState.template computeValWithMove<BLACK>( newMove(newPosition(5,6),newPosition(5,5),PAWN,PTYPE_EMPTY,false,BLACK) );
  CPPUNIT_ASSERT(-400==ret ||(std::cout << "ret\t" << ret << std::endl,0));
}

int computeValWithMove(EvalHashEffectState& state, Move move) {
  if (getPlayer(move) == BLACK)
    return state.computeValWithMove<BLACK>(move);
  else
    return state.computeValWithMove<WHITE>(move);
}

void testIsEvalValueConsistent(std::string const& fileName){
  Record rec=CsaFile(fileName).getRecord();
  BitSimpleState state=rec.getInitialState();
  NumEffectState neState(state);
  HashEffectState hState(neState);
  EvalHashEffectState eState(hState);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    Move move=moves[i];
    CPPUNIT_ASSERT(EvalHashEffectState::eval_t::isEvalValueConsistent(computeValWithMove(eState, move)));
    eState.doMove(move);
    CPPUNIT_ASSERT(eState.isConsistent(true));
    CPPUNIT_ASSERT(EvalHashEffectState::eval_t::isEvalValueConsistent(eState.getVal()));
  }
  for(int i=(int)(moves.size()-1);i>=0;i--){
    Move move=moves[i];
    eState.undoMove(move);
    CPPUNIT_ASSERT(eState.isConsistent());
    CPPUNIT_ASSERT(EvalHashEffectState::eval_t::isEvalValueConsistent(eState.getVal()));
  }
}

void evalTest::testIsEvalValueConsistent(){
  std::ifstream ifs("./kifdat/FILES");
  std::string fileName;
  for(int i=0;i<100 && (ifs >> fileName); i++){
    if(fileName == "") 
      break;
    ::testIsEvalValueConsistent("./kifdat/" + fileName);
  }
}

void evalTest::testDoUndoMove(){
  extern bool isShortTest;
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  int count=100;
  if (isShortTest)
    count=10;
  std::string fileName;
  while((ifs >> fileName) && (++i<count)) {
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";

    CsaFile file("./kifdat/"+fileName);
    Record rec=file.getRecord();
    BitSimpleState state=rec.getInitialState();
    NumEffectState neState(state);
    HashEffectState hState(neState);
    EvalHashEffectState eState(hState);

    std::vector<osl::Move> moves=rec.getMoves();
  
    size_t depth=0;
    RecursiveDoUndoMove<EvalHashEffectState>
      func(eState, &*moves.begin(), &*moves.end(), &depth);
    ApplyMove::doUndoMove(eState, *moves.begin(), func);
    CPPUNIT_ASSERT_EQUAL(moves.size(), depth);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
