#include "osl/ntesuki/ntesukiTable.h"
#include "osl/hash/hashKey.h"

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
  CPPUNIT_TEST(testAllocateWithMove);
  CPPUNIT_TEST(testErase);
#if 0
  CPPUNIT_TEST(testPass);
#endif
  CPPUNIT_TEST_SUITE_END();
public:
  void testCreation();
  void testSize();
  void testAllocate();
  void testFind();
  void testAllocateWithMove();
  void testErase();
#if 0
  void testPass();
#endif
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

  NtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());
}

void NtesukiTableTest::testFind()
{
  NtesukiTable table(100,false);
  const HashKey k;
  CPPUNIT_ASSERT_EQUAL(0u, table.size());

  NtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);

  NtesukiRecord *newrecord = table.find(k);
  CPPUNIT_ASSERT(newrecord);
  CPPUNIT_ASSERT_EQUAL(record, newrecord);

  const HashKey kb = k.newHashWithMove(Move::PASS(BLACK));
  NtesukiRecord *brecord = table.allocate(kb, PieceStand(), 0);
  CPPUNIT_ASSERT(brecord);
  CPPUNIT_ASSERT(record != brecord);
  CPPUNIT_ASSERT(newrecord != brecord);

  NtesukiRecord *newrecord2 = table.find(k);
  CPPUNIT_ASSERT_EQUAL(newrecord, newrecord2);
#if 0
  newrecord = table.find(k);
  CPPUNIT_ASSERT(!newrecord);
#endif
}

void NtesukiTableTest::testAllocateWithMove()
{
  NtesukiTable table(100,false);
  const HashKey k;

  CPPUNIT_ASSERT_EQUAL(0u, table.size());
  NtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());

  NtesukiMove move(Move(Position(7, 7), Position(7, 6),
			PAWN, PTYPE_EMPTY,
			false, BLACK));
  NtesukiRecord *record_move = table.allocateWithMove(record, 0, move);
  CPPUNIT_ASSERT(record_move);
  CPPUNIT_ASSERT_EQUAL(record_move, table.findWithMove(record, move));
  CPPUNIT_ASSERT_EQUAL(2u, table.size());
}

void NtesukiTableTest::testErase()
{
  NtesukiTable table(10,false);
  const HashKey k;

  for (int i = 0; i < 100; ++i)
  {
    CPPUNIT_ASSERT_EQUAL(0u, table.size());
    NtesukiRecord *record = table.allocate(k, PieceStand(), 0);
    CPPUNIT_ASSERT(record);
    CPPUNIT_ASSERT_EQUAL(1u, table.size());

    table.erase(k);
    CPPUNIT_ASSERT_EQUAL(0u, table.size());

    record = table.find(k);
    CPPUNIT_ASSERT_EQUAL((NtesukiRecord *)NULL, record);
  }
}


#if 0
void NtesukiTableTest::testPass()
{
  NtesukiTable table(100,false);
  const HashKey k;

  CPPUNIT_ASSERT_EQUAL(0u, table.size());
  NtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());

  NtesukiRecord *record_pass = table.allocatePass<BLACK>(record, 0);
  CPPUNIT_ASSERT(record_pass);
  CPPUNIT_ASSERT_EQUAL(2u, table.size());
  CPPUNIT_ASSERT_EQUAL(record_pass, record->getPass());

  NtesukiRecord *record_pass_pass = table.allocatePass<WHITE>(record_pass, 0);
  CPPUNIT_ASSERT(record_pass_pass);
  CPPUNIT_ASSERT_EQUAL(2u, table.size());
  CPPUNIT_ASSERT_EQUAL(record, record_pass_pass);
}
#endif

CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiTableTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
