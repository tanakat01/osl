/* oracleProverTest.cc
 */
#include "osl/checkmate/oracleProver.h"
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/record/csaString.h"
#include "osl/hashEffectState.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class OracleProverTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(OracleProverTest);
  CPPUNIT_TEST(testDistance);
  CPPUNIT_TEST(testNoCheck);
  CPPUNIT_TEST(testCheck);
  CPPUNIT_TEST(testCheckAfterAttack);
  CPPUNIT_TEST(testPawnCheckMate);
  CPPUNIT_TEST(testPawnCheckMateLose);
  CPPUNIT_TEST(testAdjustMove);
  CPPUNIT_TEST(testInvalidDefense);
  CPPUNIT_TEST(testInvalidDefenseLose);
  CPPUNIT_TEST_SUITE_END();
public:
  void testInvalidDefense();
  void testInvalidDefenseLose();
  void testDistance();
  void testAdjustMove();
  void testNoCheck();
  void testCheck();
  void testPawnCheckMate();
  void testPawnCheckMateLose();
  void testCheckAfterAttack();
};
CPPUNIT_TEST_SUITE_REGISTRATION(OracleProverTest);

using namespace osl;
using namespace osl::checkmate;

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
  DualCheckMateSearcher<HashEffectState> checker;
  Move checkMove;
  const bool checkmate = checker.isWinningState<BLACK>(10, hState, checkMove);
  CPPUNIT_ASSERT_EQUAL(true, checkmate);
  const Move m23KE = newDrop(newPosition(2,3),KNIGHT,BLACK);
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
  CheckHashTable& table = checker.getTableBlack();
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleAttack oracle(record);

  const bool result2 = prover.proofWinSlow(hState2, oracle, checkMove);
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

  const bool result3 = prover.proofWinSlow(hState3, oracle, checkMove);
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

  const bool result4 = prover.proofWinSlow(hState4, oracle, checkMove);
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
  DualCheckMateSearcher<HashEffectState> checker;
  const Move lastMove = newDrop(newPosition(2,3),KNIGHT,BLACK);
  const bool checkmate = checker.isLosingState<WHITE>(10, hState, lastMove);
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
  CheckHashTable& table = checker.getTableBlack();
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleDefense oracle(record);

  const bool result2 = prover.proofLoseSlow(hState2, oracle, lastMove);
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

  const bool result3 = prover.proofLoseSlow(hState3, oracle, lastMove);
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

  const bool result4 = prover.proofLoseSlow(hState4, oracle, lastMove);
  CPPUNIT_ASSERT_EQUAL(false, result4);
}

static SimpleState state=CsaString(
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
    "-\n").getInitialState();
static HashEffectState hState((NumEffectState(state)));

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
  DualCheckMateSearcher<HashEffectState> checker;
  Move checkMove = MOVE_INVALID;
  const int distance = 3;
  const bool win = checker.isWinningState<BLACK>
    (10, hState, checkMove, distance);
  CPPUNIT_ASSERT_EQUAL(true, win);
  CPPUNIT_ASSERT_EQUAL(newDrop(newPosition(2,2),GOLD,BLACK), checkMove);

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

  CheckHashTable& table = checker.getTableBlack();
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleAttack oracle(record);

  Move checkMateMove2 = MOVE_INVALID;
  const int distanceSimilar = 30;
  const bool result = prover.proofWinSlow(hStateSimilar, oracle, checkMateMove2,
				      distanceSimilar);
  CPPUNIT_ASSERT_EQUAL(checkMove, checkMateMove2);
  CPPUNIT_ASSERT_EQUAL(true, result);

  const CheckHashRecord *recordSimilar = table.find(hStateSimilar.getHash());
  CPPUNIT_ASSERT_EQUAL(distance+1, static_cast<int>(record->distance));
  CPPUNIT_ASSERT_EQUAL(distanceSimilar+1, static_cast<int>(recordSimilar->distance));
}

