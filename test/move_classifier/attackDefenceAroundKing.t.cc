#include "osl/record/record.h"
#include "osl/record/csa.h"
#include "osl/record/csaString.h"
#include "osl/category/categoryEnv.h"
#include <iostream>
#include <fstream>

#include "osl/neighboring25.h"
#include "osl/move_classifier/attackDefenceAroundKing.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

//#include "osl/move_classifier/moveAdaptor.h"
//#include "osl/move_action/store.h"
//#include "osl/move_generator/allMoves.h"
//#include "osl/moveVector.h"

using namespace osl;
using namespace osl::category;
//using namespace osl::move_action;
//using namespace osl::move_generator;
//using namespace osl::move_classifier;

class AttackDefenceAroundKingTest : public CppUnit::TestFixture 
{
  SimpleState state;
  CPPUNIT_TEST_SUITE (AttackDefenceAroundKingTest);
  CPPUNIT_TEST (test25White);
  CPPUNIT_TEST (test25Black);
  CPPUNIT_TEST (testAttackBlackKing);
  CPPUNIT_TEST (testAttackWhiteKing);
  CPPUNIT_TEST (testDefenceBlackKing);
  CPPUNIT_TEST (testDefenceWhiteKing);
  CPPUNIT_TEST_SUITE_END ();
  void setup ();
public:
  void test25White ();
  void test25Black ();
  void testAttackBlackKing ();
  void testAttackWhiteKing ();
  void testDefenceBlackKing ();
  void testDefenceWhiteKing ();
};

void
AttackDefenceAroundKingTest::setup ()
{
}

void
AttackDefenceAroundKingTest::test25White ()
{
  state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * -FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE * +FU * +GI *  *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9+OU *  * -GI * -KA *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"-\n"
).getInitialState();

  // Attack to Black King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, PBISHOP),
				  newPosition(7,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, BISHOP),
				   newPosition(6,7),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, BISHOP),
				   newPosition(4,9),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, ROOK),
				   newPosition(5,9),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(8,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,6),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,5),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,4),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,5),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
				   newPosition(8,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
				   newPosition(8,6),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(8,6),newPosition(9,9)));

  // Defence for White King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(2,2),newPosition(4,1)));

  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(2,2),newPosition(4,1)));

  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(4,4),newPosition(4,1)));
  
  // Defence for Black King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				   newPosition(8,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				   newPosition(8,6),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				   newPosition(6,6),newPosition(9,9)));
  
  // Attack for White King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				  newPosition(4,4),newPosition(4,1)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, BISHOP),
				  newPosition(6,5),newPosition(4,1)));
}

void
AttackDefenceAroundKingTest::test25Black ()
{
  state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * -FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * +FU+GI *  *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI * -KA *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"+\n"
).getInitialState();

  // Attack to Black King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, PBISHOP),
				  newPosition(7,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, BISHOP),
				   newPosition(6,7),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, BISHOP),
				   newPosition(4,9),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, ROOK),
				   newPosition(5,9),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(8,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,6),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,5),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,4),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, KNIGHT),
				   newPosition(7,5),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
				   newPosition(8,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
				   newPosition(8,6),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(8,6),newPosition(9,9)));

  // Defence for White King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(2,2),newPosition(4,1)));

  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(2,2),newPosition(4,1)));

  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (WHITE, GOLD),
		  newPosition(4,4),newPosition(4,1)));
  
  // Defence for Black King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				   newPosition(8,7),newPosition(9,9)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				   newPosition(8,6),newPosition(9,9)));
  CPPUNIT_ASSERT (!Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				   newPosition(6,6),newPosition(9,9)));
  
  // Attack for White King
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, GOLD),
				  newPosition(4,4),newPosition(4,1)));
  CPPUNIT_ASSERT (Neighboring25::
		  hasEffectToNeighboring25 (state,newPtypeO (BLACK, BISHOP),
				  newPosition(6,5),newPosition(4,1)));
}

using namespace osl::move_classifier;

