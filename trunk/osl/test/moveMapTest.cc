#include "osl/moveMap.h"
#include "osl/moveLogProbSet.h"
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
  CPPUNIT_TEST(testIteration);
  CPPUNIT_TEST(testAssignIfBetter);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCreation();
  void testInsert();
  void testKey();
  void testIteration();
  void testAssignIfBetter();
};

CPPUNIT_TEST_SUITE_REGISTRATION(moveMapTest);

const Move m61hi = newDrop(newPosition(6,1),ROOK,BLACK);
const Move m6261hi = newMove(newPosition(6,2),newPosition(6,1),PTYPE_EMPTY,ROOK,false,BLACK);
typedef MoveMap<MoveLogProb> map_t;

void moveMapTest::testCreation()
{
  map_t map;
}

void moveMapTest::testInsert()
{
  map_t map;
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

void moveMapTest::testIteration()
{
  map_t map;
  CPPUNIT_ASSERT(map.begin() == map.end());

  MoveLogProb m61hi100(m61hi, 100);
  map.assign(m61hi100);
  map_t::const_iterator p = map.begin();
  CPPUNIT_ASSERT(p != map.end());
  CPPUNIT_ASSERT_EQUAL(m61hi100, *p);
  ++p;
  CPPUNIT_ASSERT(p == map.end());

  // move が同じなら上書きする (要素が増えない)
  MoveLogProb m61hi200(m61hi, 200);
  map.assign(m61hi200);
  p = map.begin();
  CPPUNIT_ASSERT(p != map.end());
  CPPUNIT_ASSERT_EQUAL(m61hi200, *p);
  ++p;
  CPPUNIT_ASSERT(p == map.end());

  // 違うmove だと要素が増える
  MoveLogProb m6261hi100(m6261hi, 100);
  map.assign(m6261hi100);
  p = map.begin();
  CPPUNIT_ASSERT(p != map.end());
  CPPUNIT_ASSERT_EQUAL(m61hi200, *p);
  ++p;
  CPPUNIT_ASSERT(p != map.end());
  CPPUNIT_ASSERT_EQUAL(m6261hi100, *p);
  ++p;
  CPPUNIT_ASSERT(p == map.end());
}

void moveMapTest::testAssignIfBetter()
{
  MoveLogProbSet set;
  CPPUNIT_ASSERT(set.begin() == set.end());

  MoveLogProb m61hi100(m61hi, 100);
  CPPUNIT_ASSERT(set.assignIfBetter(m61hi100));
  MoveLogProbSet::const_iterator p = set.begin();
  CPPUNIT_ASSERT(p != set.end());
  CPPUNIT_ASSERT_EQUAL(m61hi100, *p);
  ++p;
  CPPUNIT_ASSERT(p == set.end());

  // move が同じで確率が高くないなら そのまま
  CPPUNIT_ASSERT(! set.assignIfBetter(m61hi100));
  MoveLogProb m61hi200(m61hi, 200);
  CPPUNIT_ASSERT(! set.assignIfBetter(m61hi200));

  MoveLogProb m61hi80(m61hi, 80);
  CPPUNIT_ASSERT(set.assignIfBetter(m61hi80));

  p = set.begin();
  CPPUNIT_ASSERT(p != set.end());
  CPPUNIT_ASSERT_EQUAL(m61hi80, *p);
  ++p;
  CPPUNIT_ASSERT(p == set.end());
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
