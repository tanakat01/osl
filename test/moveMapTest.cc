#include "osl/moveMap.h"
#include "osl/moveLogProb.h"
#include <set>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
using namespace osl;

class moveMapTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(moveMapTest);
  CPPUNIT_TEST(testCreation);
  CPPUNIT_TEST(testInsert);
  CPPUNIT_TEST(testKey);
#if 1
  CPPUNIT_TEST(testIteration);
#endif
  CPPUNIT_TEST_SUITE_END();
public:
  void testCreation();
  void testInsert();
  void testKey();
  void testIteration();
};

CPPUNIT_TEST_SUITE_REGISTRATION(moveMapTest);

void moveMapTest::testCreation()
{
  MoveMap<MoveLogProb> map;
}

void moveMapTest::testInsert()
{
  MoveMap<MoveLogProb> map;
  const Move m61hi = newDrop(newPosition(6,1),ROOK,BLACK);
  MoveLogProb m1(m61hi, 100);
  CPPUNIT_ASSERT(! map.find(m1.getMove()));
  map.assign(m1);
  CPPUNIT_ASSERT(map.find(m1.getMove()));
  CPPUNIT_ASSERT_EQUAL(m1, *map.find(m1.getMove()));

  MoveLogProb m2(m61hi, 200);
  map.assign(m2);
  CPPUNIT_ASSERT_EQUAL(m2, *map.find(m2.getMove()));
}

/**
 * key のuniqueness をテストする
 */
void moveMapTest::testKey()
{
  typedef std::set<size_t> set_t;
  set_t s;
  for (int x=1; x<=9; ++x)
  {
    for (int y=1; y<=9; ++y)
    {
      const Position pos = newPosition(x,y);
      const Move m = newMove(pos, pos, ROOK, PTYPE_EMPTY, false, BLACK);
      const size_t index = MoveMapKey::makeKey(m);
      CPPUNIT_ASSERT(s.find(index) == s.end());
      s.insert(index);
      const Move md = newDrop(pos, PAWN, BLACK);
      CPPUNIT_ASSERT_EQUAL(index, MoveMapKey::makeKey(md));
    }
  }
}
#if 1
void moveMapTest::testIteration()
{
  MoveMap<MoveLogProb> map;
  CPPUNIT_ASSERT(map.begin() == map.end());
}
#endif
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
