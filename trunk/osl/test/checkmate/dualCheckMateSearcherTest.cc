/* DualCheckMateSearcherTest.cc
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/analyzer/checkTableAnalyzer.h"
#include "osl/hashEffectState.h"
#include "osl/record/csaString.h"
#include "osl/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

class DualCheckMateSearcherTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(DualCheckMateSearcherTest);
  CPPUNIT_TEST(testCheck);
  CPPUNIT_TEST(testDistance);
  CPPUNIT_TEST(testInfty);
  CPPUNIT_TEST(testInfty2);
  CPPUNIT_TEST(testPawnCheckMate);
  CPPUNIT_TEST_SUITE_END();
public:
  void testDistance();
  void testCheck();
  void testInfty();
  void testInfty2();
  void testPawnCheckMate();
};
CPPUNIT_TEST_SUITE_REGISTRATION(DualCheckMateSearcherTest);

using namespace osl;
using namespace osl::checkmate;
extern bool isShortTest;
const size_t limit = 400000;

void DualCheckMateSearcherTest::testDistance()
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
  DualCheckMateSearcher<HashEffectState> checker(limit, !isShortTest);
  Move checkMove = MOVE_INVALID;
  const int distance = 3;
  const PathEncoding path(BLACK, distance);
  const bool win = checker.isWinningState<BLACK>
    (10, hState, path, checkMove);
  CPPUNIT_ASSERT_EQUAL(true, win);
  CPPUNIT_ASSERT_EQUAL(newDrop(newPosition(2,2),GOLD,BLACK), checkMove);

  const CheckHashTable& table = checker.getTable(BLACK);
  const CheckHashRecord *record = table.find(hState.getHash());
  CPPUNIT_ASSERT_EQUAL(distance, static_cast<int>(record->distance));
}

void DualCheckMateSearcherTest::testPawnCheckMate()
{
  // 逃げられないので打歩詰 (bug 33)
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
  const Move lastMove = newDrop(newPosition(2,3), PAWN, BLACK);
  DualCheckMateSearcher<HashEffectState> checker(limit, !isShortTest);
  const PathEncoding path(WHITE);
  CPPUNIT_ASSERT_EQUAL(false, 
		       checker.isLosingState<WHITE>(500, hStateNoEscape, path, lastMove));
}

/**
 */
void DualCheckMateSearcherTest::testCheck()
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

  ApplyMoveOfTurn::doMove(state, newDrop(newPosition(9,2),PAWN,BLACK));
  HashEffectState hState(state);

  size_t rootTreeSize = 0;
  {
    DualCheckMateSearcher<HashEffectState> checker(limit, !isShortTest);
    Move checkMateMove = MOVE_INVALID;
    const PathEncoding path(WHITE);
    // 3 手詰なのですぐに詰めてほしいところ
    const bool win = checker.isWinningState<WHITE>(70, hState, path, checkMateMove);
    CPPUNIT_ASSERT(win);
    CPPUNIT_ASSERT(checkMateMove);
    CheckTableAnalyzer analyzer;
    const CheckHashTable& table = checker.getTable(WHITE);
    const CheckHashRecord *record = table.find(hState.getHash());
    rootTreeSize = analyzer.treeSize(record);
    CPPUNIT_ASSERT_EQUAL(table.size(), rootTreeSize);
    CPPUNIT_ASSERT(analyzer.proofTreeSize(record,path,true) <= rootTreeSize);
    if (! isShortTest) 
      analyzer.showProofTree(record,path,true,std::cerr);
    std::cerr << analyzer.proofTreeSize(record,path,true)
	      << " < " << rootTreeSize << "\n";
  }
  
  {
    // 一手進めばすぐ詰む
    ApplyMoveOfTurn::doMove(hState, newDrop(newPosition(8,8),GOLD,WHITE));
    DualCheckMateSearcher<HashEffectState> checker(limit, !isShortTest);
    const PathEncoding path(BLACK);
    const bool lose = checker.isLosingState<BLACK>(10, hState, path);
    CPPUNIT_ASSERT(lose);
    const CheckHashTable& table = checker.getTable(WHITE);
    CheckTableAnalyzer analyzer;
    const CheckHashRecord *record = table.find(hState.getHash());
    CPPUNIT_ASSERT(analyzer.treeSize(record) < rootTreeSize);
    // analyzer.showTree(record, std::cerr, 10);
    if (! isShortTest) 
      analyzer.showProofTree(record,path,false,std::cerr);
    CPPUNIT_ASSERT(analyzer.proofTreeSize(record,path,false)
		   <= analyzer.treeSize(record));
  }
}

void DualCheckMateSearcherTest::testInfty(){

  SimpleState state=CsaString(
"P1-KY * -KI-KE *  *  *  * +UM\n"
"P2 *  *  *  * -OU * -GI *  * \n"
"P3-FU * -KE-FU-FU-FU * -KA-FU\n"
"P4 * -HI-FU *  *  *  *  *  * \n"
"P5 *  * +KI *  * +FU *  *  * \n"
"P6 *  *  * +FU+KI *  *  *  * \n"
"P7+FU * +OU * +FU * +KI+GI+FU\n"
"P8-TO *  *  *  *  *  *  *  * \n"
"P9 *  *  *  *  *  *  *  * +KY\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P-00FU\n"
"P+00KE\n"
"P+00KE\n"
"P-00GI\n"
"P+00GI\n"
"P+00KY\n"
"P+00KY\n"
"P+00HI\n"
"-\n").getInitialState();
  HashEffectState hState(state);
  const PathEncoding path(WHITE);
  DualCheckMateSearcher<HashEffectState> checker(limit, !isShortTest);
  Move checkMateMove = MOVE_INVALID;
  const bool win = checker.isWinningState<WHITE>(400, hState, path, checkMateMove);
  CPPUNIT_ASSERT(win);
  // cppunit にはtimeout はあるだろうか? boost::test はどうか
}

void DualCheckMateSearcherTest::testInfty2(){
  SimpleState state=CsaString(
"P1-KY-KE *  *  * -OU * -KE+KA\n"
"P2 *  * +FU * -KI *  *  *  * \n"
"P3-FU *  * -FU-GI-KI * -FU-FU\n"
"P4 *  *  *  * -FU *  *  *  * \n"
"P5 * +GI * +FU * -FU *  *  * \n"
"P6 *  *  *  * +FU *  *  *  * \n"
"P7+FU+FU * +KI * +FU * +FU+FU\n"
"P8 * +OU-NY *  *  *  *  * -RY\n"
"P9+KY+KE * +KI *  * +FU *  * \n"
"P+00FU\n"
"P+00FU\n"
"P-00FU\n"
"P-00KE\n"
"P+00GI\n"
"P+00GI\n"
"P-00KY\n"
"P+00KA\n"
"P-00HI\n"
"+\n").getInitialState();
  
  HashEffectState hState((NumEffectState(state)));
  const PathEncoding path(BLACK);
  DualCheckMateSearcher<HashEffectState> checker(limit, !isShortTest);
  const bool lose = checker.isLosingState<BLACK>(100, hState, path);
  CPPUNIT_ASSERT(! lose);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
