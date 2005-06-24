/* eachPlayerPieceEval.t.cc
 */
#include "osl/eval/eachPlayerPieceEval.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class EachPlayerPieceEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EachPlayerPieceEvalTest);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EachPlayerPieceEvalTest);

using namespace osl;
using namespace osl::eval;

void EachPlayerPieceEvalTest::testConsistent()
{
  consistencyTest<EachPlayerPieceEval>();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
