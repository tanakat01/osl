/* oracleProverTest.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#include "osl/checkmate/checkmateRecorder.h"
#include "osl/record/csaString.h"
#include "osl/state/hashEffectState.h"
#include "osl/apply_move/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <fstream>
using namespace osl;
using namespace osl::checkmate;

class OracleProverTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(OracleProverTest);
  CPPUNIT_TEST(testCheckLong);
  CPPUNIT_TEST(testDistance);
  CPPUNIT_TEST(testNoCheck);
  CPPUNIT_TEST(testCheck);
  CPPUNIT_TEST(testCheckAfterAttack);
  CPPUNIT_TEST(testPawnCheckmate);
  CPPUNIT_TEST(testPawnCheckmateLose);
  CPPUNIT_TEST(testAdjustMove);
  CPPUNIT_TEST(testInvalidDefense);
  CPPUNIT_TEST(testInvalidDefenseLose);
  CPPUNIT_TEST_SUITE_END();
private:
  /**
   * global変数で初期化するのはまずい．
   */
  SimpleState state;
  HashEffectState hState;
public:
  OracleProverTest();
  void testCheckLong();
  void testInvalidDefense();
  void testInvalidDefenseLose();
  void testDistance();
  void testAdjustMove();
  void testNoCheck();
  void testCheck();
  void testPawnCheckmate();
  void testPawnCheckmateLose();
  void testCheckAfterAttack();
};
CPPUNIT_TEST_SUITE_REGISTRATION(OracleProverTest);

extern bool isShortTest;

OracleProverTest::OracleProverTest()
  :state(CsaString(
    "P1+NY+TO *  *  *  * -OU-KE-KY\n"
    "P2+FU *  *  *  * -GI-KI *  *\n"
    "P3 * +RY *  * +UM * -KI-FU-FU\n"
    "P4 *  * +FU-FU *  *  *  *  *\n"
    "P5 *  * -KE * +FU *  * +FU *\n"
    "P6-KE *  * +FU+GI-FU *  * +FU\n"
    "P7 *  * -UM *  *  *  *  *  *\n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU * -GI *  *  *  * -NG\n"
    "P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
    "P-00KI00KY00FU00FU\n"
    "P-00AL\n"
    "-\n").getInitialState()),
   hState(NumEffectState(state)){}

const size_t limit = 400000;
static bool isCheckmate(const char *org, const char *similar)
{
  SimpleState state=CsaString(org).getInitialState();
  HashEffectState hState(state);

  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(! isShortTest);
  CheckHashTable& table = checker.getTable(state.getTurn());
  Move checkMove;
  PathEncoding path(state.getTurn());
  unsigned short oracle_age = 0;
  const bool win = checker.isWinningStateSlow(limit, hState, path, checkMove,
					      oracle_age);
  CPPUNIT_ASSERT(win);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT(record->proofDisproof().isCheckmateSuccess());

  SimpleState state2=CsaString(similar).getInitialState();
  HashEffectState hState2(state2);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  Move bestMove;
  const bool result = prover.proofWin(hState2, path, record, bestMove);
  if (! result)
  {
    CheckTableAnalyzer analyzer(table.getTwinTable());
    std::ofstream os("oracleProverTest.log");
    analyzer.showProofTree(record,hState.getHash(),path,true,os);

    CheckmateRecorder::DepthTracer::maxVerboseLogDepth = 20;
    prover.proofWin(hState2, path, record, bestMove);
    CheckmateRecorder::DepthTracer::maxVerboseLogDepth = 1;
  }

  return result;
}

