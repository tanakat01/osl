#include "osl/apply_move/applyMove.h"
#include "osl/category/categoryEnv.h"
#include "osl/category/classify.h"
#include "osl/category/classify.tcc"
#include "osl/category/bigramPosition.h"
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

class CategoryBigramTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(CategoryBigramTest);
  CPPUNIT_TEST(testGenerate);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testGenerate();
};


CPPUNIT_TEST_SUITE_REGISTRATION(CategoryBigramTest);

void CategoryBigramTest::testGenerate()
{
  osl::record::csa::CsaString csa("P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
				  "P2 * -HI *  *  *  *  * -KA * \n"
				  "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
				  "P4 *  *  *  *  *  *  *  *  * \n"
				  "P5 *  *  *  *  *  *  *  *  * \n"
				  "P6 *  *  *  *  *  *  *  *  * \n"
				  "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
				  "P8 * +KA *  *  *  *  * +HI * \n"
				  "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
				  "+\n"
				  "+7776FU\n"
				  "-3334FU\n"
				  "+6766FU\n"
				  "-8384FU\n");
  osl::state::SimpleState initialState = csa.getInitialState();
  osl::state::NumEffectState state(initialState);
  osl::stl::vector<osl::Move> moves = csa.getRecord().getMoves();
  osl::container::MoveStack history;

  for (size_t i = 0; i < moves.size(); i++)
  {
    osl::ApplyMoveOfTurn::doMove(state, moves[i]);
    history.push(moves[i]);
  }
  osl::container::MoveLogProbVector generatedMoves;
  osl::category::CategoryEnv env(&state, 1000, &history, 0, 1);
  osl::category::CategoryEnv nEnv(&state, 1000, &history, 0, 4);
  osl::category::BigramHistory::setupTable(initialState, state, history);
  typedef osl::category::Classify
    <osl::category::CategoryList<osl::category::BigramHistory,
    osl::category::NullCategory> > bigram_history;
  bigram_history::generate(env, generatedMoves);
  generatedMoves.sortByProbability();

  osl::container::MoveLogProbVector directMoves;;
  osl::category::BigramHistory::generate(env, directMoves);
  directMoves.sortByProbability();

  CPPUNIT_ASSERT(generatedMoves.size() > 0);
  CPPUNIT_ASSERT_EQUAL(generatedMoves.size(), directMoves.size());
  for (size_t i = 0; i < generatedMoves.size(); i++)
  {
    CPPUNIT_ASSERT_EQUAL(generatedMoves[i], directMoves[i]);
  }

  generatedMoves.clear();
  bigram_history::generate(nEnv, generatedMoves);
  CPPUNIT_ASSERT(generatedMoves.size() == 0);

  osl::category::BigramHistory::generate(nEnv, generatedMoves);
  CPPUNIT_ASSERT(generatedMoves.size() == 0);

  std::string nextMoves[] = {"+7978GI",
			     "-5354FU",
			     "+2868HI",
			     "-7162GI",
			     "+5948OU",
			     "-5142OU",
			     "+4838OU",
			     "-4232OU",
			     "+3828OU",
			     "-8485FU",
			     "+3938GI",
			     "-6253GI"};

  for (size_t i = 0; i < 12; i++)
  {
    osl::Move move = osl::record::csa::strToMove(nextMoves[i], state);
    osl::ApplyMoveOfTurn::doMove(state, move);
    history.push(move);
  }
  osl::category::BigramHistory::setupTable(initialState, state, history);

  osl::container::MoveLogProbVector lastMoves;
  bigram_history::generate(env, lastMoves);

  CPPUNIT_ASSERT(lastMoves.size() > 0);
  for (size_t i = 0; i < lastMoves.size(); i++)
  {
    CPPUNIT_ASSERT(lastMoves[i].getLogProb() <= 500);
  }
}
