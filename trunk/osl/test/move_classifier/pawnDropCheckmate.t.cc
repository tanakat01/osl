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
  CPPUNIT_TEST(testTrue);
  CPPUNIT_TEST(testFalse);
  CPPUNIT_TEST_SUITE_END();
public:
  void testTrue();
  void testFalse();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PawnDropCheckmateTest);

using namespace osl;
using namespace osl::move_classifier;

const char *problems[] = {
  "P1 *  *  *  *  *  *  * -KI-KY\n"
  "P2 *  *  *  *  *  *  * -KE-OU\n"
  "P3 *  *  *  *  *  *  *  *  * \n"
  "P4 *  *  *  *  *  *  *  * +GI\n"
  "P5 *  *  *  *  *  *  *  *  * \n"
  "P6 *  *  *  *  *  *  *  *  * \n"
  "P7 * -KI *  *  *  *  *  *  * \n"
  "P8 *  *  *  *  *  *  *  *  * \n"
  "P9+OU+KE *  *  *  *  *  *  * \n"
  "P+00FU\n"
  "P-00AL\n"
  "+\n",
};


void PawnDropCheckmateTest::testTrue()
{
  NumEffectState state((CsaString(problems[0]).getInitialState()));
  CPPUNIT_ASSERT((PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(1,3))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, LANCE, OFFBOARD, newPosition(1,3))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<WHITE>::
		  isMember(state, PAWN, OFFBOARD, newPosition(1,3))));

  CPPUNIT_ASSERT((PawnDropCheckmate<WHITE>::
		  isMember(state, PAWN, OFFBOARD, newPosition(9,8))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<WHITE>::
		  isMember(state, LANCE, OFFBOARD, newPosition(9,8))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(9,8))));
}

void PawnDropCheckmateTest::testFalse()
{
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
