#include "osl/board.h"
#include "osl/bitXmask.h"
#include <iostream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;

class bitXmaskTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( bitXmaskTest );
  CPPUNIT_TEST_SUITE_END();
 public:
  void testShow();
};

CPPUNIT_TEST_SUITE_REGISTRATION(bitXmaskTest);

void bitXmaskTest::testShow(){
  Position p0=newPosition(8,3);
  BitXmask xMask;
  clearAll(xMask);
  set(xMask,getX(p0));
  std::cerr << p0 << ',' << xMask ;
}

