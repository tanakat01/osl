#include "osl/ntesuki/ntesukiResult.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <string>
#include <sstream>

using namespace osl;
using namespace osl::ntesuki;

class NtesukiResultTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(NtesukiResultTest);
  CPPUNIT_TEST(testGenerate);
  CPPUNIT_TEST(testEqual);
  CPPUNIT_TEST(testNotEqual);
  CPPUNIT_TEST(testIsUnknown);
  CPPUNIT_TEST(testGetDepth);
  CPPUNIT_TEST(testOutput);
  CPPUNIT_TEST_SUITE_END();

public:
  void testGenerate()
  {
    NtesukiResult nr;
    nr = NTESUKI_YES;
    nr = NTESUKI_NO;
    nr = newNtesukiUnkown(1);
  }

  void testEqual()
  {
    CPPUNIT_ASSERT(NTESUKI_YES == NTESUKI_YES);
    CPPUNIT_ASSERT(NTESUKI_NO == NTESUKI_NO);
    CPPUNIT_ASSERT(newNtesukiUnkown(0) == newNtesukiUnkown(0));
    CPPUNIT_ASSERT(newNtesukiUnkown(1) == newNtesukiUnkown(1));
    CPPUNIT_ASSERT(newNtesukiUnkown(10) == newNtesukiUnkown(10));
  }

  void testNotEqual()
  {
    CPPUNIT_ASSERT(NTESUKI_YES != NTESUKI_NO);
    CPPUNIT_ASSERT(NTESUKI_YES != newNtesukiUnkown(0));
    CPPUNIT_ASSERT(NTESUKI_YES != newNtesukiUnkown(1));
    CPPUNIT_ASSERT(NTESUKI_YES != newNtesukiUnkown(10));
    CPPUNIT_ASSERT(NTESUKI_NO != newNtesukiUnkown(0));
    CPPUNIT_ASSERT(NTESUKI_NO != newNtesukiUnkown(1));
    CPPUNIT_ASSERT(NTESUKI_NO != newNtesukiUnkown(10));
    CPPUNIT_ASSERT(newNtesukiUnkown(0) != newNtesukiUnkown(1));
    CPPUNIT_ASSERT(newNtesukiUnkown(0) != newNtesukiUnkown(10));
    CPPUNIT_ASSERT(newNtesukiUnkown(1) != newNtesukiUnkown(10));
  }

  void testIsUnknown()
  {
    CPPUNIT_ASSERT(!isUnknown(NTESUKI_YES));
    CPPUNIT_ASSERT(!isUnknown(NTESUKI_NO));
    CPPUNIT_ASSERT(isUnknown(newNtesukiUnkown(0)));
    CPPUNIT_ASSERT(isUnknown(newNtesukiUnkown(1)));
    CPPUNIT_ASSERT(isUnknown(newNtesukiUnkown(10)));
  }

  void testGetDepth()
  {
    CPPUNIT_ASSERT_EQUAL(0, getDepth(newNtesukiUnkown(0)));
    CPPUNIT_ASSERT_EQUAL(1, getDepth(newNtesukiUnkown(1)));
    CPPUNIT_ASSERT_EQUAL(10, getDepth(newNtesukiUnkown(10)));
    CPPUNIT_ASSERT_EQUAL(100, getDepth(newNtesukiUnkown(100)));
  }

  void testOutput1(std::string correct, NtesukiResult nr)
  {
    std::ostringstream oss;

    oss << nr;
    CPPUNIT_ASSERT_EQUAL(correct, oss.str());
  }
  
  void testOutput()
  {
    testOutput1("NTESUKI_YES", NTESUKI_YES);
    testOutput1("NTESUKI_NO", NTESUKI_NO);
    testOutput1("NTESUKI_UNKNOWN(0)", newNtesukiUnkown(0));
    testOutput1("NTESUKI_UNKNOWN(10)", newNtesukiUnkown(10));
    testOutput1("NTESUKI_UNKNOWN(100)", newNtesukiUnkown(100));
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiResultTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
