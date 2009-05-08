/**
 * vector.t.cc
 */
#include "osl/stl/vector.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class VectorTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(VectorTest);
  CPPUNIT_TEST(testConstruct);
  CPPUNIT_TEST(testPushBack);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConstruct();
  void testPushBack();
};

CPPUNIT_TEST_SUITE_REGISTRATION(VectorTest);
using namespace osl;

void VectorTest::testConstruct()
{
  vector<int> v;
  vector<int> v100(100);
}

void VectorTest::testPushBack()
{
  vector<int> v;
  for (int i=0; i<16; ++i)
    v.push_back(i);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
