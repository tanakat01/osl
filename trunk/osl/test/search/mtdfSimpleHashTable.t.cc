#include "mtdfdebug.h"
#include "problems.h"
#include "osl/search/searchRecorder.h"
#include "osl/search/simpleHashTable.h"
#include "osl/record/csaString.h"
#include "osl/state/hashEffectState.h"
#include "osl/category/fWMoveGen.h"
#include "osl/moveLogProb.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl::search;
using namespace osl::misc;
using namespace osl;

/**
 * table の有無で最善手が変わらないことを確認する
 */
class MtdfSimpleHashTableTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MtdfSimpleHashTableTest);
  CPPUNIT_TEST(testProblems1);
  CPPUNIT_TEST(testProblems2);
  CPPUNIT_TEST(testProblems3);
  CPPUNIT_TEST_SUITE_END();
  void testProblems(SearchRecorder& recorder,
		    const Problem *problems, int numProblems, int depth);
public:
  void testProblems1();
  void testProblems2();
  void testProblems3();
  bool verbose() const
  {
#if 1
    extern bool isShortTest;
    return ! isShortTest;
#else
    return true;
#endif
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(MtdfSimpleHashTableTest);

void MtdfSimpleHashTableTest::
testProblems(SearchRecorder& recorder,
	     const Problem *problems, int numProblems, int depth)
{
  for (int i=0; i<numProblems; ++i)
  {
    recorder.setLogMargin(100);
    HashEffectState eState((CsaString(problems[i].state).getInitialState()));
    SimpleHashTable table(100000,-4,verbose());
    Mtdf::checkmate_t checkmate;
    Mtdf mtdf_searcher(eState, checkmate, table, recorder);

    recorder.stream() << "\nfile " << i << " limit " << depth << "\n";
    recorder.stream() << eState;
    mtdf_searcher.setInitialGuess();

    const Move bestMove = mtdf_searcher.computeBestMove(depth, 
						       RealTime(180));
    CPPUNIT_ASSERT(problems[i].acceptable(bestMove));
  }
}

void MtdfSimpleHashTableTest::testProblems1()
{
  osl::SearchRecorder recorder("MtdfSimpleHashTableTest.testProblems500");
  testProblems(recorder, problems1, numProblems1, 500);
}
void MtdfSimpleHashTableTest::testProblems2()
{
  osl::SearchRecorder recorder("MtdfSimpleHashTableTest.testProblems1000");
  testProblems(recorder, problems1, numProblems1, 1000);
}
void MtdfSimpleHashTableTest::testProblems3()
{
  osl::SearchRecorder recorder("MtdfSimpleHashTableTest.testProblems1500");
  testProblems(recorder, problems1, numProblems1, 1500);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