void OracleProverTest::testCheckLong()
{
  CPPUNIT_ASSERT(! isCheckmate(
		   "P1 *  *  *  *  *  *  * -KE-OU\n"
		   "P2 *  *  *  *  *  *  * -KA-KY\n"
		   "P3 *  *  *  *  *  *  *  *  * \n"
		   "P4 *  *  *  *  *  *  *  *  * \n"
		   "P5 *  *  *  *  *  *  *  *  * \n"
		   "P6 *  *  *  *  *  *  *  *  * \n"
		   "P7 *  *  *  *  *  *  *  *  * \n"
		   "P8 *  *  *  *  *  *  *  *  * \n"
		   "P9 *  * +OU *  *  *  *  *  * \n"
		   "P+00KE\n"
		   "P-00AL\n"
		   "+\n",
		   "P1 *  *  *  *  *  *  * -KE-OU\n"
		   "P2 *  *  *  *  *  *  * -FU-KY\n"
		   "P3 *  *  *  *  *  *  *  *  * \n"
		   "P4 *  *  *  *  *  *  *  *  * \n"
		   "P5 *  *  *  *  *  *  *  *  * \n"
		   "P6 *  *  *  *  *  *  *  *  * \n"
		   "P7 *  *  *  *  *  *  *  *  * \n"
		   "P8 *  *  *  *  *  *  *  *  * \n"
		   "P9 *  * +OU *  *  *  *  *  * \n"
		   "P+00KE\n"
		   "P-00AL\n"
		   "+\n"));
  CPPUNIT_ASSERT(isCheckmate(
		   "P1-KY-KE+GI *  *  *  *  * -KY\n"
		   "P2-OU-KE-GI * -KI *  *  *  * \n"
		   "P3 * -FU *  *  *  * +TO * -FU\n"
		   "P4+FU * -FU-GI *  *  *  *  * \n"
		   "P5 *  *  *  *  *  * -KA *  * \n"
		   "P6 *  * +FU+FU-FU *  *  *  * \n"
		   "P7+KE+FU+KA+KI *  *  *  * +FU\n"
		   "P8 *  * +OU *  * +KI *  *  * \n"
		   "P9+KY *  *  * +FU *  * +KE+KY\n"
		   "P+00FU00FU00FU00FU00FU00GI00HI\n"
		   "P-00FU00FU00KI00HI\n"
		   "+\n",
		   "P1-KY-KE+GI *  *  *  *  * -KY\n"
		   "P2-OU-KE-GI * -KI *  *  *  * \n"
		   "P3 * -FU *  *  *  * +TO * -FU\n"
		   "P4+FU * -FU-GI *  *  *  *  * \n"
		   "P5 *  *  *  *  *  * -KA *  * \n"
		   "P6 *  * +FU+FU-FU *  *  *  * \n"
		   "P7+KE+FU+KA+KI *  *  *  * +FU\n"
		   "P8 *  * +OU * +FU+KI *  *  * \n"
		   "P9+KY *  *  *  *  *  * +KE+KY\n"
		   "P+00FU00FU00FU00FU00FU00GI00HI\n"
		   "P-00FU00FU00KI00HI\n"
		   "+\n"));
  CPPUNIT_ASSERT(isCheckmate(
		   "P1 *  *  *  * -KI *  *  * -KY\n"
		   "P2 * +NG+TO *  * -KI-OU *  * \n"
		   "P3 *  *  * -FU-FU-FU-KE+FU-FU\n"
		   "P4-FU *  *  * -KE * -KY-GI * \n"
		   "P5 *  *  * +UM *  *  *  *  * \n"
		   "P6+FU *  *  * +HI *  *  *  * \n"
		   "P7 * +FU * +FU+FU+FU+FU * +FU\n"
		   "P8 *  *  *  *  * +OU *  *  * \n"
		   "P9+KY+KE-TO *  * +KI * +GI+KY\n"
		   "P-00FU00FU00FU00KE00GI00KI00KA\n"
		   "P+00HI\n"
		   "-\n",
		   "P1 *  *  *  * -KI *  *  * -KY\n"
		   "P2 * +NG+TO *  * -KI-OU *  * \n"
		   "P3 *  *  * -FU-FU-FU-KE+FU-FU\n"
		   "P4-FU *  *  * -KE * -KY-GI * \n"
		   "P5 *  *  * +UM *  *  *  *  * \n"
		   "P6+FU *  *  * +HI *  *  *  * \n"
		   "P7 * +FU * +FU+FU+FU+FU * +FU\n"
		   "P8+KY *  *  *  * +OU *  *  * \n"
		   "P9 * +KE-TO *  * +KI * +GI+KY\n"
		   "P-00FU00FU00FU00KE00GI00KI00KA\n"
		   "P+00HI\n"
		   "-\n"));
  CPPUNIT_ASSERT(isCheckmate(
		   "P1 *  *  * -KI *  *  *  * -KY\n"
		   "P2 * +KI-GI *  *  *  *  *  * \n"
		   "P3+GI-FU-FU *  *  *  *  * -FU\n"
		   "P4-FU * -KE *  * -FU-FU-FU * \n"
		   "P5 *  * +KA *  *  *  *  *  * \n"
		   "P6 *  *  *  * -FU *  *  *  * \n"
		   "P7 * +FU+KE+FU * +KA-OU * +FU\n"
		   "P8 *  * +OU+GI-NG *  *  *  * \n"
		   "P9 *  * +KI *  * +KY *  * +KY\n"
		   "P-00FU00FU00FU00FU00FU00FU00KE00KI00KY00HI\n"
		   "P+00FU00KE00HI\n"
		   "+\n",
		   "P1 *  *  * -KI *  *  *  * -KY\n"
		   "P2 * +KI-GI *  *  *  *  *  * \n"
		   "P3+GI-FU-FU *  *  *  *  * -FU\n"
		   "P4-FU * -KE *  * -FU-FU-FU * \n"
		   "P5 *  * +KA *  *  *  *  *  * \n"
		   "P6 *  *  *  * -FU *  *  *  * \n"
		   "P7+FU * +KE+FU * +KA-OU * +FU\n"
		   "P8 *  * +OU+GI-NG *  *  *  * \n"
		   "P9 *  * +KI *  * +KY *  * +KY\n"
		   "P-00FU00FU00FU00FU00FU00FU00KE00KI00KY00HI\n"
		   "P+00FU00KE00HI\n"
		   "+\n"));
  CPPUNIT_ASSERT(isCheckmate(
		   "P1-KY *  * +TO-KI-OU *  *  * \n"
		   "P2 *  * +RY-GI *  * -KI *  * \n"
		   "P3-FU * -FU-FU *  *  * -GI-FU\n"
		   "P4 *  *  *  * -KE-FU *  *  * \n"
		   "P5 *  *  *  *  * -KE-FU *  * \n"
		   "P6 * +FU+FU *  *  *  *  * +FU\n"
		   "P7+FU+OU * +FU * +FU+GI *  * \n"
		   "P8 *  *  *  * -RY *  *  *  * \n"
		   "P9+KY+KE+KE *  *  * -UM * +KY\n"
		   "P+00FU00FU00FU00GI00KY00KA\n"
		   "P-00FU00FU00KI00KI\n"
		   "-\n",
		   "P1-KY *  * +TO-KI-OU *  *  * \n"
		   "P2 *  * +RY-GI * -KI *  *  * \n"
		   "P3-FU * -FU-FU *  *  * -GI-FU\n"
		   "P4 *  *  *  * -KE-FU *  *  * \n"
		   "P5 *  *  *  *  * -KE-FU *  * \n"
		   "P6 * +FU+FU *  *  *  *  * +FU\n"
		   "P7+FU+OU * +FU * +FU+GI *  * \n"
		   "P8 *  *  *  * -RY *  *  *  * \n"
		   "P9+KY+KE+KE *  *  * -UM * +KY\n"
		   "P+00FU00FU00FU00GI00KY00KA\n"
		   "P-00FU00FU00KI00KI\n"
		   "-\n"));
  CPPUNIT_ASSERT(isCheckmate(
		   "P1-KY * -OU-KI *  *  *  * -KY\n"
		   "P2 *  *  *  *  *  * -KI *  * \n"
		   "P3-FU-FU+NK * -FU-FU *  *  * \n"
		   "P4 *  *  *  *  * -HI *  * -FU\n"
		   "P5+FU+FU * -GI * -KE-KE *  * \n"
		   "P6+HI *  *  * +FU+KI * -FU+FU\n"
		   "P7 *  * -FU+FU+KA * +FU *  * \n"
		   "P8 *  * +KI *  *  *  * +FU * \n"
		   "P9+KY *  * +OU *  *  * +KE+KY\n"
		   "P-00FU00FU00FU00GI00GI\n"
		   "P+00FU00GI00KA\n"
		   "-\n",
		   "P1-KY * -OU-KI *  *  *  * -KY\n"
		   "P2 *  *  *  *  *  * -KI *  * \n"
		   "P3-FU-FU+NK * -FU-FU *  *  * \n"
		   "P4 *  *  *  *  * -HI *  * -FU\n"
		   "P5+FU+FU * -GI * -KE-KE *  * \n"
		   "P6+HI *  *  * +FU+KI * -FU+FU\n"
		   "P7 *  * -FU+FU+KA * +FU *  * \n"
		   "P8 *  * +KI *  *  *  * +FU * \n"
		   "P9+KY *  * +OU *  *  * +KE+KY\n"
		   "P-00FU00FU00FU00GI00GI\n"
		   "P+00FU00GI00KA\n"
		   "-\n"));

}

