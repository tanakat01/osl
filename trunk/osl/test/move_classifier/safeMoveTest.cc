#include "osl/move_classifier/safeMove.h"
#include "osl/move_action/store.h"
#include "osl/move_generator/allMoves.h"
#include "osl/record/record.h"
#include "osl/record/csa.h"
#include "osl/record/csaString.h"
#include "osl/moveVector.h"
#include "osl/simpleState.h"
#include "osl/doUndoMoveLock.h"
#include <iostream>
#include <fstream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
typedef osl::SimpleState test_state_t;
class SafeMoveTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( SafeMoveTest );
  CPPUNIT_TEST( testIsSafe );
  CPPUNIT_TEST( testFile );
  CPPUNIT_TEST_SUITE_END();
public:
  void testIsSafe();
  void testFile();
};

CPPUNIT_TEST_SUITE_REGISTRATION(SafeMoveTest);

using namespace osl;
using namespace osl::move_action;
using namespace osl::move_generator;
using namespace osl::move_classifier;

void SafeMoveTest::testIsSafe(){
  {
    SimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -RY *  *  *  * -KI-FU-FU\n"
"P4 * +FU * -FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM-KA *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n"
).getInitialState();
    // 王が動くが安全
    CPPUNIT_ASSERT((SafeMove<BLACK,SimpleState>::isSafeMove(state,KING,newPosition(8,9),newPosition(7,9))));
    // 王が動いて危険
    CPPUNIT_ASSERT((!SafeMove<BLACK,SimpleState>::isSafeMove(state,KING,newPosition(8,9),newPosition(8,8))));
    // 龍をblockしている歩が動くが相手の龍を取るので安全
    CPPUNIT_ASSERT((SafeMove<BLACK,SimpleState>::isSafeMove(state,PAWN,newPosition(8,4),newPosition(8,3))));
    // 角をblockしている歩が動いて危険
    CPPUNIT_ASSERT(!(SafeMove<BLACK,SimpleState>::isSafeMove(state,PAWN,newPosition(7,8),newPosition(7,7))));
  }
  {
    SimpleState state=CsaString(
"P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
"P2 * -HI *  *  *  *  * -KA * \n"
"P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
"P4 *  *  *  *  *  *  *  *  * \n"
"P5 *  *  *  *  *  *  *  *  * \n"
"P6 *  * +FU *  *  *  *  *  * \n"
"P7+FU+FU * +FU+FU+FU+FU+FU+FU\n"
"P8 * +KA *  *  *  *  * +HI * \n"
"P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
"-\n"
).getInitialState();
    // 安全
    CPPUNIT_ASSERT((SafeMove<WHITE,SimpleState>::isSafeMove(state,PAWN,newPosition(4,3),newPosition(4,4))));
  }
  {
    SimpleState state=CsaString(
"P1-KY-KE * -KI-OU * -GI+RY-KY\n"
"P2 *  *  *  *  *  * -KI *  * \n"
"P3-FU * -GI-FU-FU-FU *  * -FU\n"
"P4 *  * -FU *  *  *  *  *  * \n"
"P5 *  *  *  * +KA *  *  *  * \n"
"P6 *  *  *  *  *  *  *  *  * \n"
"P7+FU * +FU+FU+FU+FU+FU * +FU\n"
"P8 * +GI+KI *  *  *  *  *  * \n"
"P9+KY+KE *  * +OU+KI+GI * +KY\n"
"P+00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P+00KE\n"
"P-00KE\n"
"P-00KA\n"
"P-00HI\n"
"-\n"
).getInitialState();
    // 安全ではない
    CPPUNIT_ASSERT(!(SafeMove<WHITE,SimpleState>::isSafeMove(state,SILVER,newPosition(3,1),newPosition(2,2))));
  }
}
template<typename State> 
static bool isSafeMove(State& state,Move move){
  DoUndoMoveLock lock(state, move);
  return !state.hasEffectBy(alt(getPlayer(move)),state.getKingPosition(getPlayer(move)));
}

template<class State>
static void testMoveFile(const std::string& fileName){
  Record rec=CsaFile(fileName).getRecord();
  SimpleState sState=rec.getInitialState();
  State state(sState);
  std::vector<osl::Move> moves=rec.getMoves();
  for(unsigned int i=0;i<moves.size();i++){
    MoveVector allMoves;
    Store store(allMoves);
    Player turn=state.getTurn();
    // 敵から王手がかかっている時は扱わない
    if(state.hasEffectBy(alt(turn),state.getKingPosition(turn)))
      continue;
    AllMoves<SimpleState,Store>::
      generateMoves(turn,state,store);
    for(size_t j=0;j<allMoves.size();j++){
      Move move=allMoves[j];
      // dropmoveは扱わない
      if(!isOnBoard(getFrom(move))) continue;
      if(turn==BLACK)
	CPPUNIT_ASSERT(isSafeMove(state,move) ==
			     (SafeMove<BLACK,State>::isSafeMove(state,getPtype(move),getFrom(move),getTo(move))) ||
		       (std::cout << state << std::endl << move << std::endl,0));
      else
	CPPUNIT_ASSERT(isSafeMove(state,move) ==
			     (SafeMove<WHITE,State>::isSafeMove(state,getPtype(move),getFrom(move),getTo(move))) ||
		       (std::cout << state << std::endl << move << std::endl
			<< isSafeMove(state,move) << std::endl 


			<< (SafeMove<WHITE,State>::isSafeMove(state,getPtype(move),getFrom(move),getTo(move))) << std::endl ,0));
    }
    state.doMove(moves[i]);
  }
}
void SafeMoveTest::testFile(){
  extern bool isShortTest;
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=50;
  if (isShortTest) 
    count=5;
  std::string fileName;
  while((ifs >> fileName) && ++i<count){
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";
    testMoveFile<test_state_t>("../data/kifdat/" + fileName);
  }
}
