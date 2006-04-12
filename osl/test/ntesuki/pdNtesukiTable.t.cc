#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/hash/hashKey.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::ntesuki;

class PdNtesukiTableTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PdNtesukiTableTest);
  CPPUNIT_TEST(testCreation);
  CPPUNIT_TEST(testSize);
  CPPUNIT_TEST(testAllocate);
  CPPUNIT_TEST(testFind);
  CPPUNIT_TEST(testAllocateWithMove);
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
#if 0
  void testPass();
#endif
};

void PdNtesukiTableTest::testCreation()
{
  PdNtesukiTable table(1,false);
}

void PdNtesukiTableTest::testSize()
{
  PdNtesukiTable table(1,false);
  CPPUNIT_ASSERT_EQUAL(0u, table.size());
}

void PdNtesukiTableTest::testAllocate()
{
  PdNtesukiTable table(100,false);
  HashKey k;
  CPPUNIT_ASSERT_EQUAL(0u, table.size());

  PdNtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());
}

void PdNtesukiTableTest::testFind()
{
  PdNtesukiTable table(100,false);
  const HashKey k;
  CPPUNIT_ASSERT_EQUAL(0u, table.size());

  PdNtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);

  PdNtesukiRecord *newrecord = table.find(k);
  CPPUNIT_ASSERT(newrecord);
  CPPUNIT_ASSERT_EQUAL(record, newrecord);

  const HashKey kb = k.newHashWithMove(Move::PASS(BLACK));
  PdNtesukiRecord *brecord = table.allocate(kb, PieceStand(), 0);
  CPPUNIT_ASSERT(brecord);
  CPPUNIT_ASSERT(record != brecord);
  CPPUNIT_ASSERT(newrecord != brecord);

  PdNtesukiRecord *newrecord2 = table.find(k);
  CPPUNIT_ASSERT_EQUAL(newrecord, newrecord2);
#if 0
  newrecord = table.find(k);
  CPPUNIT_ASSERT(!newrecord);
#endif
}

void PdNtesukiTableTest::testAllocateWithMove()
{
  PdNtesukiTable table(100,false);
  const HashKey k;

  CPPUNIT_ASSERT_EQUAL(0u, table.size());
  PdNtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());

  NtesukiMove move(Move(Position(7, 7), Position(7, 6),
			PAWN, PTYPE_EMPTY,
			false, BLACK));
  PdNtesukiRecord *record_move = table.allocateWithMove(record, 0, move);
  CPPUNIT_ASSERT(record_move);
  CPPUNIT_ASSERT_EQUAL(record_move, move.getRecord());
  CPPUNIT_ASSERT_EQUAL(2u, table.size());
}


#if 0
void PdNtesukiTableTest::testPass()
{
  PdNtesukiTable table(100,false);
  const HashKey k;

  CPPUNIT_ASSERT_EQUAL(0u, table.size());
  PdNtesukiRecord *record = table.allocate(k, PieceStand(), 0);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, table.size());

  PdNtesukiRecord *record_pass = table.allocatePass<BLACK>(record, 0);
  CPPUNIT_ASSERT(record_pass);
  CPPUNIT_ASSERT_EQUAL(2u, table.size());
  CPPUNIT_ASSERT_EQUAL(record_pass, record->getPass());

  PdNtesukiRecord *record_pass_pass = table.allocatePass<WHITE>(record_pass, 0);
  CPPUNIT_ASSERT(record_pass_pass);
  CPPUNIT_ASSERT_EQUAL(2u, table.size());
  CPPUNIT_ASSERT_EQUAL(record, record_pass_pass);
}
#endif

CPPUNIT_TEST_SUITE_REGISTRATION(PdNtesukiTableTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
