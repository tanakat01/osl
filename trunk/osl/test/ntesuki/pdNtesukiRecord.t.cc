#include "osl/ntesuki/pdNtesukiRecord.h"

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
    PdNtesukiRecord nr;

    for (unsigned int i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      CPPUNIT_ASSERT_EQUAL(makeProofDisproof(1, 1), nr[i]);
    }
    CPPUNIT_ASSERT(!nr.isVisited());
  }

  void testModify()
  {
    PdNtesukiRecord nr;
    const PdNtesukiRecord& nrc = nr;

    nr[0] = NoCheckmate;
    CPPUNIT_ASSERT_EQUAL(NoCheckmate, nrc[0]);

    nr[1] = Checkmate;
    CPPUNIT_ASSERT_EQUAL(Checkmate, nrc[1]);

    nr[2] = makeProofDisproof(1, 1);
    CPPUNIT_ASSERT_EQUAL(makeProofDisproof(1, 1), nrc[2]);
  }

};

CPPUNIT_TEST_SUITE_REGISTRATION(PdNtesukiRecordTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
