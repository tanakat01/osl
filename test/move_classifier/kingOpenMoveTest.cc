#include "osl/move_classifier/kingOpenMove.h"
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

class KingOpenMoveTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( KingOpenMoveTest );
  CPPUNIT_TEST( testIsKingOpenMove );
  CPPUNIT_TEST( testFile );
  CPPUNIT_TEST_SUITE_END();
public:
  void testIsKingOpenMove();
  void testFile();
};

CPPUNIT_TEST_SUITE_REGISTRATION(KingOpenMoveTest);

using namespace osl;
using namespace osl::move_action;
using namespace osl::move_generator;
using namespace osl::move_classifier;

void KingOpenMoveTest::testIsKingOpenMove(){
  {
    // 王手がかかった状態での開き王手
    SimpleState state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * +GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * -FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * +FU+GI *  *  * +FU\n"
"P7 *  * -UM-KA *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"-\n"
).getInitialState();
    // 開き王手ではない
    CPPUNIT_ASSERT(!(KingOpenMove<WHITE,SimpleState>::isKingOpenMove(state,GOLD,newPosition(3,2),newPosition(4,2))));
    // 開き王手
    CPPUNIT_ASSERT((KingOpenMove<WHITE,SimpleState>::isKingOpenMove(state,PAWN,newPosition(4,1),newPosition(4,2))));
  }
}
template<typename State> 
static bool isKingOpenMove(State& state,Move move){
  DoUndoMoveLock lock(state, move);
  return state.hasEffectBy(alt(getPlayer(move)),state.getKingPosition(getPlayer(move)));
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
    // 本当は扱った方が良いが
    if(state.hasEffectBy(alt(turn),state.getKingPosition(turn)))
      continue;
    AllMoves<SimpleState,Store>::
      generateMoves(turn,state,store);
    for(size_t j=0;j<allMoves.size();j++){
      Move move=allMoves[j];
      // dropmoveは扱わない
      if(!isOnBoard(getFrom(move))) continue;
      // Kingが動く手は扱わない
      if(getPtype(move)==KING) continue;
      if(turn==BLACK)
	CPPUNIT_ASSERT(isKingOpenMove(state,move) ==
			     (KingOpenMove<BLACK,State>::isKingOpenMove(state,getPtype(move),getFrom(move),getTo(move))) ||
		       (std::cout << state << std::endl << move << std::endl,0));
      else
	CPPUNIT_ASSERT(isKingOpenMove(state,move) ==
			     (KingOpenMove<WHITE,State>::isKingOpenMove(state,getPtype(move),getFrom(move),getTo(move))) ||
		       (std::cout << state << std::endl << move << std::endl
			<< isKingOpenMove(state,move) << std::endl 


			<< (KingOpenMove<WHITE,State>::isKingOpenMove(state,getPtype(move),getFrom(move),getTo(move))) << std::endl ,0));
    }
    state.doMove(moves[i]);
  }
}

void KingOpenMoveTest::testFile(){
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
