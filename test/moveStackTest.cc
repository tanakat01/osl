/* moveStackTest.cc
 */
#include "osl/moveStack.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <set>

class moveStackTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(moveStackTest);
  CPPUNIT_TEST(testPush);
  CPPUNIT_TEST_SUITE_END();
public:
  void testPush();
};

CPPUNIT_TEST_SUITE_REGISTRATION(moveStackTest);
using namespace osl;

void moveStackTest::testPush()
{
  MoveStack s;
  CPPUNIT_ASSERT_EQUAL(0ul, s.size());
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove());
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove(1));
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove(2));
  
  const Move move71rook = 
    newMove(OFFBOARD,newPosition(7,1),ROOK,PTYPE_EMPTY,false,BLACK);
  s.push(move71rook);

  CPPUNIT_ASSERT_EQUAL(1ul, s.size());
  CPPUNIT_ASSERT_EQUAL(true, s.hasLastMove());
  CPPUNIT_ASSERT_EQUAL(true, s.hasLastMove(1));
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove(2));
  CPPUNIT_ASSERT_EQUAL(move71rook, s.lastMove());
  CPPUNIT_ASSERT_EQUAL(move71rook, s.lastMove(1));

  s.pop();

  CPPUNIT_ASSERT_EQUAL(0ul, s.size());
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove());
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove(1));
  CPPUNIT_ASSERT_EQUAL(false, s.hasLastMove(2));
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
