#include "osl/move_classifier/check.h"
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

class CheckTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( CheckTest );
  CPPUNIT_TEST( testIsOpenCheck );
  CPPUNIT_TEST( testIsDirectCheck );
  CPPUNIT_TEST( testIsCheck );
  CPPUNIT_TEST( testFile );
  CPPUNIT_TEST_SUITE_END();
public:
  void testIsOpenCheck();
  void testIsDirectCheck();
  void testIsCheck();
  void testFile();
};
CPPUNIT_TEST_SUITE_REGISTRATION(CheckTest);

using namespace osl;
using namespace osl::move_action;
using namespace osl::move_generator;
using namespace osl::move_classifier;

void CheckTest::testIsOpenCheck(){
}
void CheckTest::testIsDirectCheck(){
}
void CheckTest::testIsCheck(){
}

template<typename State> 
static bool isCheck(State& state,Move move){
  DoUndoMoveLock lock(state, move);
  return state.hasEffectBy(getPlayer(move),state.getKingPosition(alt(getPlayer(move))));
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
    AllMoves<SimpleState,Store>::
      generateMoves(turn,state,store);
    for(size_t j=0;j<allMoves.size();j++){
      Move move=allMoves[j];
      if(turn==BLACK)
	CPPUNIT_ASSERT(isCheck(state,move) ==
			     (Check<BLACK,State>::isCheck(state,getPtype(move),getFrom(move),getTo(move))) ||
		       (std::cout << state << std::endl << move << std::endl,0));
      else
	CPPUNIT_ASSERT(isCheck(state,move) ==
			     (Check<WHITE,State>::isCheck(state,getPtype(move),getFrom(move),getTo(move))) ||
		       (std::cout << state << std::endl << move << std::endl
			<< isCheck(state,move) << std::endl 


			<< (Check<WHITE,State>::isCheck(state,getPtype(move),getFrom(move),getTo(move))) << std::endl ,0));
    }
    state.doMove(moves[i]);
  }
}
void CheckTest::testFile(){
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
