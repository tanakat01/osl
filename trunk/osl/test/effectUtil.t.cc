/* effectUtil.t.cc
 */
#include "osl/effectUtil.h"
#include "osl/numEffectState.h"
#include "osl/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class EffectUtilTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EffectUtilTest);
  CPPUNIT_TEST(testCheapest);
  CPPUNIT_TEST(testPromotable);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCheapest();
  void testPromotable();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EffectUtilTest);

using namespace osl;

void EffectUtilTest::testCheapest()
{
  const char *endGameState =
  "P1+NY * +TO *  *  * -OU-KE-KY\n"
  "P2 *  *  *  *  * -GI-KI *  *\n"
  "P3 * +RY *  * +UM * -KI-FU-FU\n"
  "P4 *  * +FU-FU *  *  *  *  *\n"
  "P5 *  * -KE * +FU *  * +FU *\n"
  "P6-KE *  * +FU+GI-FU *  * +FU\n"
  "P7 *  * -UM *  *  *  *  *  *\n"
  "P8 *  *  *  *  *  *  *  *  * \n"
  "P9 * +OU * -GI *  *  *  * -NG\n"
  "P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
  "P-00KI00KY00FU\n"
  "P-00AL\n"
  "+\n";
  const NumEffectState state(CsaString(endGameState).getInitialState());
  CPPUNIT_ASSERT_EQUAL(state.getPieceOnBoard(newPosition(8,3)),
		       EffectUtil::cheapestPiece
		       (BLACK, state, newPosition(9,3)));
  CPPUNIT_ASSERT_EQUAL(state.getPieceOnBoard(newPosition(9,6)),
		       EffectUtil::cheapestPiece
		       (WHITE, state, newPosition(8,8)));
  CPPUNIT_ASSERT_EQUAL(PIECE_EMPTY,
		       EffectUtil::cheapestPiece
		       (BLACK, state, newPosition(2,8)));
  CPPUNIT_ASSERT_EQUAL(state.getPieceOnBoard(newPosition(3,2)),
		       EffectUtil::cheapestPiece
		       (WHITE, state, newPosition(2,2)));
}

void EffectUtilTest::testPromotable()
{
  const char *endGameState =
  "P1+NY * +TO *  *  * -OU-KE-KY\n"
  "P2 *  *  *  *  * -GI-KI *  *\n"
  "P3 * +RY *  * +UM * -KI-FU-FU\n"
  "P4 *  * +FU-FU *  *  *  *  *\n"
  "P5 *  * -KE * +FU *  * +FU *\n"
  "P6-KE *  * +FU+GI-FU *  * +FU\n"
  "P7 *  * -UM *  *  *  *  *  *\n"
  "P8 *  *  *  *  *  *  *  *  * \n"
  "P9 * +OU * -GI *  *  *  * -NG\n"
  "P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU00FU\n"
  "P-00KI00KY00FU\n"
  "P-00AL\n"
  "+\n";
  const NumEffectState state(CsaString(endGameState).getInitialState());
  CPPUNIT_ASSERT_EQUAL(PIECE_EMPTY,
		       EffectUtil::promotablePiece
		       (BLACK, state, newPosition(9,3)));
  CPPUNIT_ASSERT_EQUAL(state.getPieceOnBoard(newPosition(9,6)),
		       EffectUtil::promotablePiece
		       (WHITE, state, newPosition(8,8)));
  CPPUNIT_ASSERT_EQUAL(state.getPieceOnBoard(newPosition(7,4)),
		       EffectUtil::promotablePiece
		       (BLACK, state, newPosition(7,3)));
  CPPUNIT_ASSERT_EQUAL(state.getPieceOnBoard(newPosition(7,5)),
		       EffectUtil::promotablePiece
		       (WHITE, state, newPosition(6,7)));
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
