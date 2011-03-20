/* hash_map.t.cc
 */
#include "osl/stl/hash_map.h"
#include "osl/hash/hashKey.h"
#include "osl/move.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class HashMapTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(HashMapTest);
  CPPUNIT_TEST(testConstruct);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConstruct();
};

CPPUNIT_TEST_SUITE_REGISTRATION(HashMapTest);
using namespace osl;

void HashMapTest::testConstruct()
{
  {
    hash_map<int,int> m0;
    m0[7] = 3;
  }
  {
    hash_map<HashKey,int> m0;
    m0[HashKey()] = 3;
  
    hash_map<Move,int> m2;
    m2[Move(Square(3,2),ROOK,BLACK)] = 3;
  }
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