void OracleProverTest::testAdjustMove()
{
  const Move m1 = 
    newMove(newPosition(8,9),newPosition(7,9),KING,PTYPE_EMPTY,false,BLACK);
  Move m2 = m1;
  setCapturePtype(m2, PAWN);
  CPPUNIT_ASSERT(m1 != m2);
  CPPUNIT_ASSERT_EQUAL(getFrom(m1), getFrom(m2));
  CPPUNIT_ASSERT_EQUAL(getTo(m1), getTo(m2));
  CPPUNIT_ASSERT_EQUAL(getPtype(m1), getPtype(m2));
  CPPUNIT_ASSERT_EQUAL(getPromoteMask(m1), getPromoteMask(m2));
  CPPUNIT_ASSERT_EQUAL(getPlayer(m1), getPlayer(m2));

  setCapturePtype(m2, ROOK);
  CPPUNIT_ASSERT(m1 != m2);
  CPPUNIT_ASSERT_EQUAL(getFrom(m1), getFrom(m2));
  CPPUNIT_ASSERT_EQUAL(getTo(m1), getTo(m2));
  CPPUNIT_ASSERT_EQUAL(getPtype(m1), getPtype(m2));
  CPPUNIT_ASSERT_EQUAL(getPromoteMask(m1), getPromoteMask(m2));
  CPPUNIT_ASSERT_EQUAL(getPlayer(m1), getPlayer(m2));

  setCapturePtype(m2, PPAWN);
  CPPUNIT_ASSERT(m1 != m2);
  CPPUNIT_ASSERT_EQUAL(getFrom(m1), getFrom(m2));
  CPPUNIT_ASSERT_EQUAL(getTo(m1), getTo(m2));
  CPPUNIT_ASSERT_EQUAL(getPtype(m1), getPtype(m2));
  CPPUNIT_ASSERT_EQUAL(getPromoteMask(m1), getPromoteMask(m2));
  CPPUNIT_ASSERT_EQUAL(getPlayer(m1), getPlayer(m2));

  setCapturePtype(m2, PTYPE_EMPTY);
  CPPUNIT_ASSERT(m1 == m2);
  CPPUNIT_ASSERT_EQUAL(getFrom(m1), getFrom(m2));
  CPPUNIT_ASSERT_EQUAL(getTo(m1), getTo(m2));
  CPPUNIT_ASSERT_EQUAL(getPtype(m1), getPtype(m2));
  CPPUNIT_ASSERT_EQUAL(getPromoteMask(m1), getPromoteMask(m2));
  CPPUNIT_ASSERT_EQUAL(getPlayer(m1), getPlayer(m2));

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

  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  Move checkMateMove = MOVE_INVALID;
  const bool win = checker.isWinningState<BLACK>(500, hState, checkMateMove);
  CPPUNIT_ASSERT(win);
  CPPUNIT_ASSERT(checkMateMove != MOVE_INVALID);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  ProofOracleAttack oracle(record);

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

  Move checkMateMove2 = MOVE_INVALID;
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const bool result = prover.proofWinSlow(hState2, oracle, checkMateMove2);
  CPPUNIT_ASSERT_EQUAL(true, result);
  CPPUNIT_ASSERT_EQUAL(getFrom(checkMateMove), getFrom(checkMateMove2));
  CPPUNIT_ASSERT_EQUAL(getTo(checkMateMove), getTo(checkMateMove2));
  CPPUNIT_ASSERT_EQUAL(getPtype(checkMateMove), getPtype(checkMateMove2));
}

