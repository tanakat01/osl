/* oracleDisproverTest.cc
 */
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class OracleDisproverTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(OracleDisproverTest);
  CPPUNIT_TEST(testDistance);
  CPPUNIT_TEST(testNoCheck);
  CPPUNIT_TEST(testCheck);
  CPPUNIT_TEST(testPawnCheckMate);
  CPPUNIT_TEST(testPawnCheckMateLose);
  CPPUNIT_TEST(testAdjustMove);
  CPPUNIT_TEST_SUITE_END();
public:
  void testDistance();
  void testAdjustMove();
  void testNoCheck();
  void testCheck();
  void testPawnCheckMate();
  void testPawnCheckMateLose();
};
CPPUNIT_TEST_SUITE_REGISTRATION(OracleDisproverTest);

using namespace osl;
using namespace osl::checkmate;

void OracleDisproverTest::testDistance()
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
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);
  DualCheckMateSearcher<HashEffectState> checker;
  Move checkMove = MOVE_INVALID;
  const int distance = 3;
  const bool win = checker.isWinningState<BLACK>
    (10, hState, checkMove, distance);
  CPPUNIT_ASSERT_EQUAL(false, win);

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
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hStateSimilar(stateSimilar);

  CheckHashTable& table = checker.getTableBlack();
  OracleDisprover<HashEffectState,CheckHashTable> disprover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  DisproofOracleAttack oracle(record);

  const int distanceSimilar = 30;
  const bool result = 
    disprover.proofNoCheckmateSlow(hStateSimilar, oracle, distanceSimilar);
#if 0
  const CheckHashRecord *recordSimiler = table.find(hStateSimilar.getHash());
  recordSimiler->dump();
#endif
  CPPUNIT_ASSERT_EQUAL(true, result);

  const CheckHashRecord *recordSimilar = table.find(hStateSimilar.getHash());
  CPPUNIT_ASSERT_EQUAL(distance+1, static_cast<int>(record->distance));
  CPPUNIT_ASSERT_EQUAL(distanceSimilar+1, static_cast<int>(recordSimilar->distance));
}

void OracleDisproverTest::testAdjustMove()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +NK * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState(state);

  const Move lastMove = newMove(newPosition(3,4), newPosition(2,2),
				PKNIGHT, PTYPE_EMPTY, true, BLACK);
  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  const bool lose = checker.isLosingState<WHITE>(500, hState, lastMove);
  CPPUNIT_ASSERT(! lose);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  DisproofOracleDefense oracle(record);

  // 取る駒が違っても詰まない
  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +KI * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState2(state2);

  OracleDisprover<HashEffectState,CheckHashTable> disprover(table);
  Move escapeMove;
  const bool result = 
    disprover.proofEscapeSlow(hState2, oracle, escapeMove, lastMove);
  CPPUNIT_ASSERT_EQUAL(true, result);
  CPPUNIT_ASSERT_EQUAL(newPosition(2,1), getFrom(escapeMove));
  CPPUNIT_ASSERT_EQUAL(newPosition(2,2), getTo(escapeMove));
  CPPUNIT_ASSERT_EQUAL(GOLD, getCapturePtype(escapeMove));
}

void OracleDisproverTest::testCheck()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +NK * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState(state);

  const Move lastMove = newMove(newPosition(3,4), newPosition(2,2),
				PKNIGHT, PTYPE_EMPTY, true, BLACK);
  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  const bool lose = checker.isLosingState<WHITE>(500, hState, lastMove);
  CPPUNIT_ASSERT(! lose);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  DisproofOracleDefense oracle(record);

  // 取る駒が違っても詰まない
  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +NK * \n"
    "P3 *  *  *  *  *  *  * +FU * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState2(state2);

  OracleDisprover<HashEffectState,CheckHashTable> disprover(table);
  Move escapeMove;
  const bool result = 
    disprover.proofEscapeSlow(hState2, oracle, escapeMove, lastMove);
  CPPUNIT_ASSERT_EQUAL(false, result);
}