void OracleProverTest::testInvalidDefense()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  *  * -KA-KY\n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KE\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  Move checkMove;
  PathEncoding path(BLACK);
  unsigned short oracle_age = 0;
  const bool checkmate = checker.isWinningState<BLACK>
    (10, hState, path, checkMove, oracle_age);
  CPPUNIT_ASSERT_EQUAL(true, checkmate);
  const Move m23KE = Move(Position(2,3),KNIGHT,BLACK);
  CPPUNIT_ASSERT_EQUAL(m23KE, checkMove);

  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  * -FU-KA-KY\n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KE\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState2(state2);
  CheckHashTable& table = checker.getTable(BLACK);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleAttack<BLACK> oracle(record);

  const bool result2 = prover.proofWin(hState2, path, oracle, checkMove);
  CPPUNIT_ASSERT_EQUAL(true, result2);
  CPPUNIT_ASSERT_EQUAL(m23KE, checkMove);

  // さっきと違って -2223FU と取れるが無効. SafeMoveFilter が入れば解決?
  SimpleState state3=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  * -FU-FU-KY\n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  * +KA *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KE\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState3(state3);

  const bool result3 = prover.proofWin(hState3, path, oracle, checkMove);
  CPPUNIT_ASSERT_EQUAL(true, result3);
  CPPUNIT_ASSERT_EQUAL(m23KE, checkMove);

  SimpleState state4=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  * -FU-FU-KY\n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  * +HI *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KE\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState4(state4);

  const bool result4 = prover.proofWin(hState4, path, oracle, checkMove);
  CPPUNIT_ASSERT_EQUAL(false, result4);
}

