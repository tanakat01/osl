/* pawnDropCheckmate.t.cc
 */
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/record/csaString.h"
#include "osl/numEffectState.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class PawnDropCheckmateTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PawnDropCheckmateTest);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST(testBlock);
  CPPUNIT_TEST_SUITE_END();
public:
  void testOne();
  void testBlock();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PawnDropCheckmateTest);

using namespace osl;
using namespace osl::move_classifier;

void PawnDropCheckmateTest::testBlock()
{
  const char *problem = 
    "P1-KY *  * -OU * +KA *  * -KY\n"
    "P2 * +GI *  * +HI * -KI *  * \n"
    "P3 *  * -KE * -FU *  *  *  * \n"
    "P4-FU *  * -KE-GI * -FU * -FU\n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6+FU+FU+KI-FU *  * +FU * +FU\n"
    "P7 *  * +KE *  *  *  *  *  * \n"
    "P8 * +OU+GI *  *  *  *  *  * \n"
    "P9+KY *  *  *  *  *  * +KE+KY\n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n";
  NumEffectState state((CsaString(problem).getInitialState()));
  // 62 に歩を打っても飛車の利きが消えるため打歩詰ではない
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(6,2))));
}

void PawnDropCheckmateTest::testOne()
{
  const char *problem = 
    "P1 *  *  *  *  *  *  * -KI-KY\n"
    "P2 *  *  *  *  *  *  * -KE-OU\n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  * +GI\n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  * -KI *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  * +KY+OU+KE  *  *  *  * \n"
    "P9-RY *  *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n";
  NumEffectState state((CsaString(problem).getInitialState()));
  CPPUNIT_ASSERT((PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(1,3))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, LANCE, OFFBOARD, newPosition(1,3))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<WHITE>::
		  isMember(state, PAWN, OFFBOARD, newPosition(1,3))));

  CPPUNIT_ASSERT((PawnDropCheckmate<WHITE>::
		  isMember(state, PAWN, OFFBOARD, newPosition(6,7))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<WHITE>::
		  isMember(state, LANCE, OFFBOARD, newPosition(6,7))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(6,7))));
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
