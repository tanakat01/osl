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
    PdNtesukiRecord nr(Position::STAND(), /*PieceStand(),*/ 0u);

    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      CPPUNIT_ASSERT_EQUAL(ProofDisproof(1, 1), nr[i]);
    }
    CPPUNIT_ASSERT(!nr.isVisited());
    CPPUNIT_ASSERT(nr.needMoveGeneration(0));
    CPPUNIT_ASSERT(nr.needMoveGeneration(1));
    nr.moves_checkmate.push_back(Move(Position(5,5), KNIGHT, WHITE));
    CPPUNIT_ASSERT(!nr.needMoveGeneration(0));
    CPPUNIT_ASSERT(nr.needMoveGeneration(1));
    nr.moves_ntesuki.push_back(Move(Position(5,5), KNIGHT, WHITE));
    CPPUNIT_ASSERT(!nr.needMoveGeneration(0));
    CPPUNIT_ASSERT(!nr.needMoveGeneration(1));
  }

  void testModify()
  {
    PdNtesukiRecord nr(Position::STAND(), /*PieceStand(),*/ 0);
    const PdNtesukiRecord& nrc = nr;

    nr[0] = ProofDisproof::NoCheckmate();
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::NoCheckmate(), nrc[0]);

    nr[1] = ProofDisproof::Checkmate();
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::Checkmate(), nrc[1]);

    nr[2] = ProofDisproof(1, 1);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(1, 1), nrc[2]);
  }

};

CPPUNIT_TEST_SUITE_REGISTRATION(PdNtesukiRecordTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
