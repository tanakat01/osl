#ifndef _DO_ALL_MOVES_TEST_H
#define _DO_ALL_MOVES_TEST_H
#include <cppunit/TestCase.h>
#include <cppunit/TestCaller.h>
#include <cppunit/TestSuite.h>
#include <cppunit/TestResult.h>
#include <cppunit/TextTestRunner.h>
#include <cppunit/extensions/HelperMacros.h>
#include <osl/doAllMoves.h>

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
