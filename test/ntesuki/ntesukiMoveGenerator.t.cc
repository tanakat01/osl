#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>

using namespace osl;
using namespace osl::ntesuki;

class NtesukiMoveGeneratorTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(NtesukiMoveGeneratorTest);
  CPPUNIT_TEST(testGetAllAttackMoves);
  CPPUNIT_TEST(testGetAttackMoves);
  CPPUNIT_TEST(testGetMultipleAttackMoves);
  CPPUNIT_TEST(testGetLimitedAttackMoves);
  CPPUNIT_TEST(testGetNoMoves);
  CPPUNIT_TEST(testGetAllDefenseMoves);
  CPPUNIT_TEST(testGetDefenseMoves);
  CPPUNIT_TEST(testGetTakeBackMoves);
  CPPUNIT_TEST(testGetPawnDefenseMoves);
  CPPUNIT_TEST(testGetTakeBackPawnDropMoves);
  CPPUNIT_TEST_SUITE_END();
public:
  void testGetAllAttackMoves();
  void testGetAttackMoves();
  void testGetMultipleAttackMoves();
  void testGetLimitedAttackMoves();
  void testGetNoMoves();
  void testGetAllDefenseMoves();
  void testGetDefenseMoves();
  void testGetTakeBackMoves();
  void testGetPawnDefenseMoves();
  void testGetTakeBackPawnDropMoves();
};

extern bool isShortTest;

static bool
checkIfValid(NumEffectState const& nState, Move const& move)
{
  if (isShortTest)
    return nState.isAlmostValidMove<false>(move);
  else
    return nState.isAlmostValidMove<true>(move);
}

//-----------------------------------------------------------------------------
// Attack
//-----------------------------------------------------------------------------

void NtesukiMoveGeneratorTest::
testGetAllAttackMoves()
{
  GetAllAttackMoves gam(!isShortTest);

  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  NumEffectState nState(state);

  {
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();
    const int passLeft = 1;

    gam.generate<BLACK>(nState, moves, lastTo, passLeft);
    CPPUNIT_ASSERT(moves.size() == 84);
  }

  {
    const int passLeft = 0;
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();

    gam.generate<BLACK>(nState, moves, lastTo, passLeft);
    CPPUNIT_ASSERT(moves.size() == 5);
  }
}

void NtesukiMoveGeneratorTest::
testGetAttackMoves()
{
  GetAttackMoves gam(!isShortTest);
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
    NumEffectState nState(state);
  
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      const int passLeft = 1;
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 19);
    }
    
    {
      const int passLeft = 0;
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 5);
    }
  }
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  * +HI * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
    NumEffectState nState(state);
    GetAttackMoves gam(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      const int passLeft = 1;
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 28);
    }
    
    {
      const int passLeft = 0;
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 5);
    }
  }
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  * +FU  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
    NumEffectState nState(state);
    GetAttackMoves gam(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      const int passLeft = 1;
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 20);
    }
    
    {
      const int passLeft = 0;
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 5);
    }
  }
}

void NtesukiMoveGeneratorTest::
testGetMultipleAttackMoves()
{
  GetMultipleAttackMoves gam(!isShortTest);
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
    NumEffectState nState(state);

    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      const int passLeft = 1;
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 41);
    }
    
    {
      const int passLeft = 0;
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gam.generate<BLACK>(nState, moves, lastTo, passLeft);
      CPPUNIT_ASSERT(moves.size() == 5);
    }
  }
}

void NtesukiMoveGeneratorTest::
testGetLimitedAttackMoves()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  NumEffectState nState(state);
  GetLimitedAttackMoves gam(!isShortTest);

  {
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();
    const int passLeft = 1;

    gam.generate<BLACK>(nState, moves, lastTo, passLeft);
    CPPUNIT_ASSERT(moves.size() == 11);
  }

  {
    const int passLeft = 0;
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();

    gam.generate<BLACK>(nState, moves, lastTo, passLeft);
    CPPUNIT_ASSERT(moves.size() == 5);
  }
}

//-----------------------------------------------------------------------------
// Defense
//-----------------------------------------------------------------------------

void NtesukiMoveGeneratorTest::
testGetNoMoves()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
  NumEffectState nState(state);
  GetNoMoves gdm(!isShortTest);

  {
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();

    gdm.generate<WHITE>(nState, moves, lastTo);
    CPPUNIT_ASSERT(moves.size() == 0);
  }
}

void NtesukiMoveGeneratorTest::
testGetAllDefenseMoves()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
  NumEffectState nState(state);
  GetAllDefenseMoves gdm(!isShortTest);

  {
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();

    gdm.generate<WHITE>(nState, moves, lastTo);
    CPPUNIT_ASSERT(moves.size() == 5 + 78 * 4 + 70 + 70 + 61);
  }
}

void NtesukiMoveGeneratorTest::
testGetDefenseMoves()
{
  /*
   * - 取り返す手
   * - 自玉付近に利きをつける手
   */
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  * -KI * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P-00KI\n"
    "P+00AL\n"
    "-\n").getInitialState();
  NumEffectState nState(state);
  GetDefenseMoves gdm(!isShortTest);

  {
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();

    gdm.generate<WHITE>(nState, moves, lastTo);
    CPPUNIT_ASSERT(moves.size() == 24);
  }
  {
    osl::MoveVector moves;
    osl::Position lastTo(2, 6);

    gdm.generate<WHITE>(nState, moves, lastTo);
    CPPUNIT_ASSERT(moves.size() == 25);
  }
}

