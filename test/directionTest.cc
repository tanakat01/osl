#include "directionTest.h"
#include "osl/direction.h"
#include <iostream>
using namespace osl;
extern bool isShortTest;

CPPUNIT_TEST_SUITE_REGISTRATION(directionTest);

template<int i>
static void showDirect(){
  Direction d=static_cast<Direction>(i);
  std::cout << i << "," << d << "," << DirectionTraits<static_cast<Direction>(i)>::mask << std::endl;
}
void directionTest::testShow(){
  if (! isShortTest)
  {
    showDirect<0>();
    showDirect<1>();
    showDirect<2>();
    showDirect<3>();
    showDirect<4>();
    showDirect<5>();
    showDirect<6>();
    showDirect<7>();
    showDirect<8>();
    showDirect<9>();
    showDirect<10>();
    showDirect<11>();
    showDirect<12>();
    showDirect<13>();
    showDirect<14>();
    showDirect<15>();
    showDirect<16>();
    showDirect<17>();
  }
#if 0
  コンパイル不能
  std::cout << "directionTable.getDirection(-17)=" << directionTable.getDirection(static_cast<Offset>(-17)) << std::endl;
  std::cout << "directionTable.getDirection(-16)=" << directionTable.getDirection(static_cast<Offset>(-16)) << std::endl;
#endif
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
