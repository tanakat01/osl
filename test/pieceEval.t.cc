/* pieceEval.t.cc
 */
#include "osl/pieceEval.h"
#include "osl/pieceEval.tcc"
#include "osl/numEffectState.h"
#include "osl/effectUtil.h"
#include "osl/record/csaString.h"
#include "osl/record/record.h"
#include "osl/record/csa.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>
#include <fstream>

class PieceEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PieceEvalTest);
  CPPUNIT_TEST(testComputeDiffAfterMoveForRPBug030910);
  CPPUNIT_TEST(testComputeDiffAfterMoveForRP);
  CPPUNIT_TEST(testComputeDiffAfterTakeBack);
  CPPUNIT_TEST(testComputeDiffAfterMoveMulti);
  CPPUNIT_TEST(testComputeDiffAfterTakeBackMulti);
  CPPUNIT_TEST(testIsEvalValueConsistent);
  CPPUNIT_TEST(testCannotTake);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCannotTake();
  void testComputeDiffAfterMoveForRP();
  void testComputeDiffAfterMoveForRPBug030910();
  void testComputeDiffAfterTakeBack();
  void testComputeDiffAfterMoveMulti();
  void testComputeDiffAfterTakeBackMulti();
  void testIsEvalValueConsistent();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PieceEvalTest);

using namespace osl;
extern bool isShortTest;

void PieceEvalTest::testCannotTake()
{
  CPPUNIT_ASSERT_EQUAL(0, ptypeEvalTable.getVal(PTYPE_EMPTY));
  NumEffectState state(CsaString(
			 "P1 *  *  *  *  *  *  *  *  * \n"
			 "P2 *  * +RY-KI-OU *  *  *  * \n"
			 "P3 *  *  *  *  *  *  *  *  * \n"
			 "P4 *  *  *  *  *  *  *  *  * \n"
			 "P5 *  *  *  *  *  *  *  *  * \n"
			 "P6 *  *  *  *  *  *  *  *  * \n"
			 "P7 *  *  *  *  *  *  *  *  * \n"
			 "P8 *  *  *  *  *  *  *  *  * \n"
			 "P9+OU *  *  *  *  *  *  *  * \n"
			 "P+00KI\n"
			 "P-00AL\n"
			 "+\n").getInitialState());
  {
    Move m = newDrop(newPosition(6,3),GOLD,BLACK);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // 相手は取れない
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
}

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
    Move m = newMove(newPosition(8,4),newPosition(7,2),PKNIGHT,PTYPE_EMPTY,true,BLACK);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ捨て
    CPPUNIT_ASSERT_EQUAL(-800, ret);
  }
  state.changeTurn();
  {
    Move m = newMove(newPosition(8,5),newPosition(8,6),PAWN,PTYPE_EMPTY,false,WHITE);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ捨て
    CPPUNIT_ASSERT_EQUAL(-200, ret);
  }
  {
    Move m = newMove(newPosition(8,2),newPosition(8,4),ROOK,KNIGHT,false,WHITE);
    const int ret
      = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ取り
    CPPUNIT_ASSERT_EQUAL(800, ret);
  }
}