void NtesukiMoveGeneratorTest::
testGetTakeBackMoves()
{
  SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +KI * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
  NumEffectState nState(state);
  GetTakeBackMoves gdm(!isShortTest);

  {
    osl::MoveVector moves;
    osl::Position lastTo = Position::STAND();

    gdm.generate<WHITE>(nState, moves, lastTo);
    CPPUNIT_ASSERT(moves.size() == 0);
  }
  {
    osl::MoveVector moves;
    osl::Position lastTo(2, 2);

    gdm.generate<WHITE>(nState, moves, lastTo);
    CPPUNIT_ASSERT(moves.size() == 1);
  }
}

void NtesukiMoveGeneratorTest::
testGetPawnDefenseMoves()
{
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3-FU *  *  *  *  * -FU *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
    NumEffectState nState(state);
    GetPawnDefenseMoves gdm(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gdm.generate<WHITE>(nState, moves, lastTo);
      CPPUNIT_ASSERT(moves.size() == 54);
    }
  }
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -KE-KY\n"
    "P2-KY *  * +HI *  * -KI-OU * \n"
    "P3 * +TO *  * -FU * -GI-FU * \n"
    "P4-FU *  * -KI *  * -FU * -FU\n"
    "P5 * -KE *  * +FU * +FU+FU * \n"
    "P6+FU * +FU+FU * +GI *  * +FU\n"
    "P7 * -FU * -TO * +OU *  *  * \n"
    "P8 *  *  *  *  *  * +GI+HI * \n"
    "P9+KY-KI *  *  * +FU * +KE+KY \n"
    "P+00FU\n"
    "P+00FU\n"
    "P+00KE\n"
    "P-00GI\n"
    "P-00KI\n"
    "P-00KA\n"
    "P+00KA\n"
    "+\n").getInitialState();
    NumEffectState nState(state);
    GetPawnDefenseMoves gdm(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gdm.generate<BLACK>(nState, moves, lastTo);
      for (unsigned int i = 0; i < moves.size(); ++i)
      {
	CPPUNIT_ASSERT(checkIfValid(nState, moves[i]));
      }
      CPPUNIT_ASSERT(moves.size() == 4);
    }
  }
}

void NtesukiMoveGeneratorTest::
testGetTakeBackPawnDropMoves()
{
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3-FU *  *  *  *  * -FU *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
    NumEffectState nState(state);
    GetTakeBackPawnDropMoves gdm(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gdm.generate<WHITE>(nState, moves, lastTo);
      CPPUNIT_ASSERT(moves.size() == 54);
    }
  }
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  * +KI * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
    "P6+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  *  *  *  *  * \n"
    "P+00KI\n"
    "P-00AL\n"
    "-\n").getInitialState();
    NumEffectState nState(state);
    GetTakeBackPawnDropMoves gdm(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position::STAND();
      
      gdm.generate<WHITE>(nState, moves, lastTo);
      CPPUNIT_ASSERT(moves.size() == 0);
    }
    {
      osl::MoveVector moves;
      osl::Position lastTo(2, 2);
      
      gdm.generate<WHITE>(nState, moves, lastTo);
      CPPUNIT_ASSERT(moves.size() == 1);
    }
  }
  {
    SimpleState state=CsaString(
    "P1 *  *  *  *  *  *  * -KE-KY\n"
    "P2-KY *  * +HI *  * -KI-OU * \n"
    "P3 * +TO *  * -FU * -GI-FU * \n"
    "P4-FU *  * -KI *  * -FU * -FU\n"
    "P5 * -KE *  * +FU * +FU+FU * \n"
    "P6+FU * +FU+FU * +GI *  * +FU\n"
    "P7 * -FU * -TO * +OU *  *  * \n"
    "P8 *  *  *  *  *  * +GI+HI * \n"
    "P9+KY-KI *  *  * +FU * +KE+KY \n"
    "P+00FU\n"
    "P+00FU\n"
    "P+00KE\n"
    "P-00GI\n"
    "P-00KI\n"
    "P-00KA\n"
    "P+00KA\n"
    "+\n").getInitialState();
    NumEffectState nState(state);
    GetTakeBackPawnDropMoves gdm(!isShortTest);
    
    {
      osl::MoveVector moves;
      osl::Position lastTo = Position(3, 4);
      
      gdm.generate<BLACK>(nState, moves, lastTo);
      for (unsigned int i = 0; i < moves.size(); ++i)
      {
	CPPUNIT_ASSERT(checkIfValid(nState, moves[i]));
      }
      CPPUNIT_ASSERT(moves.size() == 5);
    }
  }
}

void NtesukiMoveGeneratorTest::
testGetTakeBackPawnDropMoves()
{
  CsaFile file("../data/grimbergen_testset/test12.csa");
  SimpleState state = file.getInitialState ();
  const osl::vector<Move> moves=file.getRecord().getMoves();
  HashEffectState hState(state);
  
}


CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiMoveGeneratorTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
