/* pawnDropCheckmate.t.cc
 */
#include "osl/move_classifier/pawnDropCheckmate.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/checkmate/checkmateSearcher.h"
#include "osl/checkmate/checkHashTable.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaString.h"
#include "osl/numEffectState.h"
#include "osl/hashEffectState.h"
#include "osl/moveVector.h"
#include "osl/effectUtil.h"
#include "osl/applyMove.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <string>
#include <iostream>
#include <fstream>

class PawnDropCheckmateTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(PawnDropCheckmateTest);
  CPPUNIT_TEST(testOne);
  CPPUNIT_TEST(testBlock);
  CPPUNIT_TEST(testFile);
  CPPUNIT_TEST(testKingExposure);
  CPPUNIT_TEST_SUITE_END();
public:
  void testOne();
  void testBlock();
  void testKingExposure();
  void testFile(const std::string& filename);
  void testFile();
};

CPPUNIT_TEST_SUITE_REGISTRATION(PawnDropCheckmateTest);

using namespace osl;
using namespace osl::move_classifier;

static
bool isPawnCheckmate(const NumEffectState& state, Move m)
{
  using namespace osl::checkmate;
  // m は王手であること
  HashEffectState hState(state);
  ApplyMoveOfTurn::doMove(hState, m);

  CheckHashTable table(getPlayer(m));
  const PathEncoding path(alt(getPlayer(m)));
  typedef CheckmateSearcher<HashEffectState,DominanceTable> searcher_t;
  searcher_t searcher(getPlayer(m),table,3,false);
  ProofDisproof pdp=searcher.hasEscapeMoveSlow(hState,path,1500,m);
  return (pdp == PawnCheckmate);
}

static
bool isPawnCheckmateTest(const NumEffectState& state, Move m)
{
  const Ptype ptype = getPtype(m);
  const Position from = getFrom(m);
  const Position to = getTo(m);
  if (getPlayer(m) == BLACK)
    return PawnDropCheckmate<BLACK>::
      isMember(state, ptype, from, to);
  else
    return PawnDropCheckmate<WHITE>::
      isMember(state, ptype, from, to);
}

void PawnDropCheckmateTest::testBlock()
{
  const char *problem = 
    "P1-KY *  * -OU * +KA *  * -KY\n"
    "P2 * +GI *  * +HI * -KI *  * \n"
    "P3 *  * -KE * -FU *  *  *  * \n"
    "P4-FU *  * -KE-GI * -FU * -FU\n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6+FU+FU+KI-FU *  * +FU * +FU\n"
    "P7 *  * +KE *  *  *  *  *  * \n"
    "P8 * +OU+GI *  *  *  *  *  * \n"
    "P9+KY *  *  *  *  *  * +KE+KY\n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n";
  NumEffectState state((CsaString(problem).getInitialState()));
  // 62 に歩を打っても飛車の利きが消えるため打歩詰ではない
  const Position target = newPosition(6,2);
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, target)));
  const Move m = newDrop(target, PAWN, BLACK);
  CPPUNIT_ASSERT(! isPawnCheckmate(state, m));
}

void PawnDropCheckmateTest::testKingExposure()
{
  const char *problem = 
    "P1-OU-KI * +HI *  *  *  *  * \n"
    "P2 *  *  *  *  *  *  *  *  * \n"
    "P3 * +TO *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  *  * \n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  *  *  *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  *  *  *  *  *  *  *  * \n"
    "P9 *  *  *  *  *  *  *  * +OU\n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n";
  NumEffectState state((CsaString(problem).getInitialState()));
  // 92歩は金でとれるが打歩詰
  const Position target = newPosition(9,2);
  const Move m = newDrop(target, PAWN, BLACK);
  CPPUNIT_ASSERT(isPawnCheckmate(state, m));
  CPPUNIT_ASSERT((PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, target)));
}

void PawnDropCheckmateTest::testOne()
{
  const char *problem = 
    "P1 *  *  *  *  *  *  * -KI-KY\n"
    "P2 *  *  *  *  *  *  * -KE-OU\n"
    "P3 *  *  *  *  *  *  *  *  * \n"
    "P4 *  *  *  *  *  *  *  * +GI\n"
    "P5 *  *  *  *  *  *  *  *  * \n"
    "P6 *  *  * -KI *  *  *  *  * \n"
    "P7 *  *  *  *  *  *  *  *  * \n"
    "P8 *  * +KY+OU+KE  *  *  *  * \n"
    "P9-RY *  *  *  *  *  *  *  * \n"
    "P+00FU\n"
    "P-00AL\n"
    "+\n";
  NumEffectState state((CsaString(problem).getInitialState()));
  CPPUNIT_ASSERT((PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(1,3))));
  const Move m13fu = newDrop(newPosition(1,3), PAWN, BLACK);
  CPPUNIT_ASSERT(isPawnCheckmate(state, m13fu));
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, LANCE, OFFBOARD, newPosition(1,3))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<WHITE>::
		  isMember(state, PAWN, OFFBOARD, newPosition(1,3))));

  CPPUNIT_ASSERT((PawnDropCheckmate<WHITE>::
		  isMember(state, PAWN, OFFBOARD, newPosition(6,7))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<WHITE>::
		  isMember(state, LANCE, OFFBOARD, newPosition(6,7))));
  CPPUNIT_ASSERT((! PawnDropCheckmate<BLACK>::
		  isMember(state, PAWN, OFFBOARD, newPosition(6,7))));
}

void PawnDropCheckmateTest::testFile(const std::string& filename)
{
  Record rec=CsaFile(filename).getRecord();
  NumEffectState state((SimpleState(rec.getInitialState())));
  vector<osl::Move> moves = rec.getMoves();
  for (size_t i=0; i<moves.size(); i++)
  {
    ApplyMoveOfTurn::doMove(state, moves[i]);
    const Player turn = state.getTurn();
    if (EffectUtil::isKingInCheck(turn, state))
      break;

    const Position target = state.getKingPosition(alt(turn));
    const Position dropTo 
      = directionTable.nextPosition(turn, target, D);
    const Move m = newDrop(dropTo, PAWN, turn);
    CPPUNIT_ASSERT(PlayerMoveAdaptor<Check>::isMember(state, m));
    if (state.isAlmostValidMove<false>(m))
    {
      CPPUNIT_ASSERT_EQUAL(isPawnCheckmate(state, m),
			   isPawnCheckmateTest(state, m));
    }
  }
}

void PawnDropCheckmateTest::testFile()
{
  extern bool isShortTest;
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=1000;
  if (isShortTest) 
    count=5;
  std::string fileName;
  while((ifs >> fileName) && (++i<count))
  {
    if(fileName == "") 
      break;
    if (! isShortTest)
      std::cerr << fileName << " ";
    testFile("../data/kifdat/" + fileName);
    std::cerr << '.';
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
