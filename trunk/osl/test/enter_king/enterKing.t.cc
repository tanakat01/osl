#include "osl/enter_king/enterKing.h"
#include "osl/record/csaString.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

#include <iostream>
using namespace osl;
using namespace osl::enter_king;

class EnterKingTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EnterKingTest);

  CPPUNIT_TEST(testBeginning);
  CPPUNIT_TEST(testBlackWin);
  CPPUNIT_TEST(testWhiteWin);
  CPPUNIT_TEST(testBlackNotWin);
  CPPUNIT_TEST(testWhiteNotWin);
  // CPPUNIT_TEST(testXXX);

  CPPUNIT_TEST_SUITE_END();
public:
  void testBeginning();
  void testBlackWin();
  void testWhiteWin();
  void testBlackNotWin();
  void testWhiteNotWin();
  // void testXXX() { CPPUNIT_ASSERT(1+1 == 2); }
};

CPPUNIT_TEST_SUITE_REGISTRATION(EnterKingTest);

void EnterKingTest::testBeginning()
{
  const HashEffectState state((SimpleState(HIRATE)));
  EnterKing Enter;
  CPPUNIT_ASSERT( !Enter.canDeclareWin(state) );
}

void EnterKingTest::testBlackWin()
{
  const HashEffectState state(CsaString(
				       "P1 *  * +RY *  * +KI * -KE * \n"
				       "P2+OU+TO+UM+UM+TO * -KI-OU * \n"
				       "P3-FU+FU+FU+FU+FU-GI-GI *  * \n"
				       "P4 *  *  *  * -FU-FU-FU-FU * \n"
				       "P5 *  * -RY-NY-GI *  *  *  * \n"
				       "P6 *  *  *  *  * +FU+FU+FU * \n"
				       "P7 *  *  *  *  * +KI+KE * -NY\n"
				       "P8 *  *  *  *  * +KI+GI *  * \n"
				       "P9 *  *  *  * -NY *  *  *  * \n"
				       "P+00FU00FU00FU00FU00KY00KE00KE\n"
				       "+\n").getInitialState());
  EnterKing Enter;
  CPPUNIT_ASSERT( Enter.canDeclareWin(state) );
}

void EnterKingTest::testWhiteWin()
{
  const HashEffectState state(CsaString(
					"P1 *  *  *  * +NY *  *  *  * \n"
					"P2 *  *  *  *  * -KI-GI *  * \n"
					"P3 *  *  *  *  * -KI-KE * +NY\n"
					"P4 *  *  *  *  * -FU-FU-FU * \n"
					"P5 *  * +RY+NY+GI *  *  *  * \n"
					"P6 *  *  *  * +FU+FU+FU+FU * \n"
					"P7+FU-FU-FU-FU-FU+GI+GI *  * \n"
					"P8-OU-TO-UM-UM-TO * +KI+OU * \n"
					"P9 *  * -RY *  * -KI * +KE * \n"
					"P-00FU00FU00FU00FU00KY00KE00KE\n"
					"-\n").getInitialState());
  EnterKing Enter;
  CPPUNIT_ASSERT( Enter.canDeclareWin(state) );
}

void EnterKingTest::testBlackNotWin()
{
  const HashEffectState state(CsaString(
				       "P1 *  * +RY *  * +KI * -KE * \n"
				       "P2+OU+TO+UM+UM+TO * -KI-OU * \n"
				       "P3-FU+FU+FU+FU * -GI-GI *  * \n"
				       "P4 *  *  *  * -FU-FU-FU-FU * \n"
				       "P5 *  * -RY-NY-GI *  *  *  * \n"
				       "P6 *  *  *  *  * +FU+FU+FU * \n"
				       "P7 *  *  *  *  * +KI+KE * -NY\n"
				       "P8 *  *  *  *  * +KI+GI *  * \n"
				       "P9 *  *  *  * -NY *  *  *  * \n"
				       "P+00FU00FU00FU00FU00KY00KE00KE\n"
				       "P-00FU\n"
				       "+\n").getInitialState());
  EnterKing Enter;
  CPPUNIT_ASSERT( !Enter.canDeclareWin(state) );
}
void EnterKingTest::testWhiteNotWin()
{
  const HashEffectState state(CsaString(
					"P1 *  *  *  * +NY *  *  *  * \n"
					"P2 *  *  *  *  * -KI-GI *  * \n"
					"P3 *  *  *  *  * -KI-KE * +NY\n"
					"P4 *  *  *  *  * -FU-FU-FU * \n"
					"P5 *  * +RY+NY+GI *  *  *  * \n"
					"P6 *  *  *  * +FU+FU+FU+FU * \n"
					"P7+FU-FU-FU-FU * +GI+GI *  * \n"
					"P8-OU-TO-UM-UM-TO * +KI+OU * \n"
					"P9 *  * -RY *  * -KI * +KE * \n"
					"P+00FU\n"
					"P-00FU00FU00FU00FU00KY00KE00KE\n"
					"-\n").getInitialState());
  EnterKing Enter;
  CPPUNIT_ASSERT( !Enter.canDeclareWin(state) );
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
