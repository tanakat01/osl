/* pieceEval.t.cc
 */
#include "osl/pieceEval.h"
#include "osl/numEffectState.h"
#include "osl/effectUtil.h"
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
  NumEffectState state(CsaString(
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
			 "+\n").getInitialState());
  {
    Move m = newMove(newPosition(1,5),newPosition(1,4),PAWN,PAWN,false,BLACK);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // 相手が取り替えさないのが最善
    CPPUNIT_ASSERT_EQUAL(200, ret);
  }
  {
    Move m = newMove(newPosition(8,5),newPosition(8,6),PAWN,PTYPE_EMPTY,false,WHITE);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ捨て
    CPPUNIT_ASSERT_EQUAL(-200, ret);
  }
  {
    Move m = newMove(newPosition(8,4),newPosition(7,2),PKNIGHT,PTYPE_EMPTY,true,BLACK);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ捨て
    CPPUNIT_ASSERT_EQUAL(-800, ret);
  }
  {
    Move m = newMove(newPosition(8,2),newPosition(8,4),ROOK,KNIGHT,false,WHITE);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ取り
    CPPUNIT_ASSERT_EQUAL(800, ret);
  }
}

void PieceEvalTest::testComputeDiffAfterTakeBack()
{
  NumEffectState state(CsaString(
			 "P1-KY-KE *  *  *  * -HI-KE * \n"
			 "P2 * -HI *  * -KA-OU *  *  * \n"
			 "P3-FU-KI-FU-FU-FU * -GI-FU-KY\n"
			 "P4 * +KE *  *  * -FU * +FU-FU\n"
			 "P5 *  * +KE+KA * -GI *  * +FU\n"
			 "P6 * -FU+FU *  *  * +FU *  * \n"
			 "P7+FU+FU * +FU+FU+FU+GI *  * \n"
			 "P8 * +GI+KI *  *  *  *  *  * \n"
			 "P9+KY *  *  * +OU+KI *  * +KY\n"
			 "P+00FU\n"
			 "P+00KI\n"
			 "+\n").getInitialState());
  {
    const int ret
      = PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(8,6));
    CPPUNIT_ASSERT_EQUAL(200, ret);
  }
  {
    // とらない方が得
    const int ret
      = PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(2,1));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とらない方が得
    const int ret
      = PieceEval::computeDiffAfterTakeBack(BLACK, state, newPosition(3,6));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とらない方が得
    const int ret
      = PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(6,3));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とる方が得 金がただ + 成桂
    const int ret
      = PieceEval::computeDiffAfterTakeBack(WHITE, state, newPosition(8,3));
    CPPUNIT_ASSERT_EQUAL(1400, ret);
  }
  {
    const int ret
      = PieceEval::computeDiffAfterTakeBack(BLACK, state, newPosition(2,4));
    CPPUNIT_ASSERT_EQUAL(-200, ret);
  }
  {
    const Position p15 = newPosition(1,5);
    // EffectUtil::showEffect(state, p15, std::cerr);
    // 11 の香車の利きが伸びないので -200 ではなく 0 になる
    const int ret
      = PieceEval::computeDiffAfterTakeBack(BLACK, state, p15);
#if 0
    CPPUNIT_ASSERT_EQUAL(-200, ret);
#endif
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
