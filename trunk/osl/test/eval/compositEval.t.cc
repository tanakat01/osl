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
  const char *filename = PPAIRFILE;
  CPPUNIT_ASSERT(CompositEval::opening_eval_t::setUp(filename));
  CPPUNIT_ASSERT(CompositEval::endgame_eval_t::setUp(filename));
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
