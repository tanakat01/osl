// piecePairPieceEval.t.cc
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/apply_move/doUndoMoveLock.h"
#include "../consistencyTest.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>
using namespace osl;

class PiecePairPieceEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PiecePairPieceEvalTest);
  CPPUNIT_TEST(testLoad);
  // testEval 以降は testLoad の後にテストすること
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testEval();
  void testConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PiecePairPieceEvalTest);

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::ppair;
extern bool isShortTest;

void PiecePairPieceEvalTest::testLoad()
{
  const char *filename = PPAIRFILE;
  CPPUNIT_ASSERT(PiecePairPieceTable::Table.setUp(filename));
}


void PiecePairPieceEvalTest::testConsistent()
{
  consistencyTest<PiecePairPieceEval>();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
