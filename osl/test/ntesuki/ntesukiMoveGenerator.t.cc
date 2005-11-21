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
  CPPUNIT_TEST(testGetAttackMoves);
  CPPUNIT_TEST_SUITE_END();
public:
  void testGetAttackMoves();
};

extern bool isShortTest;

//-----------------------------------------------------------------------------
// Attack
//-----------------------------------------------------------------------------

void NtesukiMoveGeneratorTest::
testGetAttackMoves()
{
  NtesukiMoveGenerator gam(!isShortTest);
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
  
    NtesukiMoveList moves;
    osl::Position lastTo = Position::STAND();
    
    gam.generate<BLACK>(nState, moves);
    CPPUNIT_ASSERT_EQUAL(size_t(84), moves.size());
    
    int attack_count = 0;
    for (NtesukiMoveList::const_iterator m = moves.begin();
	 m != moves.end(); ++m)
    {
      if (m->isAttack()) attack_count++;
    }
    CPPUNIT_ASSERT_EQUAL(19, attack_count);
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
    NtesukiMoveGenerator gam(!isShortTest);
    
    NtesukiMoveList moves;
    osl::Position lastTo = Position::STAND();
    
    gam.generate<BLACK>(nState, moves);
    CPPUNIT_ASSERT_EQUAL((size_t)90, moves.size());
    
    int attack_count = 0;
    for (NtesukiMoveList::const_iterator m = moves.begin();
	 m != moves.end(); ++m)
    {
      if (m->isAttack()) attack_count++;
    }
    CPPUNIT_ASSERT_EQUAL(28, attack_count);
  }
  {
    SimpleState state = CsaString(
    "P1 *  *  *  *  *  *  * -OU * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  * +FU * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  * +OU *  * -HI * +HI * \n"
    "P+00KI\n"
    "P-00AL\n"
    "+\n").getInitialState();
    NumEffectState nState(state);
    NtesukiMoveGenerator gam(!isShortTest);
    
    NtesukiMoveList moves;
    osl::Position lastTo = Position::STAND();
    
    gam.generate<BLACK>(nState, moves);
    CPPUNIT_ASSERT_EQUAL((size_t)6, moves.size());
    int attack_count  = 0;
    for (NtesukiMoveList::const_iterator m = moves.begin();
	 m != moves.end(); ++m)
    {
      if (m->isAttack()) attack_count++;
    }
    /* all moves are attack moves when under attack */
    CPPUNIT_ASSERT_EQUAL(6, attack_count);
  }
  {
    SimpleState state		      =	CsaString(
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
    NtesukiMoveGenerator gam(!isShortTest);
    
    NtesukiMoveList moves;
      
    gam.generate<BLACK>(nState, moves);
    CPPUNIT_ASSERT_EQUAL((size_t)85, moves.size());

    int attack_count = 0;
    for (NtesukiMoveList::const_iterator m = moves.begin();
	 m != moves.end(); ++m)
    {
      if (m->isAttack()) attack_count++;
    }
    CPPUNIT_ASSERT_EQUAL(20, attack_count);
  }
}

CPPUNIT_TEST_SUITE_REGISTRATION(NtesukiMoveGeneratorTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
