/* ntesukiSeacher.cc
 */
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/state/hashEffectState.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/checkmate/proofDisproof.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

class ProofDisproofPieces : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(ProofDisproofPieces);
  CPPUNIT_TEST(test0tesuki0);
  CPPUNIT_TEST(test0tesuki1);
  CPPUNIT_TEST(test1tesuki0);
  CPPUNIT_TEST(test1tesuki1);
  CPPUNIT_TEST(test1tesuki2);
  CPPUNIT_TEST(testKatagyoku0);
  CPPUNIT_TEST_SUITE_END();
public:
  void test0tesuki0();
  void test0tesuki1();
  void test1tesuki0();
  void test1tesuki1();
  void test1tesuki2();
  void testKatagyoku0();
};
CPPUNIT_TEST_SUITE_REGISTRATION(ProofDisproofPieces);

using namespace osl;
using namespace osl::ntesuki;
extern bool isShortTest;
const size_t TABLE_LIMIT = 1000000;
const size_t READ_LIMIT = 2000000;

typedef  NtesukiMoveGenerator movegen_t;

static volatile bool stop_flag = false;

void ProofDisproofPieces::test0tesuki0()
{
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
  boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
    gam(new movegen_t());
  NumEffectState nState(state);
  NtesukiSearcher searcher(nState, gam.get(),  TABLE_LIMIT, &stop_flag, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(nState.getTurn(), READ_LIMIT);
  CPPUNIT_ASSERT_EQUAL(0, ntesuki_num);

  HashKey key = HashKey::calcHash(state);
  PdNtesukiRecord *record = searcher.getTable().allocate(key, PieceStand(),  0);
  PieceStand ans = record->getPDPieces<BLACK>(ntesuki_num);

  PieceStand correct;
  correct.add(GOLD);

  CPPUNIT_ASSERT_EQUAL(correct, ans);
}

void ProofDisproofPieces::test1tesuki0()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  *  * -OU\n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU+FU+FU+KY *  *  *  * \n"
    "P8+HI+GI+KI+GI+GI *  *  *  * \n"
    "P9+HI+KI+OU+KI+GI *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  NumEffectState nState(state);
  boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
    gam(new movegen_t());
  NtesukiSearcher searcher(nState, gam.get(), TABLE_LIMIT, &stop_flag, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(nState.getTurn(), READ_LIMIT);
  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);

  HashKey key = HashKey::calcHash(state);
  PdNtesukiRecord *record = searcher.getTable().allocate(key, PieceStand(), 0);
  PieceStand ans = record->getPDPieces<BLACK>(ntesuki_num);

  PieceStand correct;
  correct.add(GOLD);

  CPPUNIT_ASSERT_EQUAL(correct, ans);
}

void ProofDisproofPieces::test1tesuki1()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  *  * -OU\n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  * -KI * \n"
    "P4 *  *  *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU+FU+FU+KY *  *  *  * \n"
    "P8+HI+GI+KI+GI+GI *  *  *  * \n"
    "P9+HI+KI+OU+KI+GI *  *  *  * \n"
    "P-00AL\n"
    "+\n").getInitialState();
  NumEffectState nState(state);
  boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
    gam(new movegen_t());
  NtesukiSearcher searcher(nState, gam.get(), TABLE_LIMIT, &stop_flag, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(nState.getTurn(), READ_LIMIT);
  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);

  HashKey key = HashKey::calcHash(state);
  PdNtesukiRecord *record = searcher.getTable().allocate(key, PieceStand(), 0);
  PieceStand ans = record->getPDPieces<BLACK>(ntesuki_num);

  PieceStand correct;

  CPPUNIT_ASSERT_EQUAL(correct, ans);
}

void ProofDisproofPieces::test1tesuki2()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  *  * -OU\n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  * -KI * \n"
    "P4 *  *  *  *  *  *  * +FU * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU+FU+FU *  *  *  *  * \n"
    "P8+HI+KY+KI *  *  *  *  *  * \n"
    "P9+OU+KI+HI+KI *  *  *  *  * \n"
    "P+00GI00GI00GI00GI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  NumEffectState nState(state);
  boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
    gam(new movegen_t());
  NtesukiSearcher searcher(nState, gam.get(), TABLE_LIMIT, &stop_flag, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(nState.getTurn(), READ_LIMIT);
  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);

  HashKey key = HashKey::calcHash(state);
  PdNtesukiRecord *record = searcher.getTable().allocate(key, PieceStand(), 0);
  PieceStand ans = record->getPDPieces<BLACK>(ntesuki_num);

  PieceStand correct;
  correct.add(SILVER, 4);

  CPPUNIT_ASSERT_EQUAL(correct, ans);
}

void ProofDisproofPieces::test0tesuki1()
{
  SimpleState state=CsaString(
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
		   "-\n").getInitialState();
  NumEffectState nState(state);
  boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
    gam(new movegen_t());
  NtesukiSearcher searcher(nState, gam.get(), TABLE_LIMIT, &stop_flag, !isShortTest);

  const int ntesuki_num = searcher.searchSlow(nState.getTurn(), READ_LIMIT);
  CPPUNIT_ASSERT_EQUAL(0, ntesuki_num);

  HashKey key = HashKey::calcHash(state);
  PdNtesukiRecord *record = searcher.getTable().allocate(key, PieceStand(), 0);
  PieceStand ans = record->getPDPieces<BLACK>(ntesuki_num);

  PieceStand correct;

  CPPUNIT_ASSERT_EQUAL(correct, ans);
}




/* 勝浦修「必至のかけ方」創元社より
 */
void ProofDisproofPieces::testKatagyoku0()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  * -OU * -KE-KY\n"
    "P2 *  *  * +TO * -GI *  *  * \n"
    "P3 *  *  *  *  * -FU * -FU-FU\n"
    "P4 *  *  *  *  *  * -FU *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7+FU+FU *  *  *  *  *  *  * \n"
    "P8+KY+KI *  *  *  *  *  *  * \n"
    "P9+OU+KI *  *  *  *  *  *  * \n"
    "P+00KI00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
    gam(new movegen_t());
  NumEffectState nState(state);
  NtesukiSearcher searcher(nState, gam.get(), TABLE_LIMIT,
			   &stop_flag, !isShortTest);

  const int ntesuki_num =
    searcher.searchSlow(nState.getTurn());

  CPPUNIT_ASSERT_EQUAL(1, ntesuki_num);
  HashKey key = HashKey::calcHash(state);
  PdNtesukiRecord *record = searcher.getTable().allocate(key, PieceStand(), 0);
  PieceStand ans = record->getPDPieces<BLACK>(ntesuki_num);

  PieceStand correct;
  correct.add(GOLD);
  correct.add(GOLD);

  CPPUNIT_ASSERT_EQUAL(correct, ans);
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
