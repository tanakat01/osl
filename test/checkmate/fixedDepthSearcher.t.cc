/* fixedDepthSearcher.t.cc
 * FixedDepthSearcherのテストのためのコード
 * まだ FixedDepthSearcher はgpshogi本体で使われていないので，
 * コンパイル時間を減らすために，lib以下では実体を宣言していない
 * そのため，テストのためにはtccをincludeする必要があるが，テストの
 * ためのコンパイル時間を減らすために，testAll等からは含まれていないが，
 * 現時点では削除の予定はないファイル
 */
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::checkmate;

class CheckmateFixedDepthSearcherTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(CheckmateFixedDepthSearcherTest);
  // ここに(テストのための)メソッドを列挙する．
  CPPUNIT_TEST(testZero);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST(testThree);
  CPPUNIT_TEST(testSuicide);
  CPPUNIT_TEST_SUITE_END();
public:
  void testZero();
  void testOne();
  void testThree();
  void testSuicide();
};

CPPUNIT_TEST_SUITE_REGISTRATION(CheckmateFixedDepthSearcherTest);

void CheckmateFixedDepthSearcherTest::testZero()
{
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  * -KE-OU\n"
			   "P2 *  *  *  *  *  *  *  *  * \n"
			   "P3 *  *  *  *  *  *  * +TO-FU\n"
			   "P4 *  *  *  *  *  * +RY *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU00FU\n"
			   "P-00AL\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(0, best_move);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(1,3),pdp);
    CPPUNIT_ASSERT_EQUAL(1,searcher.getCount());
  }
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  * -KE * \n"
			   "P2 *  *  *  *  *  *  * -OU * \n"
			   "P3 *  *  *  *  *  * +FU+TO-FU\n"
			   "P4 *  *  *  *  *  * +RY *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU\n"
			   "P-00AL\n"
			   "-\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move lastMove=Move(Position(2,4),Position(2,3),PPAWN,
		       PTYPE_EMPTY,false,BLACK);
    ProofDisproof pdp=searcher.hasEscapeMove<BLACK>(lastMove,0);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(2,1),pdp);
    CPPUNIT_ASSERT_EQUAL(1,searcher.getCount());
  }
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  * -KE-OU\n"
			   "P2 *  *  *  *  *  *  *  * +FU\n"
			   "P3 *  *  *  *  *  * +FU+TO-FU\n"
			   "P4 *  *  *  *  *  * +RY *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU\n"
			   "P-00AL\n"
			   "-\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move lastMove=Move(Position(1,2),PAWN,BLACK);
    ProofDisproof pdp=searcher.hasEscapeMove<BLACK>(lastMove,0);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::PawnCheckmate(),pdp);
  }
}

void CheckmateFixedDepthSearcherTest::testOne()
{
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  * -KE-OU\n"
			   "P2 *  *  *  *  *  *  *  *  * \n"
			   "P3 *  *  *  *  *  *  * +TO-FU\n"
			   "P4 *  *  *  *  *  * +RY *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU00FU\n"
			   "P-00AL\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(1, best_move);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(1,2),pdp);
    CPPUNIT_ASSERT_EQUAL(4,searcher.getCount());
  }
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  * -KE * \n"
			   "P2 *  *  *  *  *  *  * -OU * \n"
			   "P3 *  *  *  *  *  * +TO * -FU\n"
			   "P4 *  *  *  *  *  * +RY *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU\n"
			   "P-00AL\n"
			   "-\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move lastMove=Move(Position(2,4),Position(3,3),PPAWN,
		       PTYPE_EMPTY,false,BLACK);
    ProofDisproof pdp=searcher.hasEscapeMove<BLACK>(lastMove,1);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(4,2),pdp);
    CPPUNIT_ASSERT_EQUAL(5,searcher.getCount());
  }
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  *  *  * \n"
			   "P2 *  *  *  *  *  *  * -FU-FU\n"
			   "P3 *  *  *  *  *  *  * -KE-OU\n"
			   "P4 *  *  *  *  *  *  *  *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  * +KE+KE\n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU\n"
			   "P-00AL\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(1, best_move);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::PawnCheckmate(),pdp);
  }
}

