#ifndef _DO_ESCAPE_MOVES_TEST_H
#define _DO_ESCAPE_MOVES_TEST_H
#include "osl/state.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
using namespace osl;

class doEscapeMovesTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( doEscapeMovesTest );
  CPPUNIT_TEST( testValid );
  CPPUNIT_TEST( testCapture );
  CPPUNIT_TEST( testEscape );
  CPPUNIT_TEST( testMid );
  CPPUNIT_TEST( testMoveMember );
  CPPUNIT_TEST_SUITE_END();
private:
  BitSimpleState state;
public:
  void setUp();
  void testValid();
  void testCapture();
  void testEscape();
  void testMid();
  void testMoveMember();
};

#endif /* _DO_ALL_MOVES_TEST_H */
