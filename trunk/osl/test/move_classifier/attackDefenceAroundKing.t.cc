#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_action/store.h"
#include "osl/move_generator/allMoves.h"
#include "osl/record/record.h"
#include "osl/record/csa.h"
#include "osl/record/csaString.h"
#include "osl/moveVector.h"
#include "osl/numEffectState.h"
#include "osl/doUndoMoveLock.h"
#include <iostream>
#include <fstream>

#include "osl/move_classifier/neighboring25.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>


using namespace osl;
using namespace osl::move_action;
using namespace osl::move_generator;
using namespace osl::move_classifier;
typedef osl::NumEffectState test_state_t;

class NeighboringTest : public CppUnit::TestFixture 
{
  SimpleState state;
  CPPUNIT_TEST_SUITE (NeighboringTest);
  CPPUNIT_TEST (test25White);
  CPPUNIT_TEST (test25Black);
  CPPUNIT_TEST_SUITE_END ();
  void setup ();
public:
  void test25White ();
  void test25Black ();
};

void
NeighboringTest::setup ()
{
}

void
NeighboringTest::test25White ()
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
NeighboringTest::test25Black ()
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

CPPUNIT_TEST_SUITE_REGISTRATION(NeighboringTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
