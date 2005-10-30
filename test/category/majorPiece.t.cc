#include "osl/category/majorPiece.h"
#include "osl/category/classify.h"
#include "osl/category/classify.tcc"
#include "osl/category/categoryUtil.h"
#include "osl/record/csaString.h"
#include "osl/record/record.h"
#include "osl/record/csaRecord.h"
#include "osl/state/numEffectState.h"
#include "osl/container/moveLogProbVector.h"
#include "osl/apply_move/applyMove.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <algorithm>
#include <fstream>

class RookPromotionTest : public CppUnit::TestFixture
{
  CPPUNIT_TEST_SUITE(RookPromotionTest);
  CPPUNIT_TEST(testGenerate);
  CPPUNIT_TEST_SUITE_END();
public:
  void testGenerate();
private:
  template<class Category>
  void testGenerateOne(const char *board, const char *move);
};

CPPUNIT_TEST_SUITE_REGISTRATION(RookPromotionTest);

#include <iostream>
template<class Category>
void RookPromotionTest::
testGenerateOne(const char *board, const char *move)
{
  osl::record::csa::CsaString csa(board);
  osl::state::SimpleState initialState = csa.getInitialState();
  osl::state::NumEffectState state(initialState);
  osl::container::MoveStack history;

  osl::container::MoveLogProbVector generatedMoves;
  osl::category::Classify<osl::category::CategoryList<Category, osl::category::NullCategory> > classify;
  osl::category::CategoryEnv env(&state, osl::category::CategoryTraits::maxProb(),
				 &history);
  classify.generate(env, generatedMoves);
  if (strcmp(move, "") == 0)
  {
    CPPUNIT_ASSERT_EQUAL(0, static_cast<int>(generatedMoves.size()));
  }
  else
  {
    if (1 != static_cast<int>(generatedMoves.size()))
    {
      std::cerr << state;
    }
    CPPUNIT_ASSERT_EQUAL(1, static_cast<int>(generatedMoves.size()));
    CPPUNIT_ASSERT(osl::record::csa::strToMove(move, initialState) ==  generatedMoves[0].getMove());
  }
}

void RookPromotionTest::testGenerate()
{
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU-FU-FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "+7868HI");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU-FU-FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "+7868HI");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE *  *  * -KI *  * -KY\n"
     "P2-KY-GI-KI *  *  *  *  *  * \n"
     "P3-FU-FU-FU * -FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU00FU\n"
     "+\n", "+7868HI");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  *  *  *  * -KY\n"
     "P2-KY-GI *  * -KI *  *  *  * \n"
     "P3-FU-FU-FU-FU-FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU+FU-FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  *  *  *  * -KY\n"
     "P2-KY-GI-KI *  *  * +HI *  * \n"
     "P3-FU-FU-FU-FU-FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU *  * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA-HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU * -FU-GI-KE-FU-KA\n"
     "P4 *  *  * -FU * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA * +HI+KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "+6864HI");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU * -FU-GI-KE-FU-KA\n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI-FU+KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "+7868HI");
  testGenerateOne<osl::category::PrepareRookPromotion>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU-FU-FU-GI-KE-FU * \n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5-KA *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU00FU\n"
     "P-00FU\n"
     "+\n", "");

  testGenerateOne<osl::category::RookAddPawnSupport>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI * -FU *  *  *  *  * \n"
     "P3-FU-FU-FU * -FU-GI-KE-FU-KA\n"
     "P4 *  *  * +FU * -FU-HI * -FU\n"
     "P5 *  *  *  *  *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU\n"
     "P-00FU\n"
     "+\n", "+7868HI");

  testGenerateOne<osl::category::RookAddPawnSupport>
    ("P1-OU-KE-KI *  * -KI *  * -KY\n"
     "P2-KY-GI *  *  *  *  *  *  * \n"
     "P3-FU-FU-FU-FU-FU-GI-KE-FU * \n"
     "P4 *  *  *  *  * -FU-HI * -FU\n"
     "P5-KA *  * +FU *  *  *  *  * \n"
     "P6 *  *  *  * +FU *  *  *  * \n"
     "P7+FU+FU *  * +GI+FU+FU+FU+FU\n"
     "P8 * +KA+HI * +KI * +GI+OU * \n"
     "P9+KY+KE *  *  * +KI * +KE+KY\n"
     "P+00FU\n"
     "P-00FU\n"
     "+\n", "");
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
