#include _TESTHEADER_
#include <cppunit/TextTestRunner.h>

bool isShortTest=false;
int main(int ac,char **ag){
  CppUnit::TextTestRunner runner;
  runner.addTest( _TESTCLASS_ ::suite());
  runner.run();
  return 0;
}
