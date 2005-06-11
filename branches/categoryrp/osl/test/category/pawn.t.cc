#include "osl/category/pawn.h"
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
#include <iostream>
#include <fstream>

using namespace osl;
using namespace osl::category;
extern bool isShortTest;

class PawnTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PawnTest);
  CPPUNIT_TEST(testCount);
  CPPUNIT_TEST(testFindDangling);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCount();
  void testFindDangling();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PawnTest);

void PawnTest::testCount()
{
  NumEffectState neState(CsaString("P1+NY+TO *  *  *  * -OU-KE-KY\n"
				   "P2 *  * -FU *  * -GI-KI *  *\n"
				   "P3 * +RY *  * +UM * -KI-FU-FU\n"
				   "P4 *  * +FU-FU *  *  *  *  *\n"
				   "P5-FU * -KE * +FU *  * +FU *\n"
				   "P6-KE *  * +FU+GI-FU *  * +FU\n"
				   "P7 *  * -UM *  *  *  *  *  *\n"
				   "P8 *  *  *  *  *  *  *  *  * \n"
				   "P9 * +OU * -GI *  *  *  * -NG\n"
				   "P+00HI00KI00KE00KY00FU00FU00FU00FU\n"
				   "P-00KI00KY00FU00FU\n"
				   "P-00AL\n"
				   "+\n").getInitialState());

  MoveLogProbVector moves;
  CategoryEnv env(&neState, 1000, 0);
  CategoryUtil<PawnBeforePawn>::generate(env,moves);
  CPPUNIT_ASSERT_EQUAL(static_cast<size_t>(3u), moves.size());
  neState.changeTurn();
  moves.clear();
  CategoryUtil<PawnBeforePawn>::generate(env,moves);
  CPPUNIT_ASSERT_EQUAL(static_cast<size_t>(4u), moves.size());
}

void PawnTest::testFindDangling()
{
  extern bool isShortTest;
  if (isShortTest)
    return;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  std::string file_name;
  for (int i=0; i<1000 && (ifs >> file_name); i++){
    if (file_name == "") 
      break;
    file_name = CSAFILES "/" + file_name;
    const Record record=CsaFile(file_name).getRecord();
    NumEffectState state(record.getInitialState());
    CategoryEnv env(&state, 1000, 0);
    const vector<osl::Move> moves=record.getMoves();
    for (unsigned int i=0;i<moves.size();i++)
    {
      if (DanglingPawn::getIndexIf(env, moves[i], 0).first)
      {
#if 0
	// testLong ¤Î¼ÙËâ
	std::cerr << state << moves[i] << "\n";
#endif
      }
      ApplyMoveOfTurn::doMove(state, moves[i]);
    }
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
