/* compositEvalTest.cc
 */
#include "osl/eval/compositEval.h"
#include "osl/record/csaString.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class CompositEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(CompositEvalTest);
  CPPUNIT_TEST(testLoad);
  // 以降は testLoad の後にテストすること
  CPPUNIT_TEST(testBeginning);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testBeginning();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(CompositEvalTest);

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::ppair;

void CompositEvalTest::testBeginning()
{
  const NumEffectState state(CsaString(
			       "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			       "P2 * -HI *  *  *  *  * -KA * \n"
			       "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
			       "P4 *  *  *  *  *  *  *  *  * \n"
			       "P5 *  *  *  *  *  *  *  *  * \n"
			       "P6 *  *  *  *  *  *  *  *  * \n"
			       "P7+FU+FU+FU+FU+FU+FU+FU+FU * \n"
			       "P8 * +KA *  *  *  *  * +HI * \n"
			       "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			       "P-00FU\n" // 評価値を0にしない工夫
			       "+\n").getInitialState());
  CompositEval eval(state);
  CPPUNIT_ASSERT_EQUAL(0, eval.progress16());
  CompositEval::opening_eval_t opening(state);
  CPPUNIT_ASSERT_EQUAL(opening.value()*16, eval.value());
}

void CompositEvalTest::testLoad()
{
  const char *filename = PPAIRFILE;
  CPPUNIT_ASSERT(CompositEval::setUp(filename));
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