void CheckmateFixedDepthSearcherTest::testThree()
{
  {
    NumEffectState state(CsaString(
			   "P1-KY-KE+GI *  *  *  *  * -KY\n"
			   "P2-OU-KE-GI * -KI *  *  *  * \n"
			   "P3 * -FU+GI *  *  * +TO * -FU\n"
			   "P4+FU * -FU-GI-HI *  *  *  * \n"
			   "P5 *  *  *  *  *  * -KA *  * \n"
			   "P6 *  * +FU+FU-FU *  *  *  * \n"
			   "P7+KE+FU+KA+KI *  *  *  * +FU\n"
			   "P8 *  * +OU *  * +KI *  *  * \n"
			   "P9+KY *  *  * +FU *  * +KE+KY\n"
			   "P+00HI00FU00FU00FU00FU00FU\n"
			   "P-00KI00FU00FU\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(3, best_move);
    // 以下二つは嘘assert
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::Checkmate(), pdp);
    CPPUNIT_ASSERT_EQUAL(Move(Position(9,4),Position(9,3),PPAWN,PTYPE_EMPTY,true,BLACK), best_move);
  }
  {
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  *  *  * \n"
			   "P2 *  *  *  *  *  * -OU *  * \n"
			   "P3 *  *  *  *  *  *  *  *  * \n"
			   "P4 *  *  *  *  *  * +FU *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00KI00KI\n"
			   "P-00AL\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(3, best_move);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::Checkmate(), pdp);
    CPPUNIT_ASSERT_EQUAL(Move(Position(3,3),GOLD,BLACK), best_move);
  }  
}

void CheckmateFixedDepthSearcherTest::testSuicide()
{
  {
    // 逃げるつもりが逃げていない手は生成しない
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  * +KI+KI-OU\n"
			   "P2 *  *  *  *  *  *  * -KI * \n"
			   "P3 *  *  *  *  *  *  *  * +FU\n"
			   "P4 *  *  *  *  * +KA *  *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU00FU\n"
			   "P-00AL\n"
			   "-\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move lastMove=Move(Position(2,1),GOLD,BLACK);
    ProofDisproof pdp=searcher.hasEscapeMove<BLACK>(lastMove,0);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::NoEscape(),pdp);
  }
  {
    // 逃げるつもりが逃げていない手は生成しない
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  * +KI+HI-OU * \n"
			   "P2 *  *  *  *  *  * -FU-FU-FU\n"
			   "P3 *  *  *  *  *  *  *  *  * \n"
			   "P4 *  *  *  *  *  *  *  *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  * +OU *  *  *  *  *  * \n"
			   "P+00FU00FU\n"
			   "P-00AL\n"
			   "-\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move lastMove=Move(Position(3,1),ROOK,BLACK);
    ProofDisproof pdp=searcher.hasEscapeMove<BLACK>(lastMove,0);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof::NoEscape(),pdp);
  }
  {
    // openな自殺手
    NumEffectState state(CsaString(
			   "P1 *  *  *  *  *  *  * -OU-KA\n"
			   "P2 *  *  *  *  *  *  *  *  * \n"
			   "P3 *  *  *  *  *  * +KI *  * \n"
			   "P4 *  *  *  *  * +OU *  *  * \n"
			   "P5 *  *  *  *  *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  *  *  *  *  *  *  *  * \n"
			   "P-00AL\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(0, best_move);
    // ProofDisproof(1,1)
    // が正しいが，仕様により以下のようになるはず．
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(1,2),pdp);
    pdp=searcher.hasCheckmateMove<BLACK>(1, best_move);
    //    CPPUNIT_ASSERT_EQUAL(ProofDisproof(2,1),pdp);
    // 最終レベルでは王が動くものしか調べない
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(1,1),pdp);
  }
  {
    // 王が動く自殺手
    NumEffectState state(CsaString(
			   "P1 *  *  * -KY * -KY * -OU * \n"
			   "P2 *  *  *  *  *  *  *  *  * \n"
			   "P3 *  *  *  *  *  *  *  *  * \n"
			   "P4 *  *  *  * +OU *  *  *  * \n"
			   "P5 *  *  * +KA *  *  *  *  * \n"
			   "P6 *  *  *  *  *  *  *  *  * \n"
			   "P7 *  *  *  *  *  *  *  *  * \n"
			   "P8 *  *  *  *  *  *  *  *  * \n"
			   "P9 *  *  *  *  *  *  *  *  * \n"
			   "P-00AL\n"
			   "+\n").getInitialState());
    FixedDepthSearcher searcher(state);
    Move best_move;
    ProofDisproof pdp=searcher.hasCheckmateMove<BLACK>(0, best_move);
    // ProofDisproof(1,2)
    // が正しいが，仕様により以下のようになるはず．
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(1,6),pdp);
    pdp=searcher.hasCheckmateMove<BLACK>(1, best_move);
    //    CPPUNIT_ASSERT_EQUAL(ProofDisproof(4+7+7+7+1+1,2),pdp);
    CPPUNIT_ASSERT_EQUAL(ProofDisproof(4,2),pdp);
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
