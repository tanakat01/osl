#include "osl/boardBitMask.h"
#include <iostream>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class boardBitMaskTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( boardBitMaskTest );
  CPPUNIT_TEST( testShowTable );
  CPPUNIT_TEST_SUITE_END();
public:
  boardBitMaskTest();
  void testShowTable();
};

CPPUNIT_TEST_SUITE_REGISTRATION(boardBitMaskTest);
using namespace osl;

extern bool isShortTest;

boardBitMaskTest::boardBitMaskTest(){
}

void boardBitMaskTest::testShowTable(){
  if(isShortTest) return;
  for(int y=1;y<=9;y++)
    for(int x=1;x<=9;x++){
      Position pos=newPosition(x,y);
      std::cout << pos << ":" << boardBitMaskTable.getMask(pos) << std::endl;
    }
}

