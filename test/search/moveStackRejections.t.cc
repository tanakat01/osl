#include "osl/record/csaString.h"
#include "osl/search/moveStackRejections.h"
#include "osl/apply_move/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <boost/foreach.hpp>

using namespace osl;
using namespace osl::search;

class MoveStackRejectionsTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MoveStackRejectionsTest);
  CPPUNIT_TEST(testProbe);
  CPPUNIT_TEST(testBug20110212);
  CPPUNIT_TEST_SUITE_END();
public:
  void testProbe();
  void testBug20110212();
};

CPPUNIT_TEST_SUITE_REGISTRATION(MoveStackRejectionsTest);

void MoveStackRejectionsTest::testProbe()
{
  {
    // 駒損ループの権利を相手に与えるように見えるが，実はその手が存在しない
    NumEffectState state(CsaString(
				   "P1-GI-KE *  * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU *  *  *  *  * -KY\n"
				   "P4 * -KY *  * +FU *  * -UM-FU\n"
				   "P5 *  *  * -KI * -HI-FU *  * \n"
				   "P6 *  * +KE+RY * +KY *  * +KE\n"
				   "P7+FU+FU+FU+FU * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI * +OU *  *  *  * \n"
				   "P9+KY * +GI *  * +KI+GI *  * \n"
				   "P-00FU\n"
				   "-\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(6,5),Square(7,5),GOLD,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,0,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,6),Square(5,5),PROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,1,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,4),PAWN,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,2,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,5),Square(6,4),PROOK,PAWN,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,3,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      // PROOKは6,6に戻れない
      Move m(Square(7,5),Square(6,5),GOLD,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,4,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
  }
  {
    // 駒損ループの権利を相手に与えるように見え，その時点ではできそうにないが，実はその手が存在する　
    NumEffectState state(CsaString(
				   "P1-GI-KE *  * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU *  *  *  *  * -KY\n"
				   "P4 * -KY *  * +FU *  * -UM-FU\n"
				   "P5 *  * -KI *  * -HI-FU *  * \n"
				   "P6 *  * +KE+RY * +KY *  * +KE\n"
				   "P7+FU+FU+FU+FU * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI * +OU *  *  *  * \n"
				   "P9+KY * +GI *  * +KI+GI *  * \n"
				   "P-00FU\n"
				   "-\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(7,5),Square(6,5),GOLD,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,0,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,6),Square(5,5),PROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,1,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,4),PAWN,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,2,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,5),Square(6,4),PROOK,PAWN,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,3,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      // PROOKは6,6に戻れる
      Move m(Square(6,5),Square(7,5),GOLD,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((MoveStackRejections::probe<WHITE>(state,history,4,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
  }
  {
    // 駒損をして，ループする権利を相手に与える
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU-FU *  *  *  * -KY\n"
				   "P4 * -KY *  * +FU *  * -UM-FU\n"
				   "P5 *  *  *  *  * -HI-FU *  * \n"
				   "P6 *  * +KE *  * +KY *  * +KE\n"
				   "P7+FU+FU+FU+FU * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI * +OU *  * +HI * \n"
				   "P9+KY * +GI *  * +KI+GI *  * \n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(5,4),Square(5,3),PPAWN,PTYPE_EMPTY,true,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,2),Square(5,3),SILVER,PPAWN,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,4),PAWN,BLACK);
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
    }
  }
  {
    // 相手のパス後に元からいける所に行く
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU-FU *  *  *  * -KY\n"
				   "P4 * -KY *  * +FU+GI * -UM-FU\n"
				   "P5 *  *  *  *  * -HI-FU *  * \n"
				   "P6 *  * +KE *  * +KY *  * +KE\n"
				   "P7+FU+FU+FU+FU * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI * +OU *  * +HI * \n"
				   "P9+KY *  *  *  * +KI+GI *  * \n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(4,4),Square(4,3),PSILVER,PTYPE_EMPTY,true,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,3,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m=Move::PASS(WHITE);
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(4,3),Square(5,3),PSILVER,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
    }
  }
  {
    // 敵味方往復中に，元からいけるところに一手はさむ
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU *  * -FU *  *  *  * -KY\n"
				   "P4 * -KY-FU * +FU+GI * -UM-FU\n"
				   "P5 *  *  *  *  * -HI-FU *  * \n"
				   "P6 *  * +KE *  * +KY *  * +KE\n"
				   "P7+FU+FU+FU+FU * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI * +OU *  * +HI * \n"
				   "P9+KY *  *  *  * +KI+GI *  * \n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(4,4),Square(3,3),SILVER,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,2),Square(7,3),SILVER,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,4),Square(5,3),PPAWN,PTYPE_EMPTY,true,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(7,3),Square(6,2),SILVER,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,3,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(3,3),Square(4,4),SILVER,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
    }
  }
  {
    // 歩を交換して元からいけるところにいく
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU-FU *  *  *  * -KY\n"
				   "P4 * -KY *  * +FU *  * -UM-FU\n"
				   "P5 *  *  *  *  * -HI-FU *  * \n"
				   "P6 *  * +KE *  * +KY *  * +KE\n"
				   "P7+FU+FU+FU *  * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI+HI+OU *  *  *  * \n"
				   "P9+KY * +GI *  * +KI+GI *  * \n"
				   "P+00FU\n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(6,4),PAWN,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,3),Square(6,4),PAWN,PAWN,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,8),Square(6,4),ROOK,PAWN,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,3),PAWN,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,3,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,4),Square(6,5),ROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
    }
  }
  {
    // 元々一手でいけないところに行くのは可
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU-FU *  *  *  * -KY\n"
				   "P4 * -KY *  *  *  *  * -UM-FU\n"
				   "P5 *  *  * +FU * -HI-FU *  * \n"
				   "P6 *  * +KE+HI * +KY *  * +KE\n"
				   "P7+FU+FU+FU * +FU+FU+FU+FU+FU\n"
				   "P8 * +KA+KI * +OU *  *  *  * \n"
				   "P9+KY * +GI *  * +KI+GI *  * \n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    history.push(Move());
    {
      Move m(Square(6,6),Square(5,6),ROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(2,4),Square(2,3),PBISHOP,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,6),Square(5,4),ROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(2,3),Square(2,4),PBISHOP,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((MoveStackRejections::probe<WHITE>(state,history,3,m,-1,0)));
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,3,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,4),Square(6,4),ROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
    }
  }
  {
    // 角交換で派手だが元々いけるところ
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU-FU *  *  *  * -KY\n"
				   "P4 * -KY *  *  *  *  *  * -FU\n"
				   "P5 *  *  * +FU * -HI-FU *  * \n"
				   "P6 *  * +FU *  * +KY *  * +KE\n"
				   "P7+FU+FU *  * +FU+FU+FU+FU+FU\n"
				   "P8 *  * +KI+HI+OU *  *  *  * \n"
				   "P9+KY+KE+GI *  * +KI+GI *  * \n"
				   "P+00KA\n"
				   "P-00KA\n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(8,8),BISHOP,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(3,3),BISHOP,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(8,8),Square(7,7),BISHOP,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(3,3),Square(7,7),PBISHOP,BISHOP,true,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,3,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(8,9),Square(7,7),KNIGHT,PBISHOP,false,BLACK);
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
    }
  }
  {
    // progress2/01.csa
    NumEffectState state(CsaString(
				   "P1-KY+HI * +KA *  *  * -KE-KY\n"
				   "P2 *  * -KI-FU *  *  *  *  * \n"
				   "P3-KE-KI-OU * +UM-GI-FU+FU-FU\n"
				   "P4 * -GI *  * -FU *  * -FU * \n"
				   "P5-FU *  *  *  * +GI *  *  * \n"
				   "P6 * +FU-FU *  *  *  *  *  * \n"
				   "P7+FU *  *  *  *  * +FU * +FU\n"
				   "P8+KY+KI+KI *  *  *  *  *  * \n"
				   "P9+OU+KE *  *  *  *  * +KE+KY\n"
				   "P+00FU\n"
				   "P-00HI00GI00FU00FU00FU00FU00FU\n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    {
      Move m(Square(7,4),PAWN,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(7,3),Square(7,4),KING,PAWN,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,1),Square(7,2),PBISHOP,GOLD,true,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,3),ROOK,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,3,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(5,3),Square(6,3),PBISHOP,ROOK,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,4,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(7,4),Square(7,5),KING,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,5,m,1,1)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,3),Square(5,3),PBISHOP,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,6,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(7,5),Square(7,4),KING,PTYPE_EMPTY,false,WHITE);
      CPPUNIT_ASSERT((MoveStackRejections::probe<WHITE>(state,history,7,m,1,2)));
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,2,m,1,2)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
  }
  {
    // 一手パスもrejectする? -> しない
    NumEffectState state(CsaString(
				   "P1-GI-KE-KI * -KE-TO-TO-TO-OU\n"
				   "P2 *  *  * -GI *  *  * -TO-KI\n"
				   "P3-FU * -FU-FU *  *  *  * -KY\n"
				   "P4 * -KY *  * +FU *  * -UM-FU\n"
				   "P5 *  *  *  *  * -HI-FU *  * \n"
				   "P6 *  * +KE *  * +KY *  * +KE\n"
				   "P7+FU+FU+FU *  * +FU+FU+FU+FU\n"
				   "P8 * +KA+KI+HI+OU *  *  *  * \n"
				   "P9+KY * +GI *  * +KI+GI *  * \n"
				   "P+00FU\n"
				   "+\n").getInitialState());
    MoveStack history;
    history.push(Move());
    history.push(Move());
    {
      Move m(Square(6,4),PAWN,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,0,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,3),Square(6,4),PAWN,PAWN,false,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,1,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,8),Square(6,4),ROOK,PAWN,false,BLACK);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,2,m,-1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,3),PAWN,WHITE);
      CPPUNIT_ASSERT((!MoveStackRejections::probe<WHITE>(state,history,3,m,1,0)));
      ApplyMoveOfTurn::doMove(state, m);    
      history.push(m);
    }
    {
      Move m(Square(6,4),Square(6,8),ROOK,PTYPE_EMPTY,false,BLACK);
      CPPUNIT_ASSERT((MoveStackRejections::probe<BLACK>(state,history,4,m,1,0)));
      CPPUNIT_ASSERT((!MoveStackRejections::probe<BLACK>(state,history,5,m,-1,0)));
    }
  }
}