void OracleDisproverTest::testNoCheck()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +NK * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState(state);

  const Move lastMove = newMove(newPosition(3,4), newPosition(2,2),
				PKNIGHT, PTYPE_EMPTY, true, BLACK);
  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  const bool lose = checker.isLosingState<WHITE>(500, hState, lastMove);
  CPPUNIT_ASSERT(! lose);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  DisproofOracleDefense oracle(record);

  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +KI * \n"
    "P3 *  *  *  *  * +FU *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState2(state2);

  OracleDisprover<HashEffectState,CheckHashTable> disprover(table);
  Move escapeMove;
  const bool result = 
    disprover.proofEscapeSlow(hState2, oracle, escapeMove, lastMove);
  CPPUNIT_ASSERT(result);
  CPPUNIT_ASSERT_EQUAL(getFrom(escapeMove), newPosition(2,1));
  CPPUNIT_ASSERT_EQUAL(getTo(escapeMove), newPosition(2,2));
}

void OracleDisproverTest::testPawnCheckMate()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  * -KY-OU-KY\n"
    "P2 *  *  *  *  *  * -KE * -KE \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  * +KE *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState(state);

  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  Move checkMove = MOVE_INVALID;
  const bool win = checker.isWinningState<BLACK>(500, hState, checkMove);
  CPPUNIT_ASSERT(! win);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(PawnCheckMate, record->proofDisProof);
  DisproofOracleAttack oracle(record);

  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  * -KY-OU-KY\n"
    "P2 *  *  *  *  *  * -KE * -KE \n"
    "P3 *  *  *  *  * +FU *  *  * \n"
    "P4 *  *  *  *  *  * +KE *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState2(state2);

  OracleDisprover<HashEffectState,CheckHashTable> disprover(table);
  const bool result = 
    disprover.proofNoCheckmateSlow(hState2, oracle);
  CPPUNIT_ASSERT(result);

  // 同じ手順では打歩詰にならない
  SimpleState state3=CsaString(
    "P1 *  *  *  *  *  *  * -OU-KY\n"
    "P2 *  *  *  *  *  * -KE * -KE \n"
    "P3 *  *  *  *  * +FU *  *  * \n"
    "P4 *  *  *  *  *  * +KE *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n").getInitialState();
  HashEffectState hState3(state3);

  const bool result3 = 
    disprover.proofNoCheckmateSlow(hState3, oracle);
  CPPUNIT_ASSERT(! result3);
}

void OracleDisproverTest::testPawnCheckMateLose()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  * -KY * -KY\n"
    "P2 *  *  *  *  *  * -KE-OU-KE \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  * +KE+KI * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState(state);

  const Move lastMove = newDrop(newPosition(3,4), PKNIGHT, BLACK);
  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  const bool lose = checker.isLosingState<WHITE>(500, hState, lastMove);
  CPPUNIT_ASSERT(! lose);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  DisproofOracleDefense oracle(record);

  SimpleState state2=CsaString(
    "P1 *  *  *  *  *  * -KY * -KY\n"
    "P2 *  *  *  *  *  * -KE-OU-KE \n"
    "P3 *  *  *  *  * +FU *  *  * \n"
    "P4 *  *  *  *  *  * +KE+KI * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState2(state2);

  OracleDisprover<HashEffectState,CheckHashTable> disprover(table);
  Move escapeMove;
  const bool result2 = 
    disprover.proofEscapeSlow(hState2, oracle, escapeMove, lastMove);
  CPPUNIT_ASSERT(result2);

  // 同じ手順では打歩詰にならない
  SimpleState state3=CsaString(
    "P1 *  *  *  *  *  *  *  * -KY\n"
    "P2 *  *  *  *  *  * -KE-OU-KE \n"
    "P3 *  *  *  *  * +FU *  *  * \n"
    "P4 *  *  *  *  *  * +KE+KI * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "-\n").getInitialState();
  HashEffectState hState3(state3);

  const bool result3 = 
    disprover.proofEscapeSlow(hState3, oracle, escapeMove, lastMove);
  CPPUNIT_ASSERT(! result3);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