void
AttackDefenceAroundKingTest::testAttackBlackKing ()
{
  state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * +FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * -FU+GI *  *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI * -KA *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"-\n"
).getInitialState();

  Move move1 = newMove (newPosition (6,7),newPosition (7,7),
			PBISHOP, PTYPE_EMPTY, false, WHITE);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<BLACK>::isMember(state, move1));

  Move move2 = newMove (newPosition (6,6),newPosition (6,7),
			PAWN, PTYPE_EMPTY, true, WHITE);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<BLACK>::isMember(state, move2));

  Move move3 = newMove (newPosition (1,9),newPosition (2,9),
			PSILVER, PTYPE_EMPTY, false, WHITE);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<BLACK>::isMember(state, move3));

  Move move4 = newDrop (newPosition (8,6), GOLD, WHITE);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<BLACK>::isMember(state, move4));

  Move move5 = newDrop (newPosition (8,5), GOLD, WHITE);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<BLACK>::isMember(state, move5));
}

void
AttackDefenceAroundKingTest::testAttackWhiteKing ()
{
  state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * +FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * -FU+GI *  *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI * -KA *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"+\n"
).getInitialState();

  Move move1 = newMove (newPosition (2,5),newPosition (2,4),
			PAWN, PTYPE_EMPTY, false, BLACK);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move1));

  Move move2 = newMove (newPosition (8,1),newPosition (4,1),
			PROOK, PAWN, false, BLACK);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move2));

  Move move3 = newMove (newPosition (5,6),newPosition (4,5),
			SILVER, PTYPE_EMPTY, false, BLACK);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<WHITE>::isMember(state, move3));

  Move move4 = newDrop (newPosition (2,2), GOLD, BLACK);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move4));

  Move move5 = newDrop (newPosition (1,8), ROOK, BLACK);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<WHITE>::isMember(state, move5));

}

void
AttackDefenceAroundKingTest::testDefenceBlackKing ()
{
  state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * +FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * -FU+GI *  *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI * -KA *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"+\n"
).getInitialState();

  Move move1 = newMove (newPosition (5,6),newPosition (6,7),
			SILVER, PTYPE_EMPTY, false, BLACK);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<BLACK>::isMember(state, move1));

  Move move2 = newMove (newPosition (6,6),newPosition (6,7),
			PAWN, PTYPE_EMPTY, false, BLACK);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<BLACK>::isMember(state, move2));

  Move move3 = newDrop (newPosition (8,8), GOLD, BLACK);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<BLACK>::isMember(state, move3));

  Move move4 = newDrop (newPosition (8,8), LANCE, BLACK);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<BLACK>::isMember(state, move4));

  Move move5 = newDrop (newPosition (9,7), LANCE, BLACK);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<BLACK>::isMember(state, move5));
}

void
AttackDefenceAroundKingTest::testDefenceWhiteKing ()
{
  state=CsaString(
"P1+NY+RY *  *  * -FU-OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * -FU *  *  *  * -KI-FU-FU\n"
"P4 * +FU * +FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6+KE *  * -FU+GI *  *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  * +FU *  *  *  *  *  * \n"
"P9 * +OU * -GI * -KA *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"-\n"
).getInitialState();

  Move move1 = newMove (newPosition (1,1),newPosition (1,2),
			LANCE, PTYPE_EMPTY, false, WHITE);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move1));

  Move move2 = newMove (newPosition (3,3),newPosition (4,3),
			GOLD, PTYPE_EMPTY, false, WHITE);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move2));

  Move move3 = newMove (newPosition (1,3),newPosition (1,4),
			PAWN, PTYPE_EMPTY, false, WHITE);
  CPPUNIT_ASSERT(!AttackDefenceAroundKing<WHITE>::isMember(state, move3));

  Move move4 = newDrop (newPosition (4,3), GOLD, WHITE);
  CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move4));

  // for open moves
  //Move move5 = newDrop (newPosition (7,1), GOLD, WHITE);
  //CPPUNIT_ASSERT(AttackDefenceAroundKing<WHITE>::isMember(state, move5));
}

CPPUNIT_TEST_SUITE_REGISTRATION(AttackDefenceAroundKingTest);
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
