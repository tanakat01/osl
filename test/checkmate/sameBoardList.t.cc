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
  void testAllocateBlack();
  void testAllocateWhite();
  CPPUNIT_TEST_SUITE(SameBoardListTest);
  CPPUNIT_TEST(testAllocateBlack);
  CPPUNIT_TEST(testAllocateWhite);
  CPPUNIT_TEST_SUITE_END();
};
CPPUNIT_TEST_SUITE_REGISTRATION(SameBoardListTest);

static const ProofDisProof normalPdp = makeProofDisProof(3,5);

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
  size_t counter = 0;
  SameBoardList table;
  CheckHashRecord *record 
    = table.allocate<true>(BLACK, hState.getHash().blackStand(), counter);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisProof(record->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(1u, counter);

  record->proofDisProof = normalPdp;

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
    = table.allocate<true>(BLACK, hState2.getHash().blackStand(), counter);
  CPPUNIT_ASSERT(record2);
  CPPUNIT_ASSERT(record2 != record);
  CPPUNIT_ASSERT_EQUAL(2u, counter);

  CPPUNIT_ASSERT_EQUAL(3u, getProof(record2->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisProof(record2->proofDisProof));

  CPPUNIT_ASSERT(! record2->moreProvableStates.empty());
  CPPUNIT_ASSERT(record2->lessProvableStates.empty());
  CPPUNIT_ASSERT_EQUAL(record, *record2->moreProvableStates.begin());

  CPPUNIT_ASSERT(record->moreProvableStates.empty());
  CPPUNIT_ASSERT(! record->lessProvableStates.empty());
  CPPUNIT_ASSERT_EQUAL(record2, *record->lessProvableStates.begin());
  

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
    = table.allocate<true>(BLACK, hState3.getHash().blackStand(), counter);
  CPPUNIT_ASSERT(record3);
  CPPUNIT_ASSERT(record3 != record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record3->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(5u, getDisProof(record3->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(3u, counter);

  CPPUNIT_ASSERT(record3->moreProvableStates.empty());
  CPPUNIT_ASSERT(! record3->lessProvableStates.empty());
  CPPUNIT_ASSERT(std::find(record3->lessProvableStates.begin(), 
			   record3->lessProvableStates.end(),
			   record) != record3->lessProvableStates.end());
  CPPUNIT_ASSERT(std::find(record3->lessProvableStates.begin(), 
			   record3->lessProvableStates.end(),
			   record2) != record3->lessProvableStates.end());
  CPPUNIT_ASSERT(std::find(record2->moreProvableStates.begin(), 
			   record2->moreProvableStates.end(),
			   record3) != record2->moreProvableStates.end());
  CPPUNIT_ASSERT(std::find(record->moreProvableStates.begin(), 
			   record->moreProvableStates.end(),
			   record3) != record->moreProvableStates.end());

  // propagate test

  record3->propagateCheckMate<true>(CheckMate);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record3->proofDisProof);
  CPPUNIT_ASSERT(record2->proofDisProof != CheckMate);
  CPPUNIT_ASSERT(record->proofDisProof != CheckMate);
  
  record2->propagateCheckMate<true>(CheckMate);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record2->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record->proofDisProof);

  record->proofDisProof = record2->proofDisProof = record3->proofDisProof
    = normalPdp;
  
  record->propagateCheckMate<true>(CheckMate);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record2->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record3->proofDisProof);

  record->proofDisProof = record2->proofDisProof = record3->proofDisProof
    = normalPdp;

  record->propagateNoCheckMate<true>(NoCheckMate);
  CPPUNIT_ASSERT_EQUAL(NoCheckMate, record->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(NoCheckMate, record2->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record3->proofDisProof);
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

  SameBoardList table;
  size_t counter = 0;
  CheckHashRecord *record 
    = table.allocate<true>(WHITE, hState.getHash().blackStand(), counter);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisProof(record->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(1u, counter);
  record->proofDisProof = makeProofDisProof(3,5);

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
    = table.allocate<true>(WHITE, hState2.getHash().blackStand(), counter);
  CPPUNIT_ASSERT(record2);
  CPPUNIT_ASSERT(record2 != record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record2->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(5u, getDisProof(record2->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(2u, counter);

  CPPUNIT_ASSERT(record2->moreProvableStates.empty());
  CPPUNIT_ASSERT(! record2->lessProvableStates.empty());
  CPPUNIT_ASSERT_EQUAL(record, *record2->lessProvableStates.begin());

  CPPUNIT_ASSERT(! record->moreProvableStates.empty());
  CPPUNIT_ASSERT(record->lessProvableStates.empty());
  CPPUNIT_ASSERT_EQUAL(record2, *record->moreProvableStates.begin());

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
    = table.allocate<true>(WHITE, hState3.getHash().blackStand(), counter);
  CPPUNIT_ASSERT(record3);
  CPPUNIT_ASSERT(record3 != record);
  CPPUNIT_ASSERT_EQUAL(3u, getProof(record3->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisProof(record3->proofDisProof));
  CPPUNIT_ASSERT_EQUAL(3u, counter);

  CPPUNIT_ASSERT(! record3->moreProvableStates.empty());
  CPPUNIT_ASSERT(record3->lessProvableStates.empty());
  CPPUNIT_ASSERT(std::find(record3->moreProvableStates.begin(), 
			   record3->moreProvableStates.end(),
			   record) != record3->moreProvableStates.end());
  CPPUNIT_ASSERT(std::find(record3->moreProvableStates.begin(), 
			   record3->moreProvableStates.end(),
			   record2) != record3->moreProvableStates.end());
  CPPUNIT_ASSERT(std::find(record2->lessProvableStates.begin(), 
			   record2->lessProvableStates.end(),
			   record3) != record2->lessProvableStates.end());
  CPPUNIT_ASSERT(std::find(record->lessProvableStates.begin(), 
			   record->lessProvableStates.end(),
			   record3) != record->lessProvableStates.end());

  // propagate test

  record2->propagateCheckMate<true>(CheckMate);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record2->proofDisProof);
  CPPUNIT_ASSERT(record3->proofDisProof != CheckMate);
  CPPUNIT_ASSERT(record->proofDisProof != CheckMate);
  
  record3->propagateCheckMate<true>(CheckMate);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record3->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record->proofDisProof);

  record->proofDisProof = record2->proofDisProof = record3->proofDisProof
    = normalPdp;
  
  record->propagateCheckMate<true>(CheckMate);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(CheckMate, record2->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record3->proofDisProof);

  record->proofDisProof = record2->proofDisProof = record3->proofDisProof
    = normalPdp;

  record->propagateNoCheckMate<true>(NoCheckMate);
  CPPUNIT_ASSERT_EQUAL(NoCheckMate, record->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(normalPdp, record2->proofDisProof);
  CPPUNIT_ASSERT_EQUAL(NoCheckMate, record3->proofDisProof);
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