void OracleProverTest::testInvalidDefenseLose()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  *  * -KA-KY\n"
    "P3 *  *  *  *  *  *  * +KE * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState(state);
  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  PathEncoding path(WHITE);
  const Move lastMove = Move(Position(2,3),KNIGHT,BLACK);
  unsigned short oracle_age = 0;
  const bool checkmate = checker.isLosingState<WHITE>
    (10, hState, path, oracle_age, lastMove);
  CPPUNIT_ASSERT_EQUAL(true, checkmate);

  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  * -FU-KA-KY\n"
    "P3 *  *  *  *  *  *  * +KE * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState2(state2);
  CheckHashTable& table = checker.getTable(BLACK);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleDefense<BLACK> oracle(record);

  const bool result2 = prover.proofLose(hState2, path, oracle, lastMove);
  CPPUNIT_ASSERT_EQUAL(true, result2);

  // さっきと違って -2223FU と取れるが無効. SafeMoveFilter が入れば解決?
  SimpleState state3=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  * -FU-FU-KY\n"
    "P3 *  *  *  *  *  *  * +KE * \n"
    "P4 *  *  *  *  * +KA *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState3(state3);

  const bool result3 = prover.proofLose(hState3, path, oracle, lastMove);
  CPPUNIT_ASSERT_EQUAL(true, result3);

  SimpleState state4=CsaString(
    "P1 *  *  *  *  *  *  * -KE-OU\n"
    "P2 *  *  *  *  *  * -FU-FU-KY\n"
    "P3 *  *  *  *  *  *  * +KE * \n"
    "P4 *  *  *  *  * +HI *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState4(state4);

  const bool result4 = prover.proofLose(hState4, path, oracle, lastMove);
  CPPUNIT_ASSERT_EQUAL(false, result4);
}

