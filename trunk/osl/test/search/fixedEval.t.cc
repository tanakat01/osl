// fixedEval.t.cc
#include "osl/search/fixedEval.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::search;

class FixedEvalTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(FixedEvalTest);
  CPPUNIT_TEST(testConstant);
  CPPUNIT_TEST_SUITE_END();
public:
  static bool isEven(int val)
  {
    return (val % 2) == 0;
  }
  void testConstant() {
    CPPUNIT_ASSERT(FixedEval::winByCheckmate(BLACK) > 0);
    CPPUNIT_ASSERT(FixedEval::winByCheckmate(WHITE) < 0);
    CPPUNIT_ASSERT(isEven(FixedEval::winByCheckmate(BLACK)));
    CPPUNIT_ASSERT(isEven(FixedEval::winByCheckmate(WHITE)));

    CPPUNIT_ASSERT(FixedEval::winByLoop(BLACK) > 0);
    CPPUNIT_ASSERT(FixedEval::winByLoop(WHITE) < 0);
    CPPUNIT_ASSERT(isEven(FixedEval::winByLoop(BLACK)));
    CPPUNIT_ASSERT(isEven(FixedEval::winByLoop(WHITE)));

    CPPUNIT_ASSERT(FixedEval::isWinValue(BLACK, FixedEval::winByLoop(BLACK)));
    CPPUNIT_ASSERT(FixedEval::isWinValue(WHITE, FixedEval::winByLoop(WHITE)));

    CPPUNIT_ASSERT(FixedEval::brinkmatePenalty(BLACK, 0) < 0);
    CPPUNIT_ASSERT(FixedEval::brinkmatePenalty(WHITE, 0) > 0);
    CPPUNIT_ASSERT(isEven(FixedEval::brinkmatePenalty(BLACK, 2)));
    CPPUNIT_ASSERT(isEven(FixedEval::brinkmatePenalty(WHITE, 3)));
    CPPUNIT_ASSERT(FixedEval::brinkmatePenalty(BLACK, 0) 
		   > FixedEval::brinkmatePenalty(BLACK, 1000));
    CPPUNIT_ASSERT(FixedEval::brinkmatePenalty(WHITE, 0) 
		   < FixedEval::brinkmatePenalty(WHITE, 1000));
    CPPUNIT_ASSERT(! FixedEval::isWinValue
		   (WHITE, FixedEval::brinkmatePenalty(BLACK, 4000)));

    CPPUNIT_ASSERT(FixedEval::threatmatePenalty(BLACK) < 0);
    CPPUNIT_ASSERT(FixedEval::threatmatePenalty(WHITE) > 0);
    CPPUNIT_ASSERT(isEven(FixedEval::threatmatePenalty(BLACK)));
    CPPUNIT_ASSERT(isEven(FixedEval::threatmatePenalty(WHITE)));

    CPPUNIT_ASSERT(FixedEval::minusInfty(BLACK) < 0);
    CPPUNIT_ASSERT(FixedEval::minusInfty(WHITE) > 0);
    CPPUNIT_ASSERT(isEven(FixedEval::minusInfty(BLACK)));
    CPPUNIT_ASSERT(isEven(FixedEval::minusInfty(WHITE)));

    CPPUNIT_ASSERT(FixedEval::winThreshold(BLACK) > 0);
    CPPUNIT_ASSERT(FixedEval::winThreshold(WHITE) < 0);
    CPPUNIT_ASSERT(! isEven(FixedEval::winThreshold(BLACK)));
    CPPUNIT_ASSERT(! isEven(FixedEval::winThreshold(WHITE)));

    CPPUNIT_ASSERT(FixedEval::windowMax(BLACK) > 0);
    CPPUNIT_ASSERT(FixedEval::windowMax(WHITE) < 0);
    CPPUNIT_ASSERT(isEven(FixedEval::windowMax(BLACK)));
    CPPUNIT_ASSERT(isEven(FixedEval::windowMax(WHITE)));

    CPPUNIT_ASSERT(FixedEval::winByCheckmate(BLACK) > FixedEval::winByLoop(BLACK));
    CPPUNIT_ASSERT(FixedEval::winByCheckmate(WHITE) < FixedEval::winByLoop(WHITE));

    CPPUNIT_ASSERT(FixedEval::threatmatePenalty(BLACK) < FixedEval::winByLoop(BLACK));
    CPPUNIT_ASSERT(FixedEval::threatmatePenalty(WHITE) > FixedEval::winByLoop(WHITE));
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(FixedEvalTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
