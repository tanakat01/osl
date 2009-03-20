/* mobilityTable.t.cc
 */
#include "osl/mobility/mobilityTable.h"
#include "osl/record/csaString.h"
#include <iostream>

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class MobilityTableTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(MobilityTableTest);
  CPPUNIT_TEST(testCount);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCount();
};

CPPUNIT_TEST_SUITE_REGISTRATION(MobilityTableTest);

using namespace osl;
using namespace osl::mobility;

void MobilityTableTest::testCount()
{
  {
    SimpleState sState=
      CsaString(
		"P1+NY+TO *  *  *  * -OU-KE-KY\n"
		"P2 *  *  *  *  * -GI-KI *  *\n"
		"P3 * +RY *  * +UM * -KI-FU-FU\n"
		"P4 *  * +FU-FU *  *  *  *  *\n"
		"P5 *  * -KE * +FU *  * +FU *\n"
		"P6+KE *  * +FU+GI-FU *  * +FU\n"
		"P7 *  * -UM *  *  *  *  *  *\n"
		"P8 *  *  *  *  *  *  *  *  * \n"
		"P9 * +OU * -GI *  *  *  * -NG\n"
		"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
		"P-00KI00KY00FU00FU\n"
		"P-00AL\n"
		"+\n"
		).getInitialState();
    NumEffectState state(sState);
    MobilityTable mt(state);
    for(int num=32;num<=39;num++){
      if(state.getPieceOf(num).position()==Position(1,2)){
	// 11 KY
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[UL][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[UR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[DL][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[DR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[U][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[L][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[R][num]);
	CPPUNIT_ASSERT_EQUAL(Position(1,3),mt[D][num]);
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(D,Position(1,3)));
      }
      else if(state.getPieceOf(num).position()==Position(9,1)){
	// 99 NY
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[UL][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[UR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[DL][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[DR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[U][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[L][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[R][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[D][num]);
      }
      else if(state.getPieceOf(num).position()==Position(5,3)){
	// 53 го
	CPPUNIT_ASSERT_EQUAL(Position(7,1),mt[UL][num]);
	CPPUNIT_ASSERT_EQUAL(Position(4,2),mt[UR][num]);
	CPPUNIT_ASSERT_EQUAL(Position(6,4),mt[DL][num]);
	CPPUNIT_ASSERT_EQUAL(Position(1,7),mt[DR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[U][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[L][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[R][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[D][num]);
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(UR,Position(4,2)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(UL,Position(7,1)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(DL,Position(6,4)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(DR,Position(1,7)));
      }
      else if(state.getPieceOf(num).position()==Position(7,7)){
	// 77 го
	CPPUNIT_ASSERT_EQUAL(Position(9,5),mt[UL][num]);
	CPPUNIT_ASSERT_EQUAL(Position(6,6),mt[UR][num]);
	CPPUNIT_ASSERT_EQUAL(Position(9,9),mt[DL][num]);
	CPPUNIT_ASSERT_EQUAL(Position(5,9),mt[DR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[U][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[L][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[R][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[D][num]);
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(UL,Position(9,5)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(UR,Position(6,6)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(DL,Position(9,9)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(DR,Position(5,9)));
      }
      else if(state.getPieceOf(num).position()==Position(8,3)){
	// 83 н╣
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[UL][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[UR][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[DL][num]);
	CPPUNIT_ASSERT_EQUAL(Position::STAND(),mt[DR][num]);
	CPPUNIT_ASSERT_EQUAL(Position(8,1),mt[U][num]);
	CPPUNIT_ASSERT_EQUAL(Position(9,3),mt[L][num]);
	CPPUNIT_ASSERT_EQUAL(Position(5,3),mt[R][num]);
	CPPUNIT_ASSERT_EQUAL(Position(8,9),mt[D][num]);
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(U,Position(8,1)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(L,Position(9,3)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(R,Position(5,3)));
	CPPUNIT_ASSERT_EQUAL((unsigned char)(1<<(num-32)),mt.getMask(D,Position(8,9)));
      }
    }
  }
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
