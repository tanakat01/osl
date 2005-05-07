#include "osl/apply_move/applyMove.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/gold.h"
#include "osl/category/classify.h"
#include "osl/category/classify.tcc"
#include "osl/container/moveStack.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/state/numEffectState.h"
#include "osl/stl/vector.h"
#include "osl/record/csaString.h"
#include "osl/record/csa.h"
#include "osl/record/record.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>

class CategoryGoldDiagonalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(CategoryGoldDiagonalTest);
  CPPUNIT_TEST(testGenerate);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testGenerate();
  void testGenerateOne(const char *board, const char *move);
};

CPPUNIT_TEST_SUITE_REGISTRATION(CategoryGoldDiagonalTest);
  
void CategoryGoldDiagonalTest::testGenerate()
{
  testGenerateOne("P1 *  *  * +GI *  *  *  *  * \n"
		  "P2 *  *  *  * -KI-OU *  *  * \n"
		  "P3-FU-FU-FU *  * -FU-FU-FU-FU\n"
		  "P4 *  *  *  *  *  *  *  *  * \n"
		  "P5 *  *  *  *  *  *  *  *  * \n"
		  "P6 *  *  *  *  *  *  *  *  * \n"
		  "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
		  "P8 * +KA *  *  *  *  * +HI * \n"
		  "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
		  "P+00GI00HI\n"
		  "P-00AL\n"
		  "+\n", "+0063GI");
  testGenerateOne("P1 *  *  *  *  *  *  *  *  * \n"
		  "P2 *  *  *  * -KI-OU *  *  * \n"
		  "P3-FU-FU-FU *  * -FU-FU-FU-FU\n"
		  "P4 *  *  *  *  *  *  *  *  * \n"
		  "P5 *  *  *  *  *  *  *  *  * \n"
		  "P6 *  *  *  *  *  *  *  *  * \n"
		  "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
		  "P8 * +KA *  *  *  *  * +HI * \n"
		  "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
		  "P+00GI00HI\n"
		  "P-00AL\n"
		  "+\n", "");
  testGenerateOne("P1 *  *  * +GI *  *  *  *  * \n"
		  "P2 *  *  *  * -KI-OU *  *  * \n"
		  "P3-FU-FU-FU *  * -FU-FU-FU-FU\n"
		  "P4 *  *  *  *  *  *  *  *  * \n"
		  "P5 *  *  *  *  *  *  *  *  * \n"
		  "P6 *  *  *  *  *  *  *  *  * \n"
		  "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
		  "P8 * +KA *  *  *  *  * +HI * \n"
		  "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
		  "P+00GI\n"
		  "P-00AL\n"
		  "+\n", "");
  testGenerateOne("P1 *  *  * +GI-OU *  *  *  * \n"
		  "P2 *  *  *  * -KI *  *  *  * \n"
		  "P3-FU-FU-FU *  * -FU-FU-FU-FU\n"
		  "P4 *  *  *  *  *  *  *  *  * \n"
		  "P5 *  *  *  *  *  *  *  *  * \n"
		  "P6 *  *  *  *  *  *  *  *  * \n"
		  "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
		  "P8 * +KA *  *  *  *  * +HI * \n"
		  "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
		  "P+00GI00KI\n"
		  "P-00AL\n"
		  "+\n", "+0063GI");

  testGenerateOne("P1-KY-KE-GI-OU-KI-KI-GI-KE-KY\n"
		  "P2 * -HI *  *  *  *  * -KA * \n"
		  "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
		  "P4 *  *  *  *  *  *  *  *  * \n"
		  "P5 *  *  *  *  *  *  *  *  * \n"
		  "P6 *  *  *  *  *  *  *  *  * \n"
		  "P7+FU+FU+FU * +FU+FU+FU+FU+FU\n"
		  "P8 * +KA *  * +KI *  * +HI * \n"
		  "P9 *  *  *  * +OU-GI *  *  * \n"
		  "P-00GI00KI\n"
		  "P+00AL\n"
		  "-\n", "-0067GI");
}

void CategoryGoldDiagonalTest::
testGenerateOne(const char *board, const char *move)
{
  osl::record::csa::CsaString csa(board);
  osl::state::SimpleState initialState = csa.getInitialState();
  osl::state::NumEffectState state(initialState);
  osl::container::MoveStack history;

  osl::container::MoveLogProbVector generatedMoves;
  osl::category::Classify<osl::category::CategoryList<osl::category::LureGoldDiagonally, osl::category::NullCategory> > classify;
  osl::category::CategoryEnv env(&state, osl::category::CategoryTraits::maxProb(),
				 &history);
  classify.generate(env, generatedMoves);
  if (strcmp(move, "") == 0)
  {
    CPPUNIT_ASSERT_EQUAL(0, static_cast<int>(generatedMoves.size()));
  }
  else
  {
    CPPUNIT_ASSERT_EQUAL(1, static_cast<int>(generatedMoves.size()));
    CPPUNIT_ASSERT(osl::record::csa::strToMove(move, initialState) ==  generatedMoves[0].getMove());
  }
}
