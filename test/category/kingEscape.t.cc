#include "osl/kingEscapeMoves.h"
#include "osl/kingEscapeMoves.tcc"
#include "osl/csaString.h"
#include "osl/numEffectState.h"
#include "osl/moveStack.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <boost/scoped_ptr.hpp>
#include <iostream>

class kingEscapeMovesTest : public CppUnit::TestFixture {
  CPPUNIT_TEST_SUITE( kingEscapeMovesTest );
  CPPUNIT_TEST(testCount);
  CPPUNIT_TEST_SUITE_END();
private:
public:
  void testCount();
};

CPPUNIT_TEST_SUITE_REGISTRATION(kingEscapeMovesTest);

using namespace osl;

int countEscapeMoves(const char *str)
{
  BitSimpleState state=CsaString(str).getInitialState();
  NumEffectState neState(state);
  MoveLogProbVector moves;
  KingEscapeMoves gen;
  MoveStack history;
  gen.generate(neState,history,1000,moves);
#if 0
  std::cerr << std::endl;
  for (size_t i=0; i<moves.size(); ++i)
    std::cerr << moves[i]<< "\n";
  std::cerr << std::endl;
#endif
  const size_t generatedSize = moves.size();
  moves.unique();
  CPPUNIT_ASSERT_EQUAL(generatedSize, moves.size());
  return moves.size();
}

void kingEscapeMovesTest::testCount()
{
  const int count1 = countEscapeMoves(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6-KE *  * +FU+GI-FU *  * +FU\n"
"P7 *  * -UM *  *  *  *  *  *\n"
"P8 * -FU *  *  *  *  *  *  * \n"
"P9 * +OU * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU\n"
"P-00KI00KY00FU\n"
"P-00AL\n"
"+\n");
  // MoveLogProb(Move(+,PROOK,capture=PAWN,Position(83)->Position(88),promote=0),100)
  // MoveLogProb(Move(+,KING,capture=PAWN,Position(89)->Position(88),promote=0),100)
  // MoveLogProb(Move(+,KING,Position(89)->Position(99),promote=0),100)
  // MoveLogProb(Move(+,KING,Position(89)->Position(79),promote=0),100)
  CPPUNIT_ASSERT_EQUAL(4, count1);

  const int count2 = countEscapeMoves(
"P1+NY+TO *  *  *  * -OU-KE-KY\n"
"P2 *  *  *  *  * -GI-KI *  *\n"
"P3 * +RY *  * +UM * -KI-FU-FU\n"
"P4 *  * +FU-FU *  *  *  *  *\n"
"P5 *  * -KE * +FU *  * +FU *\n"
"P6 *  *  * +FU+GI-FU *  * +FU\n"
"P7 * -KE-UM *  *  *  *  *  *\n"
"P8 *  *  *  *  *  *  *  *  * \n"
"P9+OU *  * -GI *  *  *  * -NG\n"
"P+00HI00KI00KE00KY00FU00FU00FU00FU00FU00FU-FU\n"
"P-00KI00KY00FU\n"
"P-00AL\n"
"+\n");
  // MoveLogProb(Move(+,KING,Position(99)->Position(98),promote=0),100)
  // MoveLogProb(Move(+,KING,Position(99)->Position(89),promote=0),100)
  CPPUNIT_ASSERT_EQUAL(2, count2);
  }

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
