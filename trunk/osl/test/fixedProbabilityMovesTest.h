#ifndef _FIXED_PROBABILITY_MOVES_TEST_H
#define _FIXED_PROBABILITY_MOVES_TEST_H
#include "osl/state/pawnMaskState.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class fixedProbabilityMovesTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( fixedProbabilityMovesTest );
  CPPUNIT_TEST( testGenMove );
  //CPPUNIT_TEST( testOneMove );
  CPPUNIT_TEST_SUITE_END();
 private:
  osl::PawnMaskState state;
 public:
  void setUp();
  void testGenMove();
  void testOneMove();
};

#endif /* _FIXED_PROBABILITY_MOVES_TEST_H */
