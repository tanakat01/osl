/* sameBoardList.t.cc
 */
#include "osl/checkmate/sameBoardList.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::checkmate;

struct SameBoardListTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(SameBoardListTest);
  CPPUNIT_TEST(testFindIneffectiveDropLoop);
  CPPUNIT_TEST(testAllocateBlack);
  CPPUNIT_TEST(testAllocateWhite);
  CPPUNIT_TEST_SUITE_END();

  void testFindIneffectiveDropLoop();
  void testAllocateBlack();
  void testAllocateWhite();
};
CPPUNIT_TEST_SUITE_REGISTRATION(SameBoardListTest);

void SameBoardListTest::testFindIneffectiveDropLoop()
{
  SameBoardList l;
  PieceStand empty, blackSilver;
  blackSilver.add(SILVER);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<BLACK>(blackSilver) == 0);
  PathEncoding path;
  size_t counter;
  CheckHashRecord *blackSilverRecord
    = l.allocate<BLACK>(blackSilver, path, counter);
  CPPUNIT_ASSERT(blackSilverRecord);

  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<BLACK>(blackSilver) == 0);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<BLACK>(empty) == 0);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<WHITE>(blackSilver) == 0);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<WHITE>(empty) == 0);

  blackSilverRecord->isVisited = true;

  CPPUNIT_ASSERT(blackSilverRecord
		 == (l.findIneffectiveDropLoop<BLACK>(empty)));
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<BLACK>(blackSilver) == 0);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<WHITE>(blackSilver) == 0);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<WHITE>(empty) == 0);

  blackSilverRecord->isVisited = false;
  CheckHashRecord *emptyRecord
    = l.allocate<BLACK>(empty, path, counter);
  emptyRecord->isVisited = true;
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<BLACK>(blackSilver) == 0);
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<BLACK>(empty) == 0);
  CPPUNIT_ASSERT(emptyRecord
		 == (l.findIneffectiveDropLoop<WHITE>(blackSilver)));
  CPPUNIT_ASSERT(l.findIneffectiveDropLoop<WHITE>(empty) == 0);
}

static const ProofDisproof normalPdp = makeProofDisproof(3,5);

/** 先手番 */
void SameBoardListTest::testAllocateBlack()
{
  SimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();
  HashEffectState hState(state);
  const PathEncoding pathBlack(BLACK);
  size_t counter = 0;
  SameBoardList table;
  CheckHashRecord *record 
    = table.allocate<BLACK>(hState.getHash().blackStand(), pathBlack, counter);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record->proofDisproof));
  CPPUNIT_ASSERT_EQUAL((size_t)1u, counter);

  record->proofDisproof = normalPdp;

  SimpleState state2=CsaString( // 先手の歩が1枚少ない
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();
  HashEffectState hState2(state2);
  CheckHashRecord *record2 
    = table.allocate<BLACK>(hState2.getHash().blackStand(), pathBlack, counter);
  CPPUNIT_ASSERT(record2);
  CPPUNIT_ASSERT(record2 != record);
  CPPUNIT_ASSERT_EQUAL((size_t)2u, counter);

  CPPUNIT_ASSERT_EQUAL(3u, getProof(record2->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record2->proofDisproof));

  SimpleState state3=CsaString( // 後手の歩が1枚少ない
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU\n"
"P-00AL\n"
"+\n").getInitialState();
  HashEffectState hState3(state3);
  CheckHashRecord *record3 
    = table.allocate<BLACK>(hState3.getHash().blackStand(), pathBlack, counter);
  CPPUNIT_ASSERT(record3);
  CPPUNIT_ASSERT(record3 != record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record3->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(5u, getDisproof(record3->proofDisproof));
  CPPUNIT_ASSERT_EQUAL((size_t)3u, counter);

  // propagate test

  record3->propagateCheckmate<BLACK>(Checkmate);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record3->proofDisproof);
  CPPUNIT_ASSERT(record2->proofDisproof != Checkmate);
  CPPUNIT_ASSERT(record->proofDisproof != Checkmate);
  
  record2->propagateCheckmate<BLACK>(Checkmate);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record2->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record->proofDisproof);

  record->proofDisproof = record2->proofDisproof = record3->proofDisproof
    = normalPdp;
  record->setFinalByDominance(0);
  record2->setFinalByDominance(0);
  record3->setFinalByDominance(0);
  
  record->propagateCheckmate<BLACK>(Checkmate);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record2->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record3->proofDisproof);

  record->proofDisproof = record2->proofDisproof = record3->proofDisproof
    = normalPdp;
  record->setFinalByDominance(0);
  record2->setFinalByDominance(0);
  record3->setFinalByDominance(0);

  record->propagateNoCheckmate<BLACK>(NoCheckmate);
  CPPUNIT_ASSERT_EQUAL(NoCheckmate, record->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(NoCheckmate, record2->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record3->proofDisproof);
}

