#include "playerTest.h"
#include <iostream>

void playerTest::testAlt(){
  CPPUNIT_ASSERT( alt(BLACK)==WHITE );
  CPPUNIT_ASSERT( alt(WHITE)==BLACK );
}

void playerTest::testShow(){
  std::cout << BLACK << std::endl;
  std::cout << WHITE << std::endl;
}
