/* FixedCapacityVectorTest.cc
 */
#include "osl/misc/fixedCapacityVector.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <set>

class FixedCapacityVectorTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(FixedCapacityVectorTest);
  CPPUNIT_TEST(testUniq);
  CPPUNIT_TEST(testErase);
  CPPUNIT_TEST_SUITE_END();
public:
  void testUniq();
  void testErase();
};

CPPUNIT_TEST_SUITE_REGISTRATION(FixedCapacityVectorTest);
using namespace osl;

void FixedCapacityVectorTest::testUniq()
{
  std::multiset<int> s;
  FixedCapacityVector<int,1000> v;
  for (size_t i=0; i<700; ++i)
  {
    const int e = random() % 128;
    s.insert(e);
    v.push_back(e);
  }
  CPPUNIT_ASSERT_EQUAL(s.size(), v.size());
  std::set<int> u(s.begin(), s.end());
  CPPUNIT_ASSERT(u.size() < v.size());
  v.unique();
  CPPUNIT_ASSERT_EQUAL(u.size(), v.size());
  std::sort(v.begin(), v.end());
  CPPUNIT_ASSERT(std::equal(u.begin(), u.end(), v.begin()));
}

void FixedCapacityVectorTest::testErase()
{
  FixedCapacityVector<int,4> v;
  v.push_back(1);
  v.push_back(2);
  v.push_back(3);
  v.push_back(1);
  CPPUNIT_ASSERT_EQUAL((size_t)4, v.size());
  v.erase(1);
  CPPUNIT_ASSERT_EQUAL((size_t)2, v.size());
  CPPUNIT_ASSERT_EQUAL(2, v[0]);
  CPPUNIT_ASSERT_EQUAL(3, v[1]);
  v.erase(3);
  CPPUNIT_ASSERT_EQUAL((size_t)1, v.size());
  v.erase(2);
  CPPUNIT_ASSERT_EQUAL((size_t)0, v.size());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
