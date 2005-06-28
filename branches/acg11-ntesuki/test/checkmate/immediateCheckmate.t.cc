/* immediateCheckmate.t.cc
 */
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/allMoves.h"
#include "osl/move_action/store.h"
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/applyMove.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>
#include <fstream>

class ImmediateCheckmateTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(ImmediateCheckmateTest);
  CPPUNIT_TEST(testDropShort);
  CPPUNIT_TEST(testPawnDropFoul);
  CPPUNIT_TEST(testFiles);
  CPPUNIT_TEST_SUITE_END();
public:
  void testPawnDropFoul();
  void testDropShort();
  void testFiles();
  void testBug();
};
CPPUNIT_TEST_SUITE_REGISTRATION(ImmediateCheckmateTest);

using namespace osl;
using namespace osl::checkmate;
using namespace osl::state;
using namespace osl::move_generator;
using namespace osl::move_action;
extern bool isShortTest;

typedef AllMoves<NumEffectState,Store> DoAll;

void ImmediateCheckmateTest::testPawnDropFoul()
{
  {
    NumEffectState state
      (CsaString(
	"P1 *  *  *  *  *  *  * -KE-OU\n"
	"P2 *  *  *  *  *  *  * -KE * \n"
	"P3 *  *  *  *  *  *  *  *  * \n"
	"P4 *  *  *  *  *  *  * +KE * \n"
	"P5 *  *  *  *  *  *  *  *  * \n"
	"P6 *  *  *  *  *  *  *  *  * \n"
	"P7 *  *  *  *  *  *  *  *  * \n"
	"P8 *  *  *  *  *  *  *  *  * \n"
	"P9 * +OU *  *  *  *  *  *  * \n"
	"P+00FU\n"
	"P-00AL\n"
	"+\n").getInitialState());
    Move best_move;
    const bool checkmate 
      = ImmediateCheckmate::hasCheckmateDrop<BLACK>(state,best_move);
    if (checkmate)
      std::cerr << best_move << "\n";
    CPPUNIT_ASSERT(! checkmate);
  }
  {
    NumEffectState state
      (CsaString(
	"P1 *  *  *  *  *  *  * -KE-OU\n"
	"P2 *  *  *  *  *  *  * -KE * \n"
	"P3 *  *  *  *  *  *  *  *  * \n"
	"P4 *  *  *  *  *  *  * +KE * \n"
	"P5 *  *  *  *  *  *  *  *  * \n"
	"P6 *  *  *  *  *  *  *  *  * \n"
	"P7 *  *  *  *  *  *  *  *  * \n"
	"P8 *  *  *  *  *  *  *  *  * \n"
	"P9 * +OU *  *  *  *  *  *  * \n"
	"P+00FU00KY\n"
	"P-00AL\n"
	"+\n").getInitialState());
    Move best_move;
    const bool checkmate 
      = ImmediateCheckmate::hasCheckmateDrop<BLACK>(state,best_move);
    CPPUNIT_ASSERT(checkmate);
  }
}

/**
 * 打った駒が足の短い利きでcheckmateをかける
 */
