#include "osl/utility/additionalEffect.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/record/record.h"
#include "osl/applyMove.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <fstream>
#include <iostream>
using namespace osl;
using namespace osl::utility;

class AdditionalEffectTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(AdditionalEffectTest);
  CPPUNIT_TEST(testZero);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST(testPile);
  CPPUNIT_TEST(testFiles);
  CPPUNIT_TEST_SUITE_END();
public:
  void testZero();
  void testOne();
  void testPile();
  void testFile(const std::string&);
  void testFiles();
};

CPPUNIT_TEST_SUITE_REGISTRATION(AdditionalEffectTest);

void AdditionalEffectTest::testFile(const std::string& filename)
{
  const Record record = CsaFile(filename).getRecord();
  NumEffectState state(record.getInitialState());
  const vector<Move> moves = record.getMoves();
  for (unsigned int i=0; i<moves.size(); ++i)
  {
    const Player turn = state.getTurn();
    const Position target = state.getKingPosition(turn);

    // 8近傍の利きの数をカウント
    int kagekiki = 0;
    for (int x=-1; x<2; x++)
    {
      for (int y=-1; y<2; y++){
	Position pos = newPosition(getX(target)+x, getY(target)+y);
	if (isOnBoard(pos))
	  kagekiki += AdditionalEffect::count(state, turn, pos);
      }
    }
    ApplyMoveOfTurn::doMove(state, moves[i]);
  }
}

void AdditionalEffectTest::testFiles()
{
  extern bool isShortTest;
  std::cerr << CSAFILES "/FILES\n";
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  const int count = isShortTest ? 10 : 100;
  std::string filename;
  while ((ifs >> filename) && (++i<count)) {
    if (filename == "") 
      break;
    if (! isShortTest)
      std::cerr << filename << " ";
    testFile(CSAFILES "/" + filename);
  }
}

void AdditionalEffectTest::testZero()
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
  CPPUNIT_ASSERT_EQUAL(0, AdditionalEffect::count(state, WHITE, 
						newPosition(5,2)));
  CPPUNIT_ASSERT_EQUAL(0, AdditionalEffect::count(state, BLACK, 
						newPosition(5,2)));
  CPPUNIT_ASSERT_EQUAL(0, AdditionalEffect::count(state, BLACK, 
						newPosition(6,6)));
  CPPUNIT_ASSERT_EQUAL(0, AdditionalEffect::count(state, BLACK, 
						newPosition(7,6)));
  CPPUNIT_ASSERT_EQUAL(0, AdditionalEffect::count(state, BLACK,
						newPosition(8,4)));
}

void AdditionalEffectTest::testOne()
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
  CPPUNIT_ASSERT_EQUAL(1, AdditionalEffect::count(state, BLACK, 
						newPosition(6,6)));
  CPPUNIT_ASSERT_EQUAL(1, AdditionalEffect::count(state, WHITE, 
						newPosition(6,2)));
}

void AdditionalEffectTest::testPile()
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
  CPPUNIT_ASSERT_EQUAL(2, AdditionalEffect::count(state, BLACK, 
						newPosition(1,5)));
  CPPUNIT_ASSERT_EQUAL(2, AdditionalEffect::count(state, WHITE, 
						newPosition(1,5)));
  CPPUNIT_ASSERT_EQUAL(2, AdditionalEffect::count(state, BLACK, 
						newPosition(3,3)));
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
