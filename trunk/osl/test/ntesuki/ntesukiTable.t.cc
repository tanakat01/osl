#include "osl/ntesuki/ntesukiTable.h"
#include "osl/hashKey.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::ntesuki;

class NtesukiTableTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(NtesukiTableTest);
  CPPUNIT_TEST(testCreation);
  CPPUNIT_TEST(testSize);
  CPPUNIT_TEST(testAllocate);
  CPPUNIT_TEST(testFind);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCreation();
  void testSize();
  void testAllocate();
  void testFind();
};

void NtesukiTableTest::testCreation()
{
  NtesukiTable table(1,false);
}

void NtesukiTableTest::testSize()
{
  NtesukiTable table(1,false);
  CPPUNIT_ASSERT_EQUAL(0u, table.size());
}

void NtesukiTableTest::testAllocate()
{
  NtesukiTable table(100,false);
  HashKey k;
  CPPUNIT_ASSERT_EQUAL(0u, table.size());

  NtesukiRecord *record = table.allocate(k);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());
}

void NtesukiTableTest::testFind()
{
  NtesukiTable table(100,false);
  HashKey k;
  CPPUNIT_ASSERT_EQUAL(0u, table.size());

  NtesukiRecord *record = table.allocate(k);

  NtesukiRecord *newrecord = table.find(k);
  CPPUNIT_ASSERT_EQUAL(record, newrecord);
}

CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiTableTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