void ImmediateCheckmateTest::testDropShort()
{
  {
    SimpleState sstate=CsaString(
				 "P1 * +TO *  * -HI *  * -KE-KY\n"
				 "P2 *  *  *  *  *  * -KI *  * \n"
				 "P3 *  *  * -GI * -KI * -FU * \n"
				 "P4-OU+KY *  * -FU-GI *  * -FU\n"
				 "P5-KA * -FU *  * -FU-FU+KE * \n"
				 "P6 *  * +FU+KA+FU *  * +HI+FU\n"
				 "P7-TO *  * +FU *  *  *  *  * \n"
				 "P8 * -GI+OU * +KI+GI *  *  * \n"
				 "P9 * -NY * +KI *  *  *  *  * \n"
				 "P+00FU00FU00FU00FU\n"
				 "P-00KE00KE00KY00FU00FU\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 
    Move bestMove;
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<WHITE>(state,bestMove) ||
		   (std::cerr << bestMove << std::endl,0)
		   );
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY *  *  *  *  *  * -KE-KY\n"
				 "P2 *  *  *  * +RY *  *  *  * \n"
				 "P3 * +NK * +TO *  * -KI-FU * \n"
				 "P4 * +GI *  *  *  * -FU * -FU\n"
				 "P5-FU *  *  *  *  *  * -RY * \n"
				 "P6 *  *  * +OU-KA-KI *  * -OU\n"
				 "P7+FU-UM *  * +KI *  *  *  * \n"
				 "P8 *  *  *  * +GI *  *  * -KI\n"
				 "P9 *  *  *  *  *  *  *  *  * \n"
				 "P+00GI00GI00FU00FU\n"
				 "P-00KE00KE00KY00KY00FU00FU00FU00FU00FU00FU00FU00FU00FU00FU\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // -0074KE
    Move bestMove;
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<WHITE>(state,bestMove));
    CPPUNIT_ASSERT_EQUAL(Move(Position(7,4),KNIGHT,WHITE),bestMove);
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY *  *  *  *  *  *  * -KY\n"
				 "P2 * -HI *  * +KI * -OU *  * \n"
				 "P3-FU * -FU-FU *  *  * -FU * \n"
				 "P4 *  *  *  *  * +UM-FU *  * \n"
				 "P5 *  *  *  *  *  *  *  * -FU\n"
				 "P6+FU * +FU *  * +KE+FU *  * \n"
				 "P7 * +FU *  *  * +FU+KE+FU * \n"
				 "P8 *  * +KI *  *  * +GI+OU * \n"
				 "P9+KY+KE *  *  * +KI *  * +KY\n"
				 "P+00KI00FU00FU\n"
				 "P-00HI00KA00GI00GI00GI00KE00FU00FU00FU00FU\n"
				 "+\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 22KI
    Move bestMove;
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<BLACK>(state,bestMove));
    CPPUNIT_ASSERT_EQUAL(Move(Position(2,2),GOLD,BLACK),bestMove);
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY-KE *  *  *  *  *  * -KY\n"
				 "P2 *  * -KI *  *  *  *  *  * \n"
				 "P3 * -FU-GI * -FU-FU-OU *  * \n"
				 "P4-FU *  * -FU *  * -FU-FU * \n"
				 "P5 *  *  *  *  * +GI *  * -FU\n"
				 "P6+FU * +KI+FU+KA *  * -UM * \n"
				 "P7 *  * +KE * +FU+FU+FU * +FU\n"
				 "P8 * -RY+GI *  * -HI *  *  * \n"
				 "P9+KY *  * +KI+OU *  *  * +KY\n"
				 "P-00KI00GI00KE00KE00FU00FU00FU00FU\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // -0049KI!!
    Move bestMove;
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<WHITE>(state,bestMove));
    CPPUNIT_ASSERT_EQUAL(Move(Position(4,9),GOLD,WHITE),bestMove);
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY-KE *  *  * +HI-FU-OU-KY\n"
				 "P2 *  *  *  *  *  *  *  *  * \n"
				 "P3-FU * -FU * -FU-GI+TO *  * \n"
				 "P4 *  *  *  *  *  *  * -FU * \n"
				 "P5 * -FU * +FU-KA+KI *  * -FU\n"
				 "P6 *  * +FU *  *  *  * +FU * \n"
				 "P7+FU+FU *  *  * +KI *  * +FU\n"
				 "P8 *  *  *  *  *  *  * +HI+KY\n"
				 "P9 * +KE *  *  *  * -UM+KE+OU\n"
				 "P-00KI00KI00GI00GI00GI00KE00KY00FU00FU00FU00FU\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 27KEだが，飛車のpinによるものなので難しい
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<WHITE>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY-GI * +TO *  *  *  *  * \n"
				 "P2-FU-OU-KI * -GI *  *  *  * \n"
				 "P3 *  *  *  *  *  *  *  * -FU\n"
				 "P4+FU-FU * +GI *  *  *  *  * \n"
				 "P5 *  * -FU+KA *  * +FU *  * \n"
				 "P6+OU *  *  *  * +FU *  *  * \n"
				 "P7 * +FU *  *  * -RY-FU *  * \n"
				 "P8 * +UM *  * -TO *  *  *  * \n"
				 "P9+KY *  * +KI+KY-RY *  *  * \n"
				 "P+00KI00KI00GI00KE00KY00FU00FU00FU00FU00FU\n"
				 "P-00KE00KE00KE00FU00FU\n"
				 "+\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 74KEは角をふさぐ
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY+RY *  *  *  *  * -KE-KY\n"
				 "P2 *  * +TO *  * -KI-OU-KE * \n"
				 "P3 *  *  *  *  * -KI-GI-FU * \n"
				 "P4 *  * +GI * -FU-FU *  * -FU\n"
				 "P5-FU *  * +FU *  *  *  *  * \n"
				 "P6 *  *  *  * +FU+FU *  * +FU\n"
				 "P7+FU-TO *  *  * +KI+GI+FU * \n"
				 "P8 *  *  * -UM-TO+KI+OU *  * \n"
				 "P9+KY-UM *  *  *  *  * +KE+KY\n"
				 "P+00HI00KE00FU00FU00FU\n"
				 "P-00GI00FU\n"
				 "+\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 31HI
    Move bestMove;
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<BLACK>(state,bestMove));
    CPPUNIT_ASSERT_EQUAL(Move(Position(3,1),ROOK,BLACK),bestMove);
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY+HI *  *  * -KI * -KE * \n"
				 "P2 *  *  *  *  * -GI-OU *  * \n"
				 "P3-FU *  * +TO-FU-GI * -FU * \n"
				 "P4 *  *  *  *  * -FU-FU *  * \n"
				 "P5 *  * -TO * +KI *  *  *  * \n"
				 "P6 *  *  *  *  *  * -RY *  * \n"
				 "P7 * +FU * -KY * +FU+FU-NK * \n"
				 "P8 *  *  *  * +FU+GI-KI *  * \n"
				 "P9 *  *  * +KA+OU * +KI *  * \n"
				 "P+00GI00KY00FU00FU00FU00FU00FU\n"
				 "P-00KA00KE00KE00KY00FU00FU\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 68KA
    Move bestMove;
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<WHITE>(state,bestMove));
    CPPUNIT_ASSERT_EQUAL(Move(Position(6,8),BISHOP,WHITE),bestMove);
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY+NG *  *  *  *  *  * +UM\n"
				 "P2 *  *  *  *  *  *  *  * -KY\n"
				 "P3 * -OU-FU *  *  *  *  *  * \n"
				 "P4-FU * -GI * -KI *  * -FU-FU\n"
				 "P5 * +KE * -FU *  *  * +KE * \n"
				 "P6+FU+OU *  * +FU+FU *  * +FU\n"
				 "P7 *  *  *  * +GI *  *  *  * \n"
				 "P8 *  *  *  *  *  *  * +HI * \n"
				 "P9+KY *  * -UM *  *  *  * +KY\n"
				 "P+00HI00KI00KI00GI00KE00FU00FU00FU00FU00FU00FU00FU\n"
				 "P-00KI00KE00FU00FU\n"
				 "+\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 82HI
    Move bestMove;
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<BLACK>(state,bestMove));
    CPPUNIT_ASSERT_EQUAL(Move(Position(8,2),ROOK,BLACK),bestMove);
  }
  {
    SimpleState sstate=CsaString(
				 "P1-KY+UM+RY+HI *  * -KI * -KY\n"
				 "P2 *  *  *  *  *  * -KI *  * \n"
				 "P3 *  *  * -FU * -KI-KE * -OU\n"
				 "P4-FU *  *  *  *  * +FU+KY-FU\n"
				 "P5 * -FU * +FU * -FU *  *  * \n"
				 "P6+FU *  *  * +FU *  * +FU+FU\n"
				 "P7 * +FU *  *  * +FU+OU *  * \n"
				 "P8 *  * +FU *  *  *  *  * -UM\n"
				 "P9 *  *  *  *  * -NG-GI+KE * \n"
				 "P+00GI00GI00KE00KY00FU00FU00FU00FU\n"
				 "P-00KI00KE\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 27金は46への馬の利きをふさぐ
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<WHITE>(state));
  }

  {
    SimpleState sstate=CsaString(
				 "P1-KY+HI *  *  * -KI * -KE * \n"
				 "P2 *  * +TO *  * -GI-OU *  * \n"
				 "P3-FU *  *  * -FU-GI * -FU * \n"
				 "P4 *  *  *  *  * -FU-FU *  * \n"
				 "P5 *  * -TO * +KI *  *  *  * \n"
				 "P6 *  *  * -RY *  *  *  *  * \n"
				 "P7 * +FU *  *  * +FU+FU-NK * \n"
				 "P8 *  *  *  * +FU+GI-KI *  * \n"
				 "P9 *  *  *  * +OU * +KI *  * \n"
				 "P+00KA00GI00KY00FU00FU00FU00FU00FU\n"
				 "P-00KA00KE00KE00KY00KY00FU00FU\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 67桂は68,69への龍の利きをふさぐ
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<WHITE>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1 * +NY *  *  *  *  * -KE-KY\n"
				 "P2 *  *  *  * -FU-KI-OU *  * \n"
				 "P3 * +HI *  *  *  *  * -FU-FU\n"
				 "P4 *  *  * -FU+FU-FU-FU *  * \n"
				 "P5+HI+FU+FU * -KE *  *  *  * \n"
				 "P6 *  * -KY+GI *  *  *  *  * \n"
				 "P7-GI+OU *  *  * +FU+FU+FU+FU\n"
				 "P8 *  *  *  *  *  *  *  *  * \n"
				 "P9 *  *  *  *  *  *  * +KE+KY\n"
				 "P+00KA00KA00KI00KI00GI00GI00KE00FU00FU00FU00FU00FU\n"
				 "P-00KI\n"
				 "-\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<WHITE>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1 *  *  *  *  *  *  * -OU * \n"
				 "P2 *  *  *  *  *  *  *  *  * \n"
				 "P3 *  *  *  *  *  *  * +TO * \n"
				 "P4 *  *  *  *  *  *  *  *  * \n"
				 "P5 *  *  *  *  *  *  *  *  * \n"
				 "P6 *  *  *  *  *  *  *  *  * \n"
				 "P7 *  *  *  *  *  *  *  *  * \n"
				 "P8 *  *  *  *  *  *  *  *  * \n"
				 "P9 *  * +OU *  *  *  *  *  * \n"
				 "P+00KI\n"
				 "P-00AL\n"
				 "+\n").getInitialState();
    NumEffectState state(sstate);
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1 *  *  *  *  *  * -FU-OU-FU\n"
				 "P2 *  *  *  *  *  *  *  *  * \n"
				 "P3 *  *  *  *  *  *  * +TO-KE\n"
				 "P4 *  *  *  *  *  *  *  *  * \n"
				 "P5 *  *  *  *  *  *  *  *  * \n"
				 "P6 *  *  *  *  *  *  *  *  * \n"
				 "P7 *  *  *  *  *  *  *  *  * \n"
				 "P8 *  *  *  *  *  *  *  *  * \n"
				 "P9 *  * +OU *  *  *  *  *  * \n"
				 "P+00KE\n"
				 "P-00AL\n"
				 "+\n").getInitialState();
    NumEffectState state(sstate);
    CPPUNIT_ASSERT(ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1 *  *  *  *  *  *  *  *  * \n"
				 "P2 *  *  *  *  *  *  * -OU * \n"
				 "P3 *  *  *  *  *  *  *  *  * \n"
				 "P4 *  *  *  *  *  *  * +TO * \n"
				 "P5 *  *  *  *  *  *  *  *  * \n"
				 "P6 *  *  *  *  *  *  *  *  * \n"
				 "P7 *  *  *  *  *  *  *  *  * \n"
				 "P8 *  *  *  *  *  *  *  *  * \n"
				 "P9 *  * +OU *  *  *  *  *  * \n"
				 "P+00KI\n"
				 "P-00AL\n"
				 "+\n").getInitialState();
    NumEffectState state(sstate);
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1 *  *  *  *  *  *  * -OU-FU\n"
				 "P2 *  *  *  *  *  *  *  *  * \n"
				 "P3 *  *  *  *  *  *  * +TO-KE\n"
				 "P4 *  *  *  *  *  *  *  *  * \n"
				 "P5 *  *  *  *  *  *  *  *  * \n"
				 "P6 *  *  *  *  *  *  *  *  * \n"
				 "P7 *  *  *  *  *  *  *  *  * \n"
				 "P8 *  *  *  *  *  *  *  *  * \n"
				 "P9 *  * +OU *  *  *  *  *  * \n"
				 "P+00KE\n"
				 "P-00AL\n"
				 "+\n").getInitialState();
    NumEffectState state(sstate);
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1 *  *  * +UM *  *  *  *  * \n"
				 "P2+GI *  * -KE-KY *  *  * -UM\n"
				 "P3-FU+TO * -OU-FU+GI-KE *  * \n"
				 "P4 *  * -FU *  *  *  * -FU * \n"
				 "P5 *  *  *  * +KY *  * -RY * \n"
				 "P6 * -HI * -FU *  *  *  *  * \n"
				 "P7+FU * +FU-KI * +FU *  * -NK\n"
				 "P8 *  *  *  *  * +GI *  *  * \n"
				 "P9+KY+KE+KI+OU+KI *  *  *  * \n"
				 "P+00KI00GI00KY00FU00FU00FU00FU00FU00FU\n"
				 "P-00FU00FU00FU\n"
				 "+\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // 65KYは離れたところからのdropなのでまだ打てない．
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
  {
    SimpleState sstate=CsaString(
				 "P1+RY-KY *  * -OU * -FU+UM-KY\n"
				 "P2 * -KI *  * -KI * -KI *  * \n"
				 "P3 * +KE-FU-KA-FU-FU *  *  * \n"
				 "P4+OU *  *  * +KE *  * -FU-FU\n"
				 "P5-FU * +FU-GI *  *  *  *  * \n"
				 "P6 * +GI * -FU * +GI * +KI+FU\n"
				 "P7+FU *  * +FU+FU+FU *  *  * \n"
				 "P8 *  * -NK *  *  *  *  *  * \n"
				 "P9+KY+KE *  *  *  * +FU * +KY\n"
				 "P+00HI00GI\n"
				 "P-00FU00FU00FU\n"
				 "+\n"
				 ).getInitialState();
    NumEffectState state(sstate);
    // +0071HIは離れたところからのdropなので打てない．
    CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop<BLACK>(state));
  }
}
int stateCount;
int immediateCount;
int immediateDrop;
int answerCount;