void OracleProverTest::testDistance()
{
  // bug 35
  SimpleState state=CsaString(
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
  HashEffectState hState(state);
  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  Move checkMove = Move::INVALID();
  const int distance = 3;
  const PathEncoding path(BLACK, distance);
  unsigned short oracle_age = 0;
  const bool win = checker.isWinningState<BLACK>(10, hState, path, checkMove,
						 oracle_age);
  CPPUNIT_ASSERT_EQUAL(true, win);
  CPPUNIT_ASSERT_EQUAL(Move(Position(2,2),GOLD,BLACK), checkMove);

  SimpleState stateSimilar=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  * -FU+FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hStateSimilar(stateSimilar);

  CheckHashTable& table = checker.getTable(BLACK);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleAttack<BLACK> oracle(record);

  Move checkmateMove2 = Move::INVALID();
  const int distanceSimilar = 30;
  const PathEncoding pathSimilar(BLACK, distanceSimilar);
  const bool result = prover.proofWin(hStateSimilar, pathSimilar,
				      oracle, checkmateMove2);
  CPPUNIT_ASSERT_EQUAL(checkMove, checkmateMove2);
  CPPUNIT_ASSERT_EQUAL(true, result);

  const CheckHashRecord *recordSimilar = table.find(hStateSimilar.getHash());
  CPPUNIT_ASSERT_EQUAL(distance, static_cast<int>(record->distance));
  CPPUNIT_ASSERT_EQUAL(distanceSimilar, static_cast<int>(recordSimilar->distance));
}

void OracleProverTest::testAdjustMove()
{
  const Move m1 = 
    Move(Position(8,9),Position(7,9),KING,PTYPE_EMPTY,false,BLACK);
  Move m2 = m1;
  m2.setCapturePtype(PAWN);
  CPPUNIT_ASSERT(m1 != m2);
  CPPUNIT_ASSERT_EQUAL(m1.from(), m2.from());
  CPPUNIT_ASSERT_EQUAL(m1.to(), m2.to());
  CPPUNIT_ASSERT_EQUAL(m1.ptype(), m2.ptype());
  CPPUNIT_ASSERT_EQUAL(m1.promoteMask(), m2.promoteMask());
  CPPUNIT_ASSERT_EQUAL(m1.player(), m2.player());

  m2.setCapturePtype(ROOK);
  CPPUNIT_ASSERT(m1 != m2);
  CPPUNIT_ASSERT_EQUAL(m1.from(), m2.from());
  CPPUNIT_ASSERT_EQUAL(m1.to(), m2.to());
  CPPUNIT_ASSERT_EQUAL(m1.ptype(), m2.ptype());
  CPPUNIT_ASSERT_EQUAL(m1.promoteMask(), m2.promoteMask());
  CPPUNIT_ASSERT_EQUAL(m1.player(), m2.player());

  m2.setCapturePtype(PPAWN);
  CPPUNIT_ASSERT(m1 != m2);
  CPPUNIT_ASSERT_EQUAL(m1.from(), m2.from());
  CPPUNIT_ASSERT_EQUAL(m1.to(), m2.to());
  CPPUNIT_ASSERT_EQUAL(m1.ptype(), m2.ptype());
  CPPUNIT_ASSERT_EQUAL(m1.promoteMask(), m2.promoteMask());
  CPPUNIT_ASSERT_EQUAL(m1.player(), m2.player());

  m2.setCapturePtype(PTYPE_EMPTY);
  CPPUNIT_ASSERT(m1 == m2);
  CPPUNIT_ASSERT_EQUAL(m1.from(), m2.from());
  CPPUNIT_ASSERT_EQUAL(m1.to(), m2.to());
  CPPUNIT_ASSERT_EQUAL(m1.ptype(), m2.ptype());
  CPPUNIT_ASSERT_EQUAL(m1.promoteMask(), m2.promoteMask());
  CPPUNIT_ASSERT_EQUAL(m1.player(), m2.player());

  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  * +KE * +KE\n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);

  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  CheckHashTable& table = checker.getTable(BLACK);
  Move checkmateMove = Move::INVALID();
  PathEncoding path(BLACK);
  unsigned short oracle_age = 0;
  const bool win = checker.isWinningState<BLACK>
    (500, hState, path, checkmateMove, oracle_age);
  CPPUNIT_ASSERT(win);
  CPPUNIT_ASSERT(checkmateMove != Move::INVALID());
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  ProofOracleAttack<BLACK> oracle(record);

  // 取る駒が違っても詰む
  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * -KI * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  * +KE * +KE\n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState2(state2);

  Move checkmateMove2 = Move::INVALID();
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const bool result = prover.proofWin(hState2, path, oracle, checkmateMove2);
  CPPUNIT_ASSERT_EQUAL(true, result);
  CPPUNIT_ASSERT_EQUAL(checkmateMove.from(), checkmateMove2.from());
  CPPUNIT_ASSERT_EQUAL(checkmateMove.to(), checkmateMove2.to());
  CPPUNIT_ASSERT_EQUAL(checkmateMove.ptype(), checkmateMove2.ptype());
}