void MoveStackRejectionsTest::testBug20110212()
{
  NumEffectState state(CsaString(
			 "P1-KY-KE-GI * -OU-KI-GI-KE-KY\n"
			 "P2 *  *  *  * -HI *  * -KA * \n"
			 "P3-FU+FU-FU-FU-FU-FU-FU-FU-FU\n"
			 "P4 *  *  *  *  *  *  *  *  * \n"
			 "P5 *  *  *  *  *  *  *  *  * \n"
			 "P6 * +HI *  *  *  *  *  *  * \n"
			 "P7+FU * +FU+FU+FU+FU+FU+FU+FU\n"
			 "P8 * +KA *  *  *  *  *  *  * \n"
			 "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			 "P+00KI00FU\n"
			 "+\n"
			 ).getInitialState());
  MoveStack history;
  CArray<Move,4> moves = {{
      Move(Square(8,3),Square(8,2),PPAWN,PTYPE_EMPTY,true,BLACK), // +8382TO

      Move(Square(7,1),Square(8,2),SILVER,PPAWN,false,WHITE), // -7182GI
      Move(Square(8,4),PAWN,BLACK),			      // +0084FU
      Move::PASS(WHITE),				      // pass
    }};
  BOOST_FOREACH(Move move, moves) {
    history.push(move);
    ApplyMoveOfTurn::doMove(state, move);
  }
  Move m83to(Square(8,4),Square(8,3),PPAWN,PTYPE_EMPTY,true,BLACK);
  for (int i=-1024; i<=1024; ++i)
    CPPUNIT_ASSERT(! MoveStackRejections::probe<BLACK>(state,history,4,m83to,0,i));
  
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
