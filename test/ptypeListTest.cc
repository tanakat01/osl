#include "osl/ptypeList.h"
#include <iostream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class ptypeListTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( ptypeListTest );
  CPPUNIT_TEST( testShow );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testShow();
};


CPPUNIT_TEST_SUITE_REGISTRATION(ptypeListTest);

typedef PtypeListFilter<PtypeListAll,CheckHasMoveMask<DirectionTraits<U>::mask> >::Result PtypeListHasUpMove;

void ptypeListTest::testShow(){
  {
    PtypeListAll::show(std::cout); 
    std::cout << std::endl;
  }
  {
    PtypeListIsBasic::show(std::cout);
    std::cout << std::endl;
  }
  {
    PtypeListHasUpMove::show(std::cout);
    std::cout << std::endl;
  }
}
