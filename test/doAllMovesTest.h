#ifndef _DO_ALL_MOVES_TEST_H
#define _DO_ALL_MOVES_TEST_H
#include "osl/state.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class doAllMovesTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( doAllMovesTest );
  CPPUNIT_TEST( testMoveGen );
  CPPUNIT_TEST( testMoveMember );
  CPPUNIT_TEST_SUITE_END();
 private:
  osl::BitSimpleState state;
 public:
  void setUp();
  void testMoveGen();
  void testMoveMember();
};

#endif /* _DO_ALL_MOVES_TEST_H */
