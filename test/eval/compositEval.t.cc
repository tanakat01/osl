/* compositEvalTest.cc
 */
#include "osl/eval/compositEval.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class CompositEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(CompositEvalTest);
  CPPUNIT_TEST(testLoad);
  // 以降は testLoad の後にテストすること
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(CompositEvalTest);

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::ppair;

void CompositEvalTest::testLoad()
{
  const char *filename = "../data/sibling.pair";
  CPPUNIT_ASSERT(PiecePairRawTable::Table.loadFromBinaryOnce(filename));
}

void CompositEvalTest::testConsistent()
{
  consistencyTest<CompositEval>();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
