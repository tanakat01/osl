#include "osl/move.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class MoveTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MoveTest);
  CPPUNIT_TEST(testPass);
  CPPUNIT_TEST(testValid);
  CPPUNIT_TEST_SUITE_END();
public:
  void testValid() {
    const Move drop(Position(5,5), KNIGHT, WHITE);
    CPPUNIT_ASSERT(drop.isValid()); 

    const Move bug = Move::makeDirect(-58698240);
    CPPUNIT_ASSERT(! bug.isValid()); // KINGを取る55桂打
  }
  void testPass()
  {
    const Move pass = Move::PASS();
    // 以下のメソッドは安全に呼べる
    CPPUNIT_ASSERT_EQUAL(PTYPE_EMPTY, pass.ptype());
    CPPUNIT_ASSERT_EQUAL(PTYPE_EMPTY, pass.oldPtype());
    CPPUNIT_ASSERT_EQUAL(Position::STAND(), pass.from());
    CPPUNIT_ASSERT_EQUAL(Position::STAND(), pass.to());
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(MoveTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
