#ifndef _DO_ADD_EFFECT_MOVES_TEST_H
#define _DO_ADD_EFFECT_MOVES_TEST_H
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestResult.h>
#include <cppunit/TextTestRunner.h>
#include <cppunit/extensions/HelperMacros.h>
#include <osl/doAddEffectMoves.h>
#include <osl/state.h>
using namespace osl;

class doAddEffectMovesTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( doAddEffectMovesTest );
  CPPUNIT_TEST( testPut );
  CPPUNIT_TEST( testMove );
  CPPUNIT_TEST( testOpen );
  CPPUNIT_TEST( testMoveMember );
  CPPUNIT_TEST_SUITE_END();
private:
  BitSimpleState state;
public:
  void setUp();
  void testPut();
  void testMove();
  void testOpen();
  void testMoveMember();
};

#endif /* _DO_ALL_MOVES_TEST_H */