void OracleProverTest::testNoCheck()
{
#if 0
  CheckHashTable table(WHITE);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  ProofOracleAttack oracle;
  Move bestMove = Move::INVALID();
  /** oracle なしで呼んではいけない */
  CPPUNIT_ASSERT_EQUAL(false, prover.proofWin(hState, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(Move::INVALID(), bestMove);
#endif
}



void OracleProverTest::testCheck()
{
  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  CheckHashTable& table = checker.getTable(WHITE);
  Move checkmateMove = Move::INVALID();
  const PathEncoding path(hState.getTurn());
  unsigned short oracle_age = 0;
  const bool win = checker.isWinningState<WHITE>
    (500, hState, path, checkmateMove, oracle_age);
  CPPUNIT_ASSERT(win);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  ProofOracleAttack<WHITE> oracle(record);

  // 詰む局面は詰む
  Move bestMove = Move::INVALID();
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const bool result = prover.proofWin(hState, path, oracle, bestMove);
  CPPUNIT_ASSERT_EQUAL(true, result);
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 類似局面も詰む
  bestMove = Move::INVALID();
  ApplyMoveOfTurn::doMove(hState, Move(Position(3,7),PAWN,WHITE));
  ApplyMoveOfTurn::doMove(hState, Move(Position(8,2),PAWN,BLACK));
  CPPUNIT_ASSERT_EQUAL(true, prover.proofWin(hState, path, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 駒が足りないと詰まない
  {
    HashEffectState h2 = hState;
    ApplyMoveOfTurn::doMove(h2, Move(Position(3,8),GOLD,WHITE));
    ApplyMoveOfTurn::doMove(h2, Move(Position(4,3),PAWN,BLACK));
    CPPUNIT_ASSERT_EQUAL(false, prover.proofWin(h2, path, oracle, bestMove));
  }
  
  // 玉が動いても詰まない
  {
    HashEffectState h2 = hState;
    ApplyMoveOfTurn::doMove(h2, Move(Position(9,3),PAWN,WHITE));
    ApplyMoveOfTurn::doMove(h2, Move(Position(8,9),Position(7,9),KING,PTYPE_EMPTY,false,BLACK));
    CPPUNIT_ASSERT_EQUAL(false, prover.proofWin(h2, path, oracle, bestMove));
  }
}

void OracleProverTest::testPawnCheckmate()
{
  SimpleState state=CsaString(
    "P1+NY+TO *  *  *  * -OU-KE-KY\n"
    "P2 *  *  *  *  * -GI-KI *  *\n"
    "P3 * +RY *  * +UM * -KI-FU-FU\n"
    "P4 *  * -KE-FU *  *  *  *  *\n"
    "P5 *  *  *  * +FU *  * +FU *\n"
    "P6 * -KE * +FU+GI-FU *  * +FU\n"
    "P7 * +FU-UM *  *  *  *  *  *\n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU+FU * -GI *  *  * -NG\n"
    "P+00KI00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
    "P-00KY00FU00FU\n"
    "P+00AL\n"
    "-\n").getInitialState();
  HashEffectState hState((NumEffectState(state)));

  const PathEncoding path(WHITE);
  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  CheckHashTable& table = checker.getTable(WHITE);
  Move checkmateMove = Move::INVALID();
  unsigned short oracle_age = 0;
  const bool win = checker.isWinningState<WHITE>
    (500, hState, path, checkmateMove, oracle_age);
  CPPUNIT_ASSERT(win);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleAttack<WHITE> oracle(record);

  // 詰む局面は詰む 0088FU, 0098KY
  Move bestMove = Move::INVALID();
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  CPPUNIT_ASSERT_EQUAL(true, prover.proofWin(hState, path, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 類似局面も詰む
  bestMove = Move::INVALID();
  ApplyMoveOfTurn::doMove(hState, Move(Position(3,7),PAWN,WHITE));
  ApplyMoveOfTurn::doMove(hState, Move(Position(4,3),PAWN,BLACK));
  CPPUNIT_ASSERT_EQUAL(true, prover.proofWin(hState, path, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 同じ手順では打歩詰になる
  bestMove = Move::INVALID();
  ApplyMoveOfTurn::doMove(hState, Move(Position(7,3),PAWN,WHITE));
  ApplyMoveOfTurn::doMove(hState, Move(Position(9,9),PAWN,BLACK));
  CPPUNIT_ASSERT_EQUAL(false, prover.proofWin(hState, path, oracle, bestMove));
}

void OracleProverTest::testPawnCheckmateLose()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -KE * \n"
    "P2 *  *  *  *  *  *  * -OU * \n"
    "P3 *  *  *  *  *  *  * +FU-FU\n"
    "P4 *  *  *  *  *  * +RY *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState(state);
  const PathEncoding path(WHITE);
  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  CheckHashTable& table = checker.getTable(BLACK);
  const Move lastMove = Move(Position(2,3), PAWN, BLACK);
  unsigned short oracle_age = 0;
  const bool win = checker.isLosingState<WHITE>(500, hState, path, oracle_age);
  CPPUNIT_ASSERT(win);

  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleDefense<BLACK> oracle(record);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  CPPUNIT_ASSERT_EQUAL(true, prover.proofLose(hState, path, oracle, lastMove));

  // 今度は逃げられないので打歩詰 (bug 33)
  SimpleState stateNoEscape=CsaString(
    "P1 *  *  *  *  *  *  * -KE-KY\n"
    "P2 *  *  *  *  *  *  * -OU-KE\n"
    "P3 *  *  *  *  *  *  * +FU-FU\n"
    "P4 *  *  *  *  *  * +RY *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hStateNoEscape(stateNoEscape);
  CPPUNIT_ASSERT_EQUAL(false, prover.proofLose(hStateNoEscape, path, oracle, lastMove));
}

void OracleProverTest::testCheckAfterAttack()
{
  SimpleState state=CsaString(
    "P1+NY+TO *  *  *  * -OU-KE-KY\n"
    "P2+FU *  *  *  * -GI-KI *  *\n"
    "P3 * +RY *  * +UM * -KI-FU-FU\n"
    "P4 *  * +FU-FU *  *  *  *  *\n"
    "P5 *  * -KE * +FU *  * +FU *\n"
    "P6-KE *  * +FU+GI-FU *  * +FU\n"
    "P7 *  * -UM *  *  *  *  *  *\n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9-KI+OU * -GI *  *  *  * -NG\n"
    "P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
    "P-00KY00FU00FU\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState((NumEffectState(state)));
  const PathEncoding path(BLACK);

  DualCheckmateSearcher<HashEffectState> checker(limit);
  checker.setVerbose(!isShortTest);
  CheckHashTable& table = checker.getTable(WHITE);
  unsigned short oracle_age = 0;
  const bool lose = checker.isLosingState<BLACK>(500, hState, path, oracle_age);
  CPPUNIT_ASSERT(lose);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleDefense<WHITE> oracle(record);

  // 詰む局面は詰む
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  CPPUNIT_ASSERT_EQUAL(true, prover.proofLose(hState, path, oracle));

  // 類似局面も詰む
  ApplyMoveOfTurn::doMove(hState, Move(Position(4,3),PAWN,BLACK));
  ApplyMoveOfTurn::doMove(hState, Move(Position(3,7),PAWN,WHITE));
  CPPUNIT_ASSERT_EQUAL(true, prover.proofLose(hState, path, oracle));
  CPPUNIT_ASSERT_EQUAL(true, 
		       checker.isLosingState<BLACK>(1, hState, path, oracle_age));

  // 玉が動くと同じ手順では詰まない
  {
    HashEffectState h2 = hState;
    ApplyMoveOfTurn::doMove(h2, Move(Position(8,9),Position(7,9),KING,PTYPE_EMPTY,false,BLACK));
    ApplyMoveOfTurn::doMove(h2, Move(Position(9,9),Position(8,9),GOLD,PTYPE_EMPTY,false,WHITE));
    CPPUNIT_ASSERT_EQUAL(false, prover.proofLose(h2, path ,oracle));
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