static bool noEscape(NumEffectState &state)
{
  Player pl=state.getTurn();
  // 自殺手
  if(state.hasEffectBy(pl,state.getKingPosition(alt(pl)))) return false;
  // not 王手
  if(!state.hasEffectBy(alt(pl),state.getKingPosition(pl))) return false;
  MoveVector moves;
  Store action(moves);
  DoAll::generateMoves(state.getTurn(),state,action);
  for(size_t i=0;i<moves.size();i++){
    DoUndoMoveLock lock(state, moves[i]);
    Player pl=state.getTurn();
    // 王手をのがれた
    if(!state.hasEffectBy(pl,state.getKingPosition(alt(pl)))) return false;
  }
  return true;
}

template<bool onlyDrop>
static bool isImmediateCheck(NumEffectState& state,Move const& move)
{
  if(onlyDrop && move.from().isOnBoard()) return false;
  if(onlyDrop &&
     (move.ptype()==KNIGHT ? 
      state.countEffect(alt(state.getTurn()),move.to())>0 :
      state.countEffect(alt(state.getTurn()),move.to())>1))
    return false;
  if(!move.from().isOnBoard() && move.ptype()==PAWN) return false;
  DoUndoMoveLock lock(state, move);
  if(noEscape(state))
    return true;
  return false;
}

