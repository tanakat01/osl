/* pathEncoding.t.cc
 */
#include "osl/pathEncoding.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <ext/hash_set>
#include <iostream>
using namespace osl;

class PathEncodingTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PathEncodingTest);
  CPPUNIT_TEST(testDag);
  CPPUNIT_TEST(testPop);
  CPPUNIT_TEST(testUniq);
  CPPUNIT_TEST(testTurn);
  CPPUNIT_TEST_SUITE_END();
public:
  void testUniq();
  void testDag();
  void testPop();
  void testTurn();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PathEncodingTest);
extern bool isShortTest;

void PathEncodingTest::testTurn()
{
  PathEncoding b(BLACK);
  CPPUNIT_ASSERT_EQUAL(BLACK, b.getTurn());

  PathEncoding w(WHITE);
  CPPUNIT_ASSERT_EQUAL(WHITE, w.getTurn());
}

void PathEncodingTest::testDag()
{
  const Move m76fu = newMove(newPosition(7,7), newPosition(7,6), PAWN, 
			     PTYPE_EMPTY, false, BLACK);
  const Move m26fu = newMove(newPosition(2,7), newPosition(2,6), PAWN, 
			     PTYPE_EMPTY, false, BLACK);
  const Move m34fu = newMove(newPosition(3,3), newPosition(3,4), PAWN, 
			     PTYPE_EMPTY, false, WHITE);
  PathEncoding path1, path2;
  CPPUNIT_ASSERT_EQUAL(BLACK, path1.getTurn());

  PathEncoding path76fu(path1, m76fu);
  CPPUNIT_ASSERT(pathEncodingTable.get(0, m76fu));
  CPPUNIT_ASSERT(path1 != path76fu);
  path1.pushMove(m76fu);
  CPPUNIT_ASSERT_EQUAL(WHITE, path1.getTurn());
  CPPUNIT_ASSERT_EQUAL(WHITE, path76fu.getTurn());
  CPPUNIT_ASSERT_EQUAL(path1, path76fu);

  CPPUNIT_ASSERT(pathEncodingTable.get(1, m34fu));
  path1.pushMove(m34fu);
  CPPUNIT_ASSERT_EQUAL(BLACK, path1.getTurn());

  CPPUNIT_ASSERT(pathEncodingTable.get(2, m26fu));
  path1.pushMove(m26fu);
  CPPUNIT_ASSERT_EQUAL(WHITE, path1.getTurn());
  CPPUNIT_ASSERT_EQUAL(3, path1.getDepth());
  
  path2.pushMove(m26fu);
  CPPUNIT_ASSERT(path1 != path2);
  path2.pushMove(m34fu);
  CPPUNIT_ASSERT(path1 != path2);
  path2.pushMove(m76fu);
  CPPUNIT_ASSERT_EQUAL(WHITE, path1.getTurn());
  CPPUNIT_ASSERT(path1 != path2);
  CPPUNIT_ASSERT_EQUAL(path1.getDepth(), path2.getDepth());
}

void PathEncodingTest::testPop()
{
  const Move m76fu = newMove(newPosition(7,7), newPosition(7,6), PAWN, 
			     PTYPE_EMPTY, false, BLACK);
  const Move m34fu = newMove(newPosition(3,3), newPosition(3,4), PAWN, 
			     PTYPE_EMPTY, false, WHITE);
  PathEncoding path1, path2;
  CPPUNIT_ASSERT(path1 == path2);
  CPPUNIT_ASSERT_EQUAL(BLACK, path1.getTurn());

  path1.pushMove(m76fu);
  CPPUNIT_ASSERT_EQUAL(WHITE, path1.getTurn());
  CPPUNIT_ASSERT_EQUAL(1, path1.getDepth());
  CPPUNIT_ASSERT(path1 != path2);

  path1.popMove(m76fu);
  CPPUNIT_ASSERT_EQUAL(BLACK, path1.getTurn());
  CPPUNIT_ASSERT(path1 == path2);
  CPPUNIT_ASSERT_EQUAL(0, path1.getDepth());
  
  path1.pushMove(m76fu);
  CPPUNIT_ASSERT_EQUAL(WHITE, path1.getTurn());

  path2.pushMove(m76fu);
  CPPUNIT_ASSERT_EQUAL(WHITE, path2.getTurn());
  CPPUNIT_ASSERT(path1 == path2);

  path1.pushMove(m34fu);
  CPPUNIT_ASSERT(path1 != path2);
  CPPUNIT_ASSERT_EQUAL(WHITE, path2.getTurn());

  path1.popMove(m34fu);
  CPPUNIT_ASSERT(path1 == path2);
  CPPUNIT_ASSERT_EQUAL(WHITE, path2.getTurn());
}

void PathEncodingTest::testUniq()
{
  typedef __gnu_cxx::hash_set<unsigned int> set_t;
  set_t highs, lows;
  size_t deja_high = 0, deja_low = 0;
  for (size_t i=0; i<PathEncodingTable::MaxEncodingLength; ++i)
  {
    if (isShortTest && (i % 7))
      continue;
    if (i % 16==0)
      std::cerr << '.';
    for (size_t j=0; j<POSITION_SIZE; ++j)
    {
      for (int k=0; k<PTYPE_SIZE; ++k)
      {
	const unsigned long long value
	  = pathEncodingTable.get(i, (Position)j, (Ptype)(k+PTYPE_MIN));
	const unsigned int h = value >> 32;
	const unsigned int l = (unsigned int)value;
	CPPUNIT_ASSERT(l);
	CPPUNIT_ASSERT(h);
	CPPUNIT_ASSERT((l % 2) == 0);
	const bool uh = highs.insert(h).second;
	const bool ul = lows.insert(l).second;
	if (! uh)
	{
	  ++deja_high;
#if 0
	  if (! isShortTest)
	    std::cerr << "h! " << i << " " << j << " " << k << "\n";
#endif
	}
	if (! ul)
	{
	  ++deja_low;
#if 0
	  if (! isShortTest)
	    std::cerr << "l! " << i << " " << j << " " << k << "\n";
#endif
	}
	CPPUNIT_ASSERT(uh || ul);
      }
    }
  }
  if (! isShortTest)
    std::cerr << " dl " << deja_low << " dh " << deja_high << "\n";
  CPPUNIT_ASSERT(deja_low + deja_high< 387); // 374
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
