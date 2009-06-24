/* progressEval.t.cc
 */
#include "osl/eval/endgame/attackDefense.h"
#include "osl/eval/bonanza411Eval.h"
#include "osl/record/csaString.h"
#include "consistencyTest.h"

#include <cppunit/TestCase.h>

class Bonanza411EvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(Bonanza411EvalTest);
  CPPUNIT_TEST(testLoad);
  // 以降は testLoad の後にテストすること
  CPPUNIT_TEST(testBeginning);
  CPPUNIT_TEST(testConsistentUpdate);
  // 
  CPPUNIT_TEST(testCaptureVal);
  CPPUNIT_TEST(testInitial);
  CPPUNIT_TEST(testSeeScale);
  CPPUNIT_TEST(testSymmetry);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testBeginning();
  void testConsistentUpdate();
  void testInitial();
  void testCaptureVal();
  void testPinBonus();
  void testSeeScale();
  void testSymmetry();
};

CPPUNIT_TEST_SUITE_REGISTRATION(Bonanza411EvalTest);

using namespace osl;
using namespace osl::eval;

void Bonanza411EvalTest::testBeginning()
{
  const NumEffectState state(CsaString(
			       "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			       "P2 * -HI *  *  *  *  * -KA * \n"
			       "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
			       "P4 *  *  *  *  *  *  *  *  * \n"
			       "P5 *  *  *  *  *  *  *  *  * \n"
			       "P6 *  *  *  *  *  *  *  *  * \n"
			       "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
			       "P8 * +KA *  *  *  *  * +HI * \n"
			       "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			       "+\n").getInitialState());
  Bonanza411Eval eval(state);
  CPPUNIT_ASSERT_EQUAL(0, eval.value());
}

void Bonanza411EvalTest::testCaptureVal()
{
  for(int i=PTYPEO_MIN;i<=PTYPEO_MAX;i++)
  {
    PtypeO ptypeO=static_cast<PtypeO>(i);
    // note: value() depends on ptypeO2Val
    if(isPiece(ptypeO)){
      CPPUNIT_ASSERT_EQUAL( (Bonanza411Eval::captureValue(ptypeO)<0), (PieceEval::captureValue(ptypeO)<0));
    }
  }
}

void Bonanza411EvalTest::testInitial()
{
  const NumEffectState state(CsaString(
			       "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
			       "P2 * -HI *  *  *  *  * -KA * \n"
			       "P3-FU-FU-FU-FU-FU-FU-FU-FU-FU\n"
			       "P4 *  *  *  *  *  *  *  *  * \n"
			       "P5 *  *  *  *  *  *  *  *  * \n"
			       "P6 *  *  *  *  *  *  *  *  * \n"
			       "P7+FU+FU+FU+FU+FU+FU+FU+FU+FU\n"
			       "P8 * +KA *  *  *  *  * +HI * \n"
			       "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
			       "+\n").getInitialState());
  Bonanza411Eval eval(state);
  CPPUNIT_ASSERT_EQUAL(0, eval.value());
}


void Bonanza411EvalTest::testLoad()
{
  CPPUNIT_ASSERT(Bonanza411Eval::setUp());
}

void Bonanza411EvalTest::testConsistentUpdate()
{
  consistencyTestUpdate<Bonanza411Eval>();
}

void Bonanza411EvalTest::testSeeScale()
{
  CPPUNIT_ASSERT_EQUAL(1, Bonanza411Eval::seeScale());
}

void Bonanza411EvalTest::testSymmetry()
{
  using namespace osl;

  extern bool isShortTest;
  std::ifstream ifs(OslConfig::testCsaFile("FILES"));
  CPPUNIT_ASSERT(ifs);
  std::string file_name;
  for (int i=0;i<(isShortTest ? 10 : 200) && (ifs >> file_name) ; i++)
  {
    if (file_name == "") 
      break;
    file_name = OslConfig::testCsaFile(file_name);

    const Record rec=CsaFile(file_name).getRecord();
    const vector<osl::Move> moves=rec.getMoves();

    NumEffectState state(rec.getInitialState());
    Bonanza411Eval eval(state);
    for (unsigned int i=0; i<moves.size(); i++){
      const Move m = moves[i];
      ApplyMoveOfTurn::doMove(state, m);
      eval.update(state, m);

      NumEffectState state_r(state.rotate180());
      Bonanza411Eval eval_r(state_r);
      if (abs(eval.value() - -eval_r.value()) > 2)
      {
	Bonanza411Eval eval_l(state);
	std::cerr << state << state_r
		  << m << std::endl
		  << eval.value() << " " << eval_r.value() << " " << eval_l.value() <<std::endl;
      }
      CPPUNIT_ASSERT(abs(eval.value() - -eval_r.value()) <= 2);
    }
  }
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
