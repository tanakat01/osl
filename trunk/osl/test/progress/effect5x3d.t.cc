/* effect5x3.t.cc
 */
#include "osl/progress/effect5x3d.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class ProgressEffect5x3dTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(ProgressEffect5x3dTest);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST(testConsistentUpdate);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testConsistent();
  void testConsistentUpdate();
};

CPPUNIT_TEST_SUITE_REGISTRATION(ProgressEffect5x3dTest);

using namespace osl;
using namespace osl::progress;

void ProgressEffect5x3dTest::testConsistent()
{
  consistencyTest<Effect5x3d>();
}

void ProgressEffect5x3dTest::testConsistentUpdate()
{
  consistencyTestUpdate<Effect5x3d>();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