void OracleProverTest::testNoCheck()
{
#if 0
  CheckHashTable table(WHITE);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  ProofOracleAttack oracle;
  Move bestMove = MOVE_INVALID;
  /** oracle なしで呼んではいけない */
  CPPUNIT_ASSERT_EQUAL(false, prover.proofWinSlow(hState, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(MOVE_INVALID, bestMove);
#endif
}

void OracleProverTest::testCheck()
{
  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableWhite();
  Move checkMateMove = MOVE_INVALID;
  const bool win = checker.isWinningState<WHITE>(500, hState, checkMateMove);
  CPPUNIT_ASSERT(win);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT(record);
  ProofOracleAttack oracle(record);

  // 詰む局面は詰む
  Move bestMove = MOVE_INVALID;
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  const bool result = prover.proofWinSlow(hState, oracle, bestMove);
  CPPUNIT_ASSERT_EQUAL(true, result);
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 類似局面も詰む
  bestMove = MOVE_INVALID;
  hState.doMove(newDrop(newPosition(3,7),PAWN,WHITE));
  hState.doMove(newDrop(newPosition(8,2),PAWN,BLACK));
  CPPUNIT_ASSERT_EQUAL(true, prover.proofWinSlow(hState, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 駒が足りないと詰まない
  {
    HashEffectState h2 = hState;
    h2.doMove(newDrop(newPosition(3,8),GOLD,WHITE));
    h2.doMove(newDrop(newPosition(4,3),PAWN,BLACK));
    CPPUNIT_ASSERT_EQUAL(false, prover.proofWinSlow(h2, oracle, bestMove));
  }
  
  // 玉が動いても詰まない
  {
    HashEffectState h2 = hState;
    h2.doMove(newDrop(newPosition(9,3),PAWN,WHITE));
    h2.doMove(newMove(newPosition(8,9),newPosition(7,9),KING,PTYPE_EMPTY,false,BLACK));
    CPPUNIT_ASSERT_EQUAL(false, prover.proofWinSlow(h2, oracle, bestMove));
  }
}

void OracleProverTest::testPawnCheckMate()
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

  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableWhite();
  Move checkMateMove = MOVE_INVALID;
  const bool win = checker.isWinningState<WHITE>(500, hState, checkMateMove);
  CPPUNIT_ASSERT(win);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleAttack oracle(record);

  // 詰む局面は詰む 0088FU, 0098KY
  Move bestMove = MOVE_INVALID;
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  CPPUNIT_ASSERT_EQUAL(true, prover.proofWinSlow(hState, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 類似局面も詰む
  bestMove = MOVE_INVALID;
  hState.doMove(newDrop(newPosition(3,7),PAWN,WHITE));
  hState.doMove(newDrop(newPosition(4,3),PAWN,BLACK));
  CPPUNIT_ASSERT_EQUAL(true, prover.proofWinSlow(hState, oracle, bestMove));
  CPPUNIT_ASSERT_EQUAL(bestMove, record->bestMove->move);

  // 同じ手順では打歩詰になる
  bestMove = MOVE_INVALID;
  hState.doMove(newDrop(newPosition(7,3),PAWN,WHITE));
  hState.doMove(newDrop(newPosition(9,9),PAWN,BLACK));
  CPPUNIT_ASSERT_EQUAL(false, prover.proofWinSlow(hState, oracle, bestMove));
}

void OracleProverTest::testPawnCheckMateLose()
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
  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableBlack();
  const Move lastMove = newDrop(newPosition(2,3), PAWN, BLACK);
  const bool win = checker.isLosingState<WHITE>(500, hState);
  CPPUNIT_ASSERT(win);

  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleDefense oracle(record);
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  CPPUNIT_ASSERT_EQUAL(true, prover.proofLoseSlow(hState, oracle, lastMove));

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
  CPPUNIT_ASSERT_EQUAL(false, prover.proofLoseSlow(hStateNoEscape, oracle, lastMove));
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

  DualCheckMateSearcher<HashEffectState> checker;
  CheckHashTable& table = checker.getTableWhite();
  const bool lose = checker.isLosingState<BLACK>(500, hState);
  CPPUNIT_ASSERT(lose);
  const CheckHashRecord *record = table.find(hState.getHash());
  ProofOracleDefense oracle(record);

  // 詰む局面は詰む
  OracleProver<HashEffectState,CheckHashTable> prover(table);
  CPPUNIT_ASSERT_EQUAL(true, prover.proofLoseSlow(hState, oracle));

  // 類似局面も詰む
  hState.doMove(newDrop(newPosition(4,3),PAWN,BLACK));
  hState.doMove(newDrop(newPosition(3,7),PAWN,WHITE));
  CPPUNIT_ASSERT_EQUAL(true, prover.proofLoseSlow(hState, oracle));
  CPPUNIT_ASSERT_EQUAL(true, checker.isLosingState<BLACK>(1, hState));

  // 玉が動くと同じ手順では詰まない
  {
    HashEffectState h2 = hState;
    h2.doMove(newMove(newPosition(8,9),newPosition(7,9),KING,PTYPE_EMPTY,false,BLACK));
    h2.doMove(newDrop(newPosition(9,3),PAWN,WHITE));
    CPPUNIT_ASSERT_EQUAL(false, prover.proofLoseSlow(h2, oracle));
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