void PieceEvalTest::testComputeDiffAfterMoveForRPBug030910()
{
  NumEffectState state(CsaString(
			 "P1 *  *  *  *  *  * -HI-KE-KY\n"
			 "P2 *  *  * +RY+UM-GI-KI-OU * \n"
			 "P3+TO *  *  * -FU * -GI *  * \n"
			 "P4-FU *  * -FU * -GI+KY-FU * \n"
			 "P5 * -FU+FU-KI * -FU-FU *  * \n"
			 "P6+FU+FU *  * +KY * +FU * -FU\n"
			 "P7 *  *  *  * +FU+FU * +FU * \n"
			 "P8 *  *  *  * +KI * +GI+OU+FU\n"
			 "P9 *  *  *  *  * +KI * +KE+KY\n"
			 "P-00FU\n"
			 "P-00KE\n"
			 "P-00KE\n"
			 "P+00KA\n"
			 "-\n").getInitialState());
  {
    const Position p86 = newPosition(8,6);
    Move m = newMove(newPosition(8,5),p86,PAWN,PAWN,false,WHITE);
    // こちらは通る
    const int ret = PieceEval::computeDiffAfterMoveForRP(state, m);
    CPPUNIT_ASSERT_EQUAL(200, ret);
    const int rets = 
      PieceEval::computeDiffAfterMoveForRP((const PawnMaskState&)state, m);
    CPPUNIT_ASSERT_EQUAL(200, rets);

#if 0
    PieceVector myPieces, opponentPieces;
    TakeBackValue::
      findEffectPiecesAfterMove<NumEffectState,WHITE>
      (state, m, myPieces, opponentPieces);
    std::cerr << "candidates for 85" << myPieces 
	      << "op " << opponentPieces << "\n";
#endif
  }
  {
    const Position p36 = newPosition(3,6);
    Move m = newMove(newPosition(3,5),p36,PAWN,PAWN,false,WHITE);
    // EffectUtil::showEffect(state, p36, std::cerr);
    CPPUNIT_ASSERT_EQUAL(-200, 
			 PieceEval::diffWithMove(state, m));

#if 0
    PieceVector myPieces, opponentPieces;
    TakeBackValue::
      findEffectPiecesAfterMove<NumEffectState,WHITE>
      (state, m, myPieces, opponentPieces);
    std::cerr << "candidates for 35" << myPieces 
	      << "op " << opponentPieces << "\n";
#endif
    const int ret = PieceEval::computeDiffAfterMoveForRP(state, m);
    // ただ取りなので得するはず
    CPPUNIT_ASSERT_EQUAL(200, ret);
    const int rets = 
      PieceEval::computeDiffAfterMoveForRP((const PawnMaskState&)state, m);
    CPPUNIT_ASSERT_EQUAL(200, rets);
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
    const Position p44 = newPosition(4,4);
    // EffectUtil::showEffect(state, p44, std::cerr);
    // 利きがない場所
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(WHITE, state, p44);
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(WHITE, state, newPosition(8,6));
    CPPUNIT_ASSERT_EQUAL(200, ret);
  }
  {
    // とらない方が得
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited
      (WHITE, state, newPosition(2,1));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とらない方が得
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(BLACK, state, newPosition(3,6));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とらない方が得
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(WHITE, state, newPosition(6,3));
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
  {
    // とる方が得 金がただ + 成桂
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(WHITE, state, newPosition(8,3));
    CPPUNIT_ASSERT_EQUAL(1400, ret);
  }
  {
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(BLACK, state, newPosition(2,4));
    CPPUNIT_ASSERT_EQUAL(-200, ret);
  }
  {
    const Position p15 = newPosition(1,5);
    // EffectUtil::showEffect(state, p15, std::cerr);
    // 11 の香車の利きが伸びないので -200 ではなく 0 になる
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(BLACK, state, p15);
#if 0
    CPPUNIT_ASSERT_EQUAL(-200, ret);
#endif
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }

  NumEffectState state2(CsaString(
			  "P1 *  *  *  *  *  * -HI-KE-KY\n"
			  "P2 *  *  * +RY+UM-GI-KI-OU * \n"
			  "P3+TO *  *  * -FU * -GI *  * \n"
			  "P4-FU *  * -FU * -GI+KY-FU * \n"
			  "P5 * -FU+FU-KI * -FU *  *  * \n"
			  "P6+FU *  *  * +KY * -FU * -FU\n"
			  "P7 *  *  *  * +FU+FU * +FU * \n"
			  "P8 *  *  *  * +KI * +GI+OU+FU\n"
			  "P9 *  *  *  *  * +KI * +KE+KY\n"
			  "P+00FU\n"
			  "P-00FU\n"
			  "P-00FU\n"
			  "P-00KE\n"
			  "P-00KE\n"
			  "P+00KA\n"
			  "+\n").getInitialState());
  {
    const Position p36 = newPosition(3,6);
    EffectUtil::showEffect(state2, p36, std::cerr);
    // 利きがない場所
    const int ret
      = PieceEval::computeDiffAfterTakeBackLimited(WHITE, state2, p36);
    CPPUNIT_ASSERT_EQUAL(0, ret);
  }
}

int computeDiffAfterMoveMulti(const char *stateStr, Move m)
{
  NumEffectState state(CsaString(stateStr).getInitialState());
  return PieceEval::computeDiffAfterMoveMulti(state.getTurn(), state, m);
}

void PieceEvalTest::testComputeDiffAfterMoveMulti()
{
  const char *state1 = 
    "P1+NY * +TO *  *  * -OU-KE-KY\n"
    "P2 *  *  *  *  * -GI-KI *  *\n"
    "P3 * +RY *  * +UM * -KI-FU-FU\n"
    "P4 *  * +FU-FU *  *  *  *  *\n"
    "P5 *  * -KE *  *  *  * +FU *\n"
    "P6-KE *  * +FU+GI-FU *  * +FU\n"
    "P7 *  * -UM *  *  *  *  *  *\n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 * +OU * -GI *  *  *  * -NG\n"
    "P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
    "P-00KI00KY00FU\n"
    "P-00AL\n"
    "+\n";
  const int test1 = computeDiffAfterMoveMulti
    (state1, 
     newMove(newPosition(7,1),newPosition(6,1),PPAWN,PTYPE_EMPTY,false,BLACK));
  // 53の馬がとられる
  CPPUNIT_ASSERT_EQUAL(- PtypeEvalTraits<PBISHOP>::val
		       - PtypeEvalTraits<BISHOP>::val
		       + PtypeEvalTraits<SILVER>::val*2,
		       test1);
  const int test2 = computeDiffAfterMoveMulti
    (state1, 
     newMove(newPosition(8,3),newPosition(8,8),PROOK,PTYPE_EMPTY,false,BLACK));
  // 龍がとられる
  CPPUNIT_ASSERT_EQUAL(- PtypeEvalTraits<PROOK>::val
		       - PtypeEvalTraits<ROOK>::val
		       - PtypeEvalTraits<PKNIGHT>::val
		       + PtypeEvalTraits<KNIGHT>::val,
		       test2);
  const int test3 = computeDiffAfterMoveMulti
    (state1, 
     newMove(newPosition(5,3),newPosition(6,3),PBISHOP,PTYPE_EMPTY,false,BLACK));
  // 66の歩を取れるが馬は取れない
  CPPUNIT_ASSERT_EQUAL(- PtypeEvalTraits<PAWN>::val*2, test3);
  const int test4 = computeDiffAfterMoveMulti
    (state1, 
     newMove(newPosition(5,3),newPosition(6,4),PBISHOP,PAWN,false,BLACK));
  // 64の歩と66の歩を取り合って差引0
  CPPUNIT_ASSERT_EQUAL(0, test4);

  const char *state5 = 
    "P1+NY * +TO *  *  * -OU-KE-KY\n"
    "P2 *  *  *  *  * -GI-KI *  *\n"
    "P3 * +RY * +UM *  * -KI-FU-FU\n"
    "P4 *  * +FU-FU *  *  *  *  *\n"
    "P5 *  * -KE-GI+FU *  * +FU *\n"
    "P6-KE *  * +FU+GI-FU *  * +FU\n"
    "P7 *  * -UM *  *  *  *  *  *\n"
    "P8 *  * +KI *  *  *  *  *  * \n"
    "P9 * +OU *  *  *  *  *  * -NG\n"
    "P+00HI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
    "P-00KI00KY00FU\n"
    "P-00AL\n"
    "-\n";
  const int test5 = computeDiffAfterMoveMulti
    (state5, 
     newMove(newPosition(3,1),newPosition(2,2),KING,PTYPE_EMPTY,false,WHITE));
  // 77の馬がとられる
  CPPUNIT_ASSERT_EQUAL(PtypeEvalTraits<PBISHOP>::val
		       + PtypeEvalTraits<BISHOP>::val,
		       test5);

  const int test6 = computeDiffAfterMoveMulti
    (state5, 
     newMove(newPosition(7,7),newPosition(6,6),PBISHOP,PAWN,false,WHITE));
  // 64の歩と66の歩を取り合って差引0
  CPPUNIT_ASSERT_EQUAL(0, test6);

  const int test7 = computeDiffAfterMoveMulti
    (state5, 
     newMove(newPosition(7,7),newPosition(5,9),PBISHOP,PTYPE_EMPTY,false,WHITE));
  // 65の銀取り
  CPPUNIT_ASSERT_EQUAL(PtypeEvalTraits<SILVER>::val*2, test7);
}

void PieceEvalTest::testComputeDiffAfterTakeBackMulti()
{
  const NumEffectState state1(
    CsaString(
      "P1+NY * +TO *  *  * -OU-KE-KY\n"
      "P2 *  *  *  *  * -GI-KI *  *\n"
      "P3 * +RY *  * +UM * -KI-FU-FU\n"
      "P4 *  * +FU-FU *  *  *  *  *\n"
      "P5 * -KE *  * +FU *  * +FU *\n"
      "P6-KE *  *  * +GI-FU *  * +FU\n"
      "P7 *  * -UM+FU *  *  *  *  *\n"
      "P8 *  *  *  *  *  *  *  *  * \n"
      "P9 * +OU * -GI *  *  *  * -NG\n"
      "P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
      "P-00KI00KY00FU\n"
      "P-00AL\n"
      "+\n").getInitialState());
  const int test1 = PieceEval::
    computeDiffAfterTakeBackMulti<NumEffectState,BLACK>(state1);
  // 53の馬がとられる
  CPPUNIT_ASSERT_EQUAL(- PtypeEvalTraits<PBISHOP>::val
		       - PtypeEvalTraits<BISHOP>::val
		       + PtypeEvalTraits<SILVER>::val*2,
		       test1);
  const int test2 = PieceEval::
    computeDiffAfterTakeBackMulti<NumEffectState,WHITE>(state1);
  // 85桂を取る
  CPPUNIT_ASSERT_EQUAL(PtypeEvalTraits<KNIGHT>::val*2,
		       test2);
}

static void testIsEvalValueConsistent(std::string const& fileName){
  Record rec=CsaFile(fileName).getRecord();
  NumEffectState state(rec.getInitialState());
  const std::vector<osl::Move> moves=rec.getMoves();
  PieceEval pb(state);
  for(unsigned int i=0;i<moves.size();i++)
  {
    const Move move=moves[i];
    const int valWithMove = pb.computeValWithMove(state.getTurn(), state, move);
    const int valWithMoveMulti
      = pb.getVal() 
      + PieceEval::computeDiffAfterMoveMulti(state.getTurn(), state, move);
    ApplyMoveOfTurn::doMove(pb, state, move);
    ApplyMoveOfTurn::doMove(state, move);
    
    const int valAfterMove = pb.computeValWithTakeBackLimited
      (getPlayer(move), state, getTo(move));
    const int valAfterMoveMulti = pb.computeValWithTakeBackMulti
      (getPlayer(move), state);
    if ((! isShortTest)
	&& (valWithMoveMulti != valAfterMoveMulti))
    {
      static int shown=0;
      if (++shown < 2)
      {
	std::cerr << valWithMove << " " << valAfterMove << " "
		  << valWithMoveMulti << " " << valAfterMoveMulti << "\n";
	std::cerr << move << "\n" << state << "\n";
      }
    }
    if (valWithMove != valAfterMove)
    {
	std::cerr << valWithMove << " " << valAfterMove << " "
		  << valWithMoveMulti << " " << valAfterMoveMulti << "\n";
	std::cerr << move << "\n" << state << "\n";
    }
    CPPUNIT_ASSERT_EQUAL(valWithMove, valAfterMove);
    // まだ長い利きがふさがれり，伸びたりした時に一致しない
    // CPPUNIT_ASSERT_EQUAL(valWithMoveMulti, valAfterMoveMulti);
  }
}

void PieceEvalTest::testIsEvalValueConsistent()
{
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  std::string fileName;
  for(int i=0;i<100 && (ifs >> fileName); i++){
    if(fileName == "") 
      break;
    ::testIsEvalValueConsistent("../data/kifdat/" + fileName);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
