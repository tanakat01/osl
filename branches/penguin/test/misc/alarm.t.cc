/* alarm.t.cc
 */
#include "osl/misc/alarm.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class AlarmTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(AlarmTest);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST_SUITE_END();
public:
  void testOne();
};


void AlarmTest::
testOne()
{
#if 0
  bool alarmCaught = false;
  try
  {
    Alarm alarm(1);
    pause();
  }
  catch (AlarmException ae)
  {
    alarmCaught = true;
  }

  CPPUNIT_ASSERT(alarmCaught);
#endif
}

CPPUNIT_TEST_SUITE_REGISTRATION(AlarmTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
