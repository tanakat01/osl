/* dominanceTableTestCommons.h
 */
#ifndef _DOMINANCETABLETESTCOMMONS_H
#define _DOMINANCETABLETESTCOMMONS_H

#include "osl/checkmate/checkHashRecord.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::checkmate;

template <class Table>
struct DominanceTableTestCommons
{
  void testAllocateBlack();
  void testAllocateWhite();
};

/** 先手番 */
template <class Table>
void DominanceTableTestCommons<Table>::testAllocateBlack()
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
  HashEffectState hState((NumEffectState(state)));

  Table table(BLACK);
  PathEncoding pathBlack(BLACK);
  CheckHashRecord *record = table.allocate(hState.getHash(), pathBlack);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record->proofDisproof));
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
"+\n").getInitialState();
  HashEffectState hState2((NumEffectState(state2)));
  CheckHashRecord *record2 = table.allocate(hState2.getHash(), pathBlack);
  CPPUNIT_ASSERT(record2);
  CPPUNIT_ASSERT(record2 != record);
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
  HashEffectState hState3((NumEffectState(state3)));
  CheckHashRecord *record3 = table.allocate(hState3.getHash(), pathBlack);
  CPPUNIT_ASSERT(record3);
  CPPUNIT_ASSERT(record3 != record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record3->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(5u, getDisproof(record3->proofDisproof));
}

/** 後手番 */
template <class Table>
void DominanceTableTestCommons<Table>::testAllocateWhite()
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
  PathEncoding pathWhite(WHITE);
  Table table(WHITE);
  CheckHashRecord *record = table.allocate(hState.getHash(), pathWhite);
  CPPUNIT_ASSERT(record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record->proofDisproof));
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
  CheckHashRecord *record2 = table.allocate(hState2.getHash(), pathWhite);
  CPPUNIT_ASSERT(record2);
  CPPUNIT_ASSERT(record2 != record);
  CPPUNIT_ASSERT_EQUAL(1u, getProof(record2->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(5u, getDisproof(record2->proofDisproof));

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
  CheckHashRecord *record3 = table.allocate(hState3.getHash(), pathWhite);
  CPPUNIT_ASSERT(record3);
  CPPUNIT_ASSERT(record3 != record);
  CPPUNIT_ASSERT_EQUAL(3u, getProof(record3->proofDisproof));
  CPPUNIT_ASSERT_EQUAL(1u, getDisproof(record3->proofDisproof));
}

#endif /* _DOMINANCETABLETESTCOMMONS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
