#include "osl/checkmate/analyzer/proofTreeDepth.h"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::checkmate;
using namespace osl::checkmate::analyzer;

class ProofTreeDepthTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(ProofTreeDepthTest);
  CPPUNIT_TEST(testConstruction);
  CPPUNIT_TEST(testZero);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST(testThree);
  CPPUNIT_TEST_SUITE_END();
public:
  void testConstruction() 
  {
    ProofTreeDepth depth_analyzer;
  }
  void testZero();
  void testOne();
  void testThree();
};

CPPUNIT_TEST_SUITE_REGISTRATION(ProofTreeDepthTest);

const size_t limit = 400000;
void ProofTreeDepthTest::testZero()
{
  SimpleState sstate=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +KI * \n"
    "P3 *  *  *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState state(sstate);
  DualCheckMateSearcher<HashEffectState> checker(limit, false);
  const PathEncoding path(WHITE);
  const bool lose = checker.isLosingStateSlow(10, state, path);
  CPPUNIT_ASSERT_EQUAL(true, lose);

  const CheckHashTable& table = checker.getTable(BLACK);
  const CheckHashRecord *record = table.find(state.getHash());
  ProofTreeDepth depth_analyzer;
  CPPUNIT_ASSERT_EQUAL(0u, depth_analyzer.depth(record, false));
}

void ProofTreeDepthTest::testOne()
{
  SimpleState sstate=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState state(sstate);
  DualCheckMateSearcher<HashEffectState> checker(100, false);
  const PathEncoding path(BLACK);
  Move check_move;
  const bool win = checker.isWinningStateSlow(10, state, path, check_move);
  CPPUNIT_ASSERT_EQUAL(true, win);

  const CheckHashTable& table = checker.getTable(BLACK);
  const CheckHashRecord *record = table.find(state.getHash());
  ProofTreeDepth depth_analyzer;
  CPPUNIT_ASSERT_EQUAL(1u, depth_analyzer.depth(record, true));
}

void ProofTreeDepthTest::testThree()
{
  SimpleState sstate=CsaString(
    "P1 *  *  *  *  *  *  *  *  * \n"
    "P2 *  *  *  *  *  *  * -OU * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState state(sstate);
  DualCheckMateSearcher<HashEffectState> checker(100, false);
  const PathEncoding path(BLACK);
  Move check_move;
  const bool win = checker.isWinningStateSlow(50, state, path, check_move);
  CPPUNIT_ASSERT_EQUAL(true, win);

  const CheckHashTable& table = checker.getTable(BLACK);
  const CheckHashRecord *record = table.find(state.getHash());
  ProofTreeDepth depth_analyzer;
  CPPUNIT_ASSERT_EQUAL(3u, depth_analyzer.depth(record, true));
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