/** 後手番 */
void SameBoardListTest::testAllocateWhite()
{
  SimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"-\n").getInitialState();
  HashEffectState hState((NumEffectState(state)));
  const PathEncoding pathWhite(WHITE);
  SameBoardList table;
  size_t counter = 0;
  CheckHashRecord *record 
    = table.allocate<WHITE>(hState.getHash().blackStand(), pathWhite, counter);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record->proofDisproof));
  CPPUNIT_ASSERT_EQUAL((size_t)1u, counter);
  record->proofDisproof = makeProofDisproof(3,5);

  SimpleState state2=CsaString( // 先手の歩が1枚少ない
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU00FU\n"
"P-00AL\n"
"-\n").getInitialState();
  HashEffectState hState2((NumEffectState(state2)));
  CheckHashRecord *record2
    = table.allocate<WHITE>(hState2.getHash().blackStand(), pathWhite, counter);
  CPPUNIT_ASSERT(record2);
  CPPUNIT_ASSERT(record2 != record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record2->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(5u, getDisproof(record2->proofDisproof));
  CPPUNIT_ASSERT_EQUAL((size_t)2u, counter);

  SimpleState state3=CsaString( // 後手の歩が1枚少ない
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU\n"
"P-00AL\n"
"-\n").getInitialState();
  HashEffectState hState3((NumEffectState(state3)));
  CheckHashRecord *record3 
    = table.allocate<WHITE>(hState3.getHash().blackStand(), pathWhite, counter);
  CPPUNIT_ASSERT(record3);
  CPPUNIT_ASSERT(record3 != record);
  CPPUNIT_ASSERT_EQUAL(3u, getProof(record3->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record3->proofDisproof));
  CPPUNIT_ASSERT_EQUAL((size_t)3u, counter);

  // propagate test
  record2->propagateCheckmate<WHITE>(Checkmate);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record2->proofDisproof);
  CPPUNIT_ASSERT(record3->proofDisproof != Checkmate);
  CPPUNIT_ASSERT(record->proofDisproof != Checkmate);
  
  record3->propagateCheckmate<WHITE>(Checkmate);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record3->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record->proofDisproof);

  record->proofDisproof = record2->proofDisproof = record3->proofDisproof
    = normalPdp;
  record->setFinalByDominance(0);
  record2->setFinalByDominance(0);
  record3->setFinalByDominance(0);
  
  record->propagateCheckmate<WHITE>(Checkmate);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(Checkmate, record2->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record3->proofDisproof);

  record->proofDisproof = record2->proofDisproof = record3->proofDisproof
    = normalPdp;
  record->setFinalByDominance(0);
  record2->setFinalByDominance(0);
  record3->setFinalByDominance(0);

  record->propagateNoCheckmate<WHITE>(NoCheckmate);
  CPPUNIT_ASSERT_EQUAL(NoCheckmate, record->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record2->proofDisproof);
  CPPUNIT_ASSERT_EQUAL(NoCheckmate, record3->proofDisproof);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
