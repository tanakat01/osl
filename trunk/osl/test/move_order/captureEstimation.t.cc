#include "osl/move_order/captureEstimation.h"
#include "osl/move_order/moveSorter.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::move_order;

class MoveOrderCaptureEstimationTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MoveOrderCaptureEstimationTest);
  CPPUNIT_TEST(testSort);
  CPPUNIT_TEST_SUITE_END();
public:
  void testSort() 
  { 
    NumEffectState state(CsaString(
			   "P1-KY-KE-GI * -OU * -GI-KE-KY\n"
			   "P2 *  *  *  *  *  * -KI-KA * \n"
			   "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
			   "P4 *  *  *  *  *  *  *  *  * \n"
			   "P5-KI *  *  *  *  *  *  *  * \n"
			   "P6+FU *  *  * +HI *  * +HI * \n"
			   "P7 * +FU+FU+FU+FU+FU+FU+FU+FU\n"
			   "P8 * +KA *  *  *  *  *  *  * \n"
			   "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			   "+\n").getInitialState());

    const Move m1 = newMove(newPosition(2,6), newPosition(2,3), PROOK, 
			    PAWN, true, BLACK);
    const Move m2 = newMove(newPosition(5,6), newPosition(5,3), PROOK, 
			    PAWN, true, BLACK);
    MoveVector moves;
    moves.push_back(m1);
    moves.push_back(m2);
    MoveSorter::sort(moves, CaptureEstimation(state));
    CPPUNIT_ASSERT(moves[0] == m2); 
  }
};

CPPUNIT_TEST_SUITE_REGISTRATION(MoveOrderCaptureEstimationTest);

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
