#include "osl/boardKey.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class BoardKeyTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(BoardKeyTest);
  // ここに(テストのための)メソッドを列挙する．
  CPPUNIT_TEST(testAccess);
  CPPUNIT_TEST(testSize);
  CPPUNIT_TEST_SUITE_END();
public:
  void testAccess();
  void testSize();
};

CPPUNIT_TEST_SUITE_REGISTRATION(BoardKeyTest);

void BoardKeyTest::testAccess()
{
  GeneralBoardKey<unsigned int,4> boardKey;
  boardKey[0]=3;
  CPPUNIT_ASSERT_EQUAL(3u,boardKey[0]);
}

void BoardKeyTest::testSize()
{
  GeneralBoardKey<unsigned int,4> boardKey;
  CPPUNIT_ASSERT_EQUAL((size_t)4,boardKey.size());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
