// endgameEval.t.cc
#include "osl/eval/ppair/endgameEval.h"
#include "osl/container/pieceValues.h"
#include "../consistencyTest.h"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <iostream>

using namespace osl;

class EndgameEvalTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(EndgameEvalTest);
  CPPUNIT_TEST(testLoad);
  // testEval 以降は testLoad の後にテストすること
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST(testValues);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testConsistent();
  void testValues();
};

CPPUNIT_TEST_SUITE_REGISTRATION(EndgameEvalTest);

using namespace osl;
using namespace osl::eval;
using namespace osl::eval::ppair;
extern bool isShortTest;

void EndgameEvalTest::testLoad()
{
  const char *filename = PPAIRFILE;
  CPPUNIT_ASSERT(EndgameTable::Table.setUp(filename));
}

void EndgameEvalTest::testConsistent()
{
  consistencyTest<EndgameEval>();
}

void EndgameEvalTest::testValues()
{
  extern bool isShortTest;
  std::ifstream ifs(CSAFILES "/FILES");
  CPPUNIT_ASSERT(ifs);
  std::string file_name;
  for (int i=0;i<(isShortTest ? 100 : 10) && (ifs >> file_name) ; i++)
  {
    if (file_name == "") 
      break;
    file_name = CSAFILES "/" + file_name;

    const Record rec=CsaFile(file_name).getRecord();
    const vector<osl::Move> moves=rec.getMoves();

    PawnMaskState state(rec.getInitialState());
    PieceValues values;

    EndgameEval sum_eval(state);
    EndgameEval::setValues(state, values);
    
    // 1/2 の切り捨てがあるので合計が一致するとは限らない
    CPPUNIT_ASSERT((sum_eval.rawValue() - values.sum()) < 40);
    
    for (unsigned int i=0; i<moves.size(); i++)
    {
      const Move m = moves[i];
      ApplyMoveOfTurn::doMove(sum_eval, state, m);
      ApplyMoveOfTurn::doMove(state, m);
      EndgameEval::setValues(state, values);

      CPPUNIT_ASSERT((sum_eval.rawValue() - values.sum()) < 40);
    }
  }
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
