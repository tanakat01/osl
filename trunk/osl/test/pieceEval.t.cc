/* pieceEval.t.cc
 */
#include "osl/pieceEval.h"
#include "osl/pieceEval.tcc"
#include "osl/csaString.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class PieceEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PieceEvalTest);
  CPPUNIT_TEST(testComputeDiffAfterMoveForRP);
  CPPUNIT_TEST(testComputeDiffAfterTakeBack);
  CPPUNIT_TEST_SUITE_END();
public:
    void testComputeDiffAfterMoveForRP();
    void testComputeDiffAfterTakeBack();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PieceEvalTest);

using namespace osl;
extern bool isShortTest;

void PieceEvalTest::testComputeDiffAfterMoveForRP()
{
  BitSimpleState state=CsaString(
    "P1-KY-KE-GI-KI *  * -HI-KE * \n"
    "P2 * -HI *  * -KA-OU *  *  * \n"
    "P3-FU * -FU-FU-FU * -GI-FU-KY\n"
    "P4 * +KE *  *  * -FU *  * -FU\n"
    "P5 * -FU+KE+KA *  *  *  * +FU\n"
    "P6 *  * +FU *  *  * +FU *  * \n"
    "P7+FU+FU * +FU+FU+FU *  *  * \n"
    "P8 * +GI+KI *  *  * +GI *  * \n"
    "P9+KY *  *  * +OU+KI *  * +KY\n"
    "P+00FU\n"
    "P+00FU\n"
    "P+00KI\n"
    "+\n").getInitialState();
  {
    Move m = newMove(newPosition(1,5),newPosition(1,4),PAWN,PAWN,false,BLACK);
    int ret=PieceEval::computeDiffAfterMoveForRP(state, m);
    // 相手が取り替えさないのが最善
    CPPUNIT_ASSERT_EQUAL(200, ret);
  }
  {
    Move m = newMove(newPosition(8,5),newPosition(8,6),PAWN,PTYPE_EMPTY,false,WHITE);
    int ret=PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ捨て
    CPPUNIT_ASSERT_EQUAL(-200, ret);
  }
  {
    Move m = newMove(newPosition(8,4),newPosition(7,2),PKNIGHT,PTYPE_EMPTY,true,BLACK);
    int ret=PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ捨て
    CPPUNIT_ASSERT_EQUAL(-800, ret);
  }
  {
    Move m = newMove(newPosition(8,2),newPosition(8,4),ROOK,KNIGHT,false,WHITE);
    int ret=PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ取り
    CPPUNIT_ASSERT_EQUAL(800, ret);
  }
}

void PieceEvalTest::testComputeDiffAfterTakeBack()
{
  BitSimpleState state=CsaString(
    "P1-KY-KE *  *  *  * -HI-KE * \n"
    "P2 * -HI *  * -KA-OU *  *  * \n"
    "P3-FU-KI-FU-FU-FU * -GI-FU-KY\n"
    "P4 * +KE *  *  * -FU *  * -FU\n"
    "P5 *  * +KE+KA * -GI *  * +FU\n"
    "P6 * -FU+FU *  *  * +FU *  * \n"
    "P7+FU+FU * +FU+FU+FU+GI *  * \n"
    "P8 * +GI+KI *  *  *  *  *  * \n"
    "P9+KY *  *  * +OU+KI *  * +KY\n"
    "P+00FU\n"
    "P+00FU\n"
    "P+00KI\n"
    "+\n").getInitialState();
  {
    int ret=PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(8,6));
    CPPUNIT_ASSERT_EQUAL(200, ret);
  }
  {
    // とらない方が得
    int ret=PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(2,1));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とらない方が得
    int ret=PieceEval::computeDiffAfterTakeBack(BLACK, state, newPosition(3,6));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とらない方が得
    int ret=PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(6,3));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とる方が得 金がただ + 成桂
    int ret=PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(8,3));
    CPPUNIT_ASSERT_EQUAL(1400, ret);
  }
#if 0
  // まだテストに通らない
  {
    int ret=PieceEval::computeDiffAfterTakeBack(BLACK, state, newPosition(1,5));
    CPPUNIT_ASSERT_EQUAL(-200, ret);
  }
#endif
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
