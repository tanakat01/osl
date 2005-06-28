/* effect5x3.t.cc
 */
#include "osl/progress/effect5x3.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class ProgressEffect5x3Test : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(ProgressEffect5x3Test);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(ProgressEffect5x3Test);

using namespace osl;
using namespace osl::progress;

void ProgressEffect5x3Test::testConsistent()
{
  consistencyTest<Effect5x3>();
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
