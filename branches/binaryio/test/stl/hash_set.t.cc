/* hash_set.t.cc
 */
#include "osl/stl/hash_set.h"
#include "osl/hash/hashKey.h"
#include "osl/move.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class HashSetTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(HashSetTest);
  CPPUNIT_TEST(testConstruct);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConstruct();
};

CPPUNIT_TEST_SUITE_REGISTRATION(HashSetTest);
using namespace osl;

void HashSetTest::testConstruct()
{
  {
    hash_set<int> s0;
    s0.insert(7);
  }
  {
    hash_set<HashKey> s0;
    s0.insert(HashKey());
  
    hash_set<Move> s2;
    s2.insert(Move(Square(3,2),ROOK,BLACK));
  }
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
