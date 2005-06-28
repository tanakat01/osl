/* eachPlayerProgressEval.t.cc
 */
#include "osl/eval/eachPlayerProgressEval.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class EachPlayerProgressEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EachPlayerProgressEvalTest);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EachPlayerProgressEvalTest);

using namespace osl;
using namespace osl::eval;

void EachPlayerProgressEvalTest::testConsistent()
{
  consistencyTest<EachPlayerProgressEval>();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