template<bool onlyDrop>
static bool hasImmediateCheck(NumEffectState& state)
{
  MoveVector moves;
  Store action(moves);
  DoAll::generateMoves(state.getTurn(),state,action);
  for(size_t i=0;i<moves.size();i++){
    if(isImmediateCheck<onlyDrop>(state,moves[i])) return true;
  }
  return false;
}

static void level1(NumEffectState &state)
{
  MoveVector moves;
  Store action(moves);
  DoAll::generateMoves(state.getTurn(),state,action);
  for(size_t i=0;i<moves.size();i++){
    DoUndoMoveLock lock(state, moves[i]);
    Player pl=state.getTurn();
    if(!state.hasEffectBy(pl,state.getKingPosition(alt(pl))) &&
       !state.hasEffectBy(alt(pl),state.getKingPosition(pl))
       ){
      stateCount++;
      if(hasImmediateCheck<false>(state)){
	immediateCount++;
	if(hasImmediateCheck<true>(state)){
	  immediateDrop++;
	  Move bestMove;
	  if(!ImmediateCheckmate::hasCheckmateDrop(state.getTurn(),state,bestMove)){
	    if(!isShortTest)
	      std::cerr << std::endl << state << std::endl;
	  }
	  else{
	    CPPUNIT_ASSERT(isImmediateCheck<true>(state,bestMove));
	    answerCount++;
	  }
	}
      }
      else{
	CPPUNIT_ASSERT(!ImmediateCheckmate::hasCheckmateDrop(state.getTurn(),state) ||
		       (std::cerr << std::endl << state << std::endl,0)
		       );
      }
    }
  }
}
static void testFile(std::string const& fileName)
{
  Record rec=CsaFile(fileName).getRecord();
  vector<osl::Move> dummy=rec.getMoves();
  SimpleState sstate=rec.getInitialState();

  // 2手進めたところで，チェックする
  NumEffectState state(sstate);
  MoveVector moves;
  Store action(moves);
  DoAll::generateMoves(state.getTurn(),state,action);
  for(size_t i=0;i<moves.size();i++){
    DoUndoMoveLock lock(state, moves[i]);
    Player pl=state.getTurn();
    if(!state.hasEffectBy(pl,state.getKingPosition(alt(pl)))){
      level1(state);
    }
  }
}
void ImmediateCheckmateTest::testFiles()
{
  std::ifstream ifs(OSL_DATADIR "kisenNoCheckProblems/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=500;
  if (isShortTest)
    count=2;
  std::string fileName;
  while((ifs >> fileName) && (++i<count)) {
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << "testFilesCheck: " << fileName << " ";
    testFile(OSL_DATADIR "kisenCheckProblems/" + fileName);
  }
  if(!isShortTest)
    std::cerr << std::endl << "stateCount=" << stateCount <<
      ",immediateCount=" << immediateCount <<
      ",immediateDrop=" << immediateDrop << ",answerCount=" << answerCount <<
      std::endl;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

