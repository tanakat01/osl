#include "osl/utility/indirectEffect.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

using namespace osl;
using namespace osl::utility;

class IndirectEffectTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(IndirectEffectTest);
  CPPUNIT_TEST(testZero);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST(testPile);
  CPPUNIT_TEST_SUITE_END();
public:
  void testZero();
  void testOne();
  void testPile();
};

CPPUNIT_TEST_SUITE_REGISTRATION(IndirectEffectTest);

void IndirectEffectTest::testZero()
{
  NumEffectState state(CsaString(
			 "P1-KY-KE-GI * +OU * -GI-KE * \n"
			 "P2 * -HI-KI *  *  * -KI-KA * \n"
			 "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
			 "P4 *  *  *  *  *  *  *  *  * \n"
			 "P5 *  *  *  * -KY *  *  *  * \n"
			 "P6 *  *  *  *  *  *  *  *  * \n"
			 "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
			 "P8 * +KA+KI *  *  * +KI+HI * \n"
			 "P9+KY+KE+GI * -OU * +GI+KE+KY\n"
			 "+\n").getInitialState());
  CPPUNIT_ASSERT_EQUAL(0, IndirectEffect::count(state, WHITE, 
						newPosition(5,2)));
  CPPUNIT_ASSERT_EQUAL(0, IndirectEffect::count(state, BLACK, 
						newPosition(5,2)));
  CPPUNIT_ASSERT_EQUAL(0, IndirectEffect::count(state, BLACK, 
						newPosition(6,6)));
  CPPUNIT_ASSERT_EQUAL(0, IndirectEffect::count(state, BLACK, 
						newPosition(7,6)));
  CPPUNIT_ASSERT_EQUAL(0, IndirectEffect::count(state, BLACK,
						newPosition(8,4)));
}

void IndirectEffectTest::testOne()
{
  NumEffectState state(CsaString(
			 "P1-KY-KE-GI * +OU * -GI-KE * \n"
			 "P2 * -HI-KI *  *  * -KI-KA * \n"
			 "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
			 "P4 *  *  *  *  *  *  *  *  * \n"
			 "P5 *  *  *  * -KY *  *  *  * \n"
			 "P6 *  * +FU *  *  *  *  *  * \n"
			 "P7+FU+FU+KI+FU+FU+FU+FU+FU+FU\n"
			 "P8 * +KA *  *  *  * +KI+HI * \n"
			 "P9+KY+KE+GI * -OU * +GI+KE+KY\n"
			 "+\n").getInitialState());
  CPPUNIT_ASSERT_EQUAL(1, IndirectEffect::count(state, BLACK, 
						newPosition(6,6)));
  CPPUNIT_ASSERT_EQUAL(1, IndirectEffect::count(state, WHITE, 
						newPosition(6,2)));
}

void IndirectEffectTest::testPile()
{
  NumEffectState state(CsaString(
			 "P1-KY-KE-GI * +OU * -GI-KE * \n"
			 "P2 *  * -KI *  *  * -KI * -KY\n"
			 "P3-FU-FU-FU-FU-FU-FU-FU-FU * \n"
			 "P4 *  *  *  *  * +GI *  * -FU\n"
			 "P5 *  *  *  *  *  *  *  *  * \n"
			 "P6 *  * +FU+KA *  *  *  * +FU\n"
			 "P7+FU+FU * +FU+FU+FU+FU+FU+HI\n"
			 "P8 * +KA *  *  *  * +KI * +KY\n"
			 "P9+KY+KE * +KI-OU * +GI+KE-HI\n"
			 "+\n").getInitialState());
  // KYO, HI
  CPPUNIT_ASSERT_EQUAL(2, IndirectEffect::count(state, BLACK, 
						newPosition(1,5)));
  CPPUNIT_ASSERT_EQUAL(2, IndirectEffect::count(state, WHITE, 
						newPosition(1,5)));
  CPPUNIT_ASSERT_EQUAL(2, IndirectEffect::count(state, BLACK, 
						newPosition(3,3)));
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
