/* compositEvalTest.cc
 */
#include "recursiveDoUndoMove.h"
#include "osl/compositEval.h"
#include "osl/csaString.h"
#include "osl/compositEvalHashEffectState.h"
#include "osl/csa.h"
#include "osl/piecePairEval.tcc"
#include "osl/pieceEval.tcc"

#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <bitset>
#include <fstream>

class compositEvalTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE(compositEvalTest);
  CPPUNIT_TEST(testLoad);
  // testEval 以降は testLoad の後にテストすること
  CPPUNIT_TEST(testEval);
  CPPUNIT_TEST(testConsistent);
  CPPUNIT_TEST(testDoUndoMove);
  CPPUNIT_TEST_SUITE_END();
public:
  void testLoad();
  void testEval();
  void testConsistent();
  void testDoUndoMove();
};

CPPUNIT_TEST_SUITE_REGISTRATION(compositEvalTest);

using namespace osl;


void compositEvalTest::testEval()
{
  BitSimpleState state(HIRATE);
  const int start_value = CompositEval(state).getVal();
  const Move m1 = newMove(newPosition(7,7),newPosition(7,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.doMove(m1);
  CPPUNIT_ASSERT(state.isConsistent());

  const int value1 = CompositEval(state).getVal();
  const Move m12 = newMove(newPosition(3,3),newPosition(3,4),PAWN,PTYPE_EMPTY,false,WHITE);
  state.doMove(m12);
  CPPUNIT_ASSERT(state.isConsistent());
  const int value12 = CompositEval(state).getVal();
  std::cerr << "value is " << start_value 
	    << " ==> " << value1 
	    << " ==> " << value12 
	    << "\n";
  state.undoMove(m12);
  CPPUNIT_ASSERT(state.isConsistent());
  state.undoMove(m1);
  CPPUNIT_ASSERT(state.isConsistent());

  const Move m2 = newMove(newPosition(2,7),newPosition(2,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.doMove(m2);
  CPPUNIT_ASSERT(state.isConsistent());
  const int value2 = CompositEval(state).getVal();
  std::cerr << "value is " << start_value << " ==> " << value2 << "\n";
  state.undoMove(m2);
  CPPUNIT_ASSERT(state.isConsistent());

  const Move m3 = newMove(newPosition(8,7),newPosition(8,6),PAWN,PTYPE_EMPTY,false,BLACK);
  state.doMove(m3);
  CPPUNIT_ASSERT(state.isConsistent());
  const int value3 = CompositEval(state).getVal();
  std::cerr << "value is " << start_value << " ==> " << value3 << "\n";

  CPPUNIT_ASSERT(start_value < value1);
  CPPUNIT_ASSERT(value1 > value12);
  CPPUNIT_ASSERT(start_value < value2);
  CPPUNIT_ASSERT(value3 < value1);
  CPPUNIT_ASSERT(value3 < value2);
#if 0
  BitSimpleState state=CsaString(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU00FU\n"
"P-00AL\n"
"+\n").getInitialState();
  CompositEval eval(state);
  std::cerr << "value is " << eval.getVal() << "\n";

  state=CsaString(
"P1-KY-KE-GI-KI *  * -HI-KE-KY\n"
"P2 * -HI *  * -KA-OU *  *  * \n"
"P3-FU * -FU-FU-FU * -GI-FU-FU\n"
"P4 *  *  *  *  * -FU *  *  * \n"
"P5 * -FU * +KA *  *  *  *  * \n"
"P6 *  * +FU *  *  * +FU * +FU\n"
"P7+FU+FU * +FU+FU+FU+KE *  * \n"
"P8 * +GI+KI *  *  * +GI *  * \n"
"P9+KY+KE *  * +OU+KI *  * +KY\n"
"P+00FU\n"
"P+00FU\n"
"P+00KI\n"
"+\n").getInitialState();
  CompositEval eval2(state);
  std::cerr << "value is " << eval2.getVal() << "\n";
#endif
}

void compositEvalTest::testLoad()
{
  const char *filename = "../nodist/data/sibling.pair";
  CPPUNIT_ASSERT(piecePairEvalTable.loadFromBinaryFile(filename));
}

void compositEvalTest::testConsistent(){
  extern bool isShortTest;
  std::ifstream ifs("./kifdat/FILES");
  std::string fileName;
  for(int i=0;i<(isShortTest ? 100 : 10) && (ifs >> fileName) ; i++){
    if(fileName == "") 
      break;
    fileName = "./kifdat/" + fileName;

    Record rec=CsaFile(fileName).getRecord();
    BitSimpleState state=rec.getInitialState();
    NumEffectState neState(state);
    HashEffectState hState(neState);
    CompositEvalHashEffectState eState(hState);
    std::vector<osl::Move> moves=rec.getMoves();
    for(unsigned int i=0;i<moves.size();i++){
      Move move=moves[i];
      eState.doMove(move);
      CPPUNIT_ASSERT( eState.isConsistent(true) 
		      || (std::cout << eState << move << std::endl,0)
	);
    }
    for(int i=(int)(moves.size()-1);i>=0;i--){
      Move move=moves[i];
      eState.undoMove(move);
      CPPUNIT_ASSERT(eState.isConsistent() 
		     || (std::cout << eState << move << std::endl,0));
    }
  }
}

void compositEvalTest::testDoUndoMove(){
  extern bool isShortTest;
  std::ifstream ifs("./kifdat/FILES");
  int i=0;
  int count=100;
  if (isShortTest)
    count=10;
  std::string fileName;
  while((ifs >> fileName) && (++i<count)) {
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";

    CsaFile file("./kifdat/"+fileName);
    Record rec=file.getRecord();
    BitSimpleState state=rec.getInitialState();
    NumEffectState neState(state);
    HashEffectState hState(neState);
    CompositEvalHashEffectState eState(hState);

    std::vector<osl::Move> moves=rec.getMoves();
  
    size_t depth=0;
    RecursiveDoUndoMove func(&*moves.begin(), &*moves.end(), &depth);
    ApplyMove::doUndoMove(eState, *moves.begin(), func);
    CPPUNIT_ASSERT_EQUAL(moves.size(), depth);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
