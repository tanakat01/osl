#include "osl/search/searchRecorder.h"
#include "osl/search/searchRecorder.h"
#include "osl/moveLogProb.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class mtdfRecorderTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE( mtdfRecorderTest );
  CPPUNIT_TEST(testWrite);
  CPPUNIT_TEST_SUITE_END();
public:
  void testWrite();
};

CPPUNIT_TEST_SUITE_REGISTRATION(mtdfRecorderTest);

using namespace osl;

void mtdfRecorderTest::testWrite()
{
  SearchRecorder recorder("mtdfRecorderTest.log");
  MoveLogProb m(newMove(newPosition(6,5),newPosition(2,1),PBISHOP,KNIGHT,true,BLACK),
		7777777);
  recorder.tryMove(m, 111, 11111);
  recorder.recordValue(m, 222, true, 22222);
  recorder.recordTopLevelLowFail(m, 333);
  recorder.recordTopLevelHighFail(m, 444);
  recorder.startSearch(555);
  recorder.finishSearch(m, 666, true);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
