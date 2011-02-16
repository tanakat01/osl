#include "osl/move_probability/stateInfo.h"
#include "osl/record/csaString.h"
#include "osl/apply_move/applyMove.h"
#include "osl/hash/hashKey.h"
#include "osl/oslConfig.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class MPStateInfoTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MPStateInfoTest);
  CPPUNIT_TEST(testStateInfo);
  CPPUNIT_TEST(testEquality);
  CPPUNIT_TEST(testFindCheckmateDefender);
  CPPUNIT_TEST_SUITE_END();
public:
  void testStateInfo();
  void testEquality();
  void testFindCheckmateDefender();
  void setUp()
  {
    osl::OslConfig::setUp();
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(MPStateInfoTest);

using namespace osl;
using namespace osl::move_probability;

void MPStateInfoTest::testStateInfo()
{  
  MoveStack history;
  {
    NumEffectState state;
    StateInfo info(state, Progress16(0), history);
    CPPUNIT_ASSERT(info.pin_by_opposing_sliders.empty());    
  }
  {
    NumEffectState state(CsaString(
			   "P1 *  *  * +RY *  * -GI-KE-OU\n"
			   "P2 *  *  *  *  *  * -KI-GI-KY\n"
			   "P3 *  *  *  *  *  *  * -FU-FU\n"
			   "P4-FU * -FU *  * -FU *  *  * \n"
			   "P5 * -FU * -KA *  *  *  * +FU\n"
			   "P6+FU * +FU *  *  *  * +KY * \n"
			   "P7 * +FU *  *  * +FU+GI+FU * \n"
			   "P8 *  *  *  *  * +KI *  * +KY\n"
			   "P9 *  *  * -RY+FU * +KE+KE+OU\n"
			   "P+00KA00KI00KY\n"
			   "P-00KI00GI00KE00FU00FU00FU00FU00FU\n"
			   "+\n").getInitialState());
    StateInfo info(state, Progress16(0), history);
    CPPUNIT_ASSERT(info.pin_by_opposing_sliders.size() == 1);    
    CPPUNIT_ASSERT_EQUAL(state.pieceOnBoard(Square(6,5)), info.pin_by_opposing_sliders[0]);
  }
}

void MPStateInfoTest::testEquality()
{  
  {
    NumEffectState state(CsaString(
			   "P1 *  *  * +RY *  * -GI-KE-OU\n"
			   "P2 *  *  *  *  *  * -KI-GI-KY\n"
			   "P3 *  *  *  *  *  *  * -FU-FU\n"
			   "P4-FU * -FU *  * -FU *  *  * \n"
			   "P5 * -FU * -KA *  *  *  * +FU\n"
			   "P6+FU * +FU *  *  *  * +KY * \n"
			   "P7 * +FU *  *  * +FU+GI+FU * \n"
			   "P8 *  *  *  *  * +KI *  * +KY\n"
			   "P9 *  *  * -RY+FU * +KE+KE+OU\n"
			   "P+00KA00KI00KY\n"
			   "P-00KI00GI00KE00FU00FU00FU00FU00FU\n"
			   "+\n").getInitialState());
    MoveStack history;
    const Move m33ky(Square(3,3),LANCE,BLACK);
    StateInfo info(state, Progress16(0), history);
    StateInfo info2(state, Progress16(0), history);
    CPPUNIT_ASSERT(info == info2);
    ApplyMoveOfTurn::doMove(state, m33ky);
    history.push(m33ky);
    info.reset(state, Progress16(0), history);
    CPPUNIT_ASSERT(!(info == info2));
    StateInfo info3(state, Progress16(0), history);
    CPPUNIT_ASSERT(info == info3);
  }
}

void MPStateInfoTest::testFindCheckmateDefender()
{
  const MoveStack history;
  {
    NumEffectState state(CsaString(
			   "P1-KY-KE *  *  *  * +GI-KE-KY\n"
			   "P2 *  *  *  *  *  * -HI * -OU\n"
			   "P3-FU-FU-FU-FU *  *  * -FU-FU\n"
			   "P4 *  *  *  *  *  *  *  *  * \n"
			   "P5 *  *  *  * +FU *  * +FU * \n"
			   "P6+FU+KA+FU-UM *  *  *  *  * \n"
			   "P7 * +FU+KI *  *  *  *  * +FU\n"
			   "P8+OU-GI-KI * -NY *  *  *  * \n"
			   "P9+KY+KE * -GI *  *  * +KE * \n"
			   "P+00HI00KI00KI00GI00FU\n"
			   "P-00FU00FU00FU00FU00FU\n"
			   "+\n").getInitialState());
    CPPUNIT_ASSERT(std::make_pair(state.pieceAt(Square(3,2)), Square(2,2))
		== StateInfo::findCheckmateDefender(state, WHITE));
    // todo: cases PAWN at 56 instead of 55 => +0035HI, bishop fork at 44 after exchanges
  }
  {
    NumEffectState state(CsaString(
			   "P1+RY+HI *  * -FU *  *  * -KY\n"
			   "P2 *  *  *  * -KI *  * -OU * \n"
			   "P3 * -FU+GI-GI *  * -KI-FU * \n"
			   "P4 *  * -FU-FU * -FU *  * -FU\n"
			   "P5-FU *  *  *  *  *  * +FU * \n"
			   "P6 * +GI-GI *  *  *  *  * +FU\n"
			   "P7+FU *  *  * +FU+FU *  *  * \n"
			   "P8+OU+UM *  *  *  *  *  *  * \n"
			   "P9+KY+KE-UM *  *  *  * +KE+KY\n"
			   "P+00KE00KE00KY\n"
			   "P-00KI00KI00FU00FU00FU00FU00FU\n"
			   "+\n").getInitialState());
    CPPUNIT_ASSERT(std::make_pair(state.pieceAt(Square(8,8)), Square(8,7))
		== StateInfo::findCheckmateDefender(state, BLACK));
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
