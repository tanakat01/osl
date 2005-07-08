#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/move.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::ntesuki;

class PdNtesukiRecordTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(PdNtesukiRecordTest);
  CPPUNIT_TEST(testGenerate);
  CPPUNIT_TEST(testModify);
  CPPUNIT_TEST_SUITE_END();
public:
  void testGenerate()
  {
    RecordList list;
    PdNtesukiRecord nr(0u, HashKey(), &list);

    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      CPPUNIT_ASSERT_EQUAL(ProofDisproof(1, 1), nr.getValue<BLACK>(i));
      CPPUNIT_ASSERT_EQUAL(ProofDisproof(1, 1), nr.getValue<WHITE>(i));
    }
    CPPUNIT_ASSERT(!nr.isVisited());
    CPPUNIT_ASSERT(nr.needMoveGeneration<BLACK>());
    nr.moves<BLACK>().push_front(Move(Position(5,5), KNIGHT, WHITE));
    CPPUNIT_ASSERT(!nr.needMoveGeneration<BLACK>());
  }

  void testModify()
  {
    RecordList list;
    PdNtesukiRecord nr(0, HashKey(), &list);
    const PdNtesukiRecord& nrc = nr;

    nr.setResult<BLACK>(0, ProofDisproof(), NULL, NULL, false);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(),
			 nrc.getValue<BLACK>(0));

    nr.setResult<BLACK>(1, ProofDisproof(), NULL, NULL, false);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(),
			 nrc.getValue<BLACK>(1));
  }

};

CPPUNIT_TEST_SUITE_REGISTRATION(PdNtesukiRecordTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
