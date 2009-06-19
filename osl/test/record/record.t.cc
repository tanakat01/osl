#include "osl/record/record.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>
using namespace osl;
extern bool isShortTest;

class recordTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( recordTest );
  CPPUNIT_TEST( testShow );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testShow();
};

CPPUNIT_TEST_SUITE_REGISTRATION(recordTest);

void recordTest::testShow(){
  Record r;
  if (! isShortTest)
  {
    std::cout << r << std::endl;
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
