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
  CPPUNIT_TEST(testUniq);
  CPPUNIT_TEST(testDag);
  CPPUNIT_TEST(testPop);
  CPPUNIT_TEST_SUITE_END();
public:
  void testUniq();
  void testDag();
  void testPop();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PathEncodingTest);
extern bool isShortTest;

void PathEncodingTest::testDag()
{
  const Move m76fu = newMove(newPosition(7,7), newPosition(7,6), PAWN, 
			     PTYPE_EMPTY, false, BLACK);
  const Move m26fu = newMove(newPosition(2,7), newPosition(2,6), PAWN, 
			     PTYPE_EMPTY, false, BLACK);
  const Move m34fu = newMove(newPosition(3,3), newPosition(3,4), PAWN, 
			     PTYPE_EMPTY, false, WHITE);
  PathEncoding path1, path2;
  path1.pushMove(0, m76fu);
  path1.pushMove(1, m34fu);
  path1.pushMove(2, m26fu);
  
  path2.pushMove(0, m26fu);
  path2.pushMove(1, m34fu);
  path2.pushMove(2, m76fu);
  CPPUNIT_ASSERT(path1 != path2);
}

void PathEncodingTest::testPop()
{
  const Move m76fu = newMove(newPosition(7,7), newPosition(7,6), PAWN, 
			     PTYPE_EMPTY, false, BLACK);
  const Move m34fu = newMove(newPosition(3,3), newPosition(3,4), PAWN, 
			     PTYPE_EMPTY, false, WHITE);
  PathEncoding path1, path2;
  path1.pushMove(0, m76fu);
  CPPUNIT_ASSERT(path1 != path2);
  path1.popMove(0, m76fu);
  CPPUNIT_ASSERT(path1 == path2);
  
  path1.pushMove(0, m76fu);
  path2.pushMove(0, m76fu);
  CPPUNIT_ASSERT(path1 == path2);

  path1.pushMove(1, m34fu);
  CPPUNIT_ASSERT(path1 != path2);
  path1.popMove(1, m34fu);
  CPPUNIT_ASSERT(path1 == path2);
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
	const bool uh = highs.insert(h).second;
	const bool ul = lows.insert(l).second;
	if (! uh)
	{
	  ++deja_high;
	  if (! isShortTest)
	    std::cerr << "h! " << i << " " << j << " " << k << "\n";
	}
	if (! ul)
	{
	  ++deja_low;
	  if (! isShortTest)
	    std::cerr << "l! " << i << " " << j << " " << k << "\n";
	}
	CPPUNIT_ASSERT(uh || ul);
      }
    }
  }
  CPPUNIT_ASSERT(deja_low + deja_high< 256);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
