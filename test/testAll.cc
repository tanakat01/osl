#include "boardTest.h"
#include "ptypeTest.h"
#include "playerTest.h"
#include "pieceTest.h"
#include "stateTest.h"
#include "recordTest.h"
#include "csaTest.h"
#include "directionTest.h"
#include "effectTest.h"
#include "hashTest.h"
#include "evalTest.h"
#include "mtdfTest.h"
#include "rpMoveGenTest.h"
#include "generateAllMovesTest.h"
#include "generateAddEffectMovesTest.h"
#include "generateEscapeMovesTest.h"
#include <cppunit/TextTestRunner.h>

bool isShortTest=true;
int main(int ac,char **ag){
  CppUnit::TextTestRunner runner;
  runner.addTest( boardTest::suite());
  runner.addTest( ptypeTest::suite());
  runner.addTest( playerTest::suite());
  runner.addTest( pieceTest::suite());
  runner.addTest( stateTest::suite());
  runner.addTest( recordTest::suite());
  runner.addTest( csaTest::suite());
  runner.addTest( directionTest::suite());
  runner.addTest( generateAllMovesTest::suite());
  runner.addTest( generateAddEffectMovesTest::suite());
  runner.addTest( effectTest::suite());
  runner.addTest( hashTest::suite());
  runner.addTest( evalTest::suite());
  runner.addTest( mtdfTest::suite());
  runner.addTest( rpMoveGenTest::suite());
  runner.addTest( generateEscapeMovesTest::suite());
  runner.run();
  return 0;
}
