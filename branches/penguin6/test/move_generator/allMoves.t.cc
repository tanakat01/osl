#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_action/voidAction.h"
#include "osl/state/simpleState.h"
#include "osl/record/record.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/move.h"
#include "osl/container/moveVector.h"
#include "osl/state/numEffectState.h"
#include "osl/apply_move/applyMove.h"
#include "osl/oslConfig.h"

#include <fstream>
#include <iostream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class generateAllMovesTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( generateAllMovesTest );
  CPPUNIT_TEST( testMoveGen );
  CPPUNIT_TEST( testMoveMember );
  CPPUNIT_TEST_SUITE_END();
 private:
  osl::SimpleState state;
 public:
  generateAllMovesTest();
  void testMoveGen();
  void testMoveMember();
};

using namespace osl;
using namespace osl::move_generator;
using namespace osl::move_action;

CPPUNIT_TEST_SUITE_REGISTRATION(generateAllMovesTest);

generateAllMovesTest::generateAllMovesTest()
{
  state=CsaString(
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
"+\n").getInitialState();
}

template<class State>
static void myStateTest(State& state0){
  typedef AllMoves<Store> DoAll;

  MoveVector moves;
  {
    Store action(moves);
    DoAll::generateMoves(BLACK,state0,action);
  }
  //  std::cout << state0 << std::endl;
  for(size_t i=0;i<moves.size();i++){
    CPPUNIT_ASSERT(state0.isValidMove(moves[i]));
  }
  Move tmpMove=moves[0];
  ApplyMoveOfTurn::doMove(state0, tmpMove);
  moves.clear();
  {
    Store action(moves);
    DoAll::generateMoves(WHITE,state0,action);
  }
  for(size_t i=0;i<moves.size();i++){
    CPPUNIT_ASSERT(state0.isValidMove(moves[i]));
  }
}

void generateAllMovesTest::testMoveGen(){
  // std::cerr << std::endl << " generateAllMovesTest::testMoveGen" << std::endl;
  NumEffectState state1(state);
  myStateTest(state1);
}

static void testMoveFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  NumEffectState state(rec.getInitialState());
  const vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    MoveVector curMoves;
    {
      Store action(curMoves);
      AllMoves<Store>::generateMoves(state.getTurn(),state,action);
    }
    curMoves.unique();
#if 1
    // 動いた結果王が取られる手も生成してしまう．
    for(size_t j=0;j<curMoves.size();j++)
      CPPUNIT_ASSERT(state.isValidMove(curMoves[j]));
#endif
    const Move move=moves[i];
    CPPUNIT_ASSERT(curMoves.isMember(move));
    ApplyMoveOfTurn::doMove(state, move);
  }
}

void generateAllMovesTest::testMoveMember(){
  // std::cerr << std::endl << " generateAllMovesTest::testMoveMember" << std::endl;
  std::ifstream ifs(OslConfig::testCsaFile("FILES"));
  CPPUNIT_ASSERT(ifs);
  int i=0;
  std::string fileName;
  while((ifs >> fileName) && ++i<100){
    if(fileName == "") break;
    testMoveFile(OslConfig::testCsaFile(fileName));
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
