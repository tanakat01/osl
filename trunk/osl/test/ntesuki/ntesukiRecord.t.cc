#include "osl/ntesuki/ntesukiRecord.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::ntesuki;

class NtesukiRecordTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(NtesukiRecordTest);
  CPPUNIT_TEST(testGenerate);
  CPPUNIT_TEST(testModify);
  CPPUNIT_TEST_SUITE_END();
public:
  void testGenerate()
  {
    NtesukiRecord nr;

    for (int i = 0; i < NtesukiRecord::SIZE; ++i)
    {
      CPPUNIT_ASSERT_EQUAL(newNtesukiUnknown(0), nr[i]);
    }
  }

  void testModify()
  {
    NtesukiRecord nr;
    const NtesukiRecord& nrc = nr;

    nr[0] = NTESUKI_NO;
    CPPUNIT_ASSERT_EQUAL(NTESUKI_NO, nrc[0]);

    nr[1] = newNtesukiUnknown(10);
    CPPUNIT_ASSERT_EQUAL(newNtesukiUnknown(10), nrc[1]);

    nr[2] = NTESUKI_YES;
    CPPUNIT_ASSERT_EQUAL(NTESUKI_YES, nrc[2]);
  }

};

CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiRecordTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
