#include "osl/repetitionCounter.h"
#include "osl/record/csa.h"
#include "osl/record/csaString.h"
#include "osl/move_classifier/check.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/effectUtil.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>

class RepetitionCounterTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(RepetitionCounterTest);
  CPPUNIT_TEST(testCsaFiles);
  CPPUNIT_TEST(testMoveInfo);
  CPPUNIT_TEST_SUITE_END();
 public:
  void testCsaFiles();
  void testMoveInfo();
  void testFile(const std::string& filename);
};

using namespace osl;
using namespace osl::record;
extern bool isShortTest;

CPPUNIT_TEST_SUITE_REGISTRATION(RepetitionCounterTest);

void RepetitionCounterTest::testMoveInfo()
{
  using namespace osl::move_classifier;
  const char *stateString = 
    "P1-KY *  *  *  *  *  * +NY * \n"
    "P2 * -OU-KI-KI *  *  *  * +RY\n"
    "P3 * -GI-KE+KI *  *  *  * +HI\n"
    "P4 *  * -FU-KY-FU *  * -FU * \n"
    "P5-FU-FU * -KE * -FU *  *  * \n"
    "P6 *  * +FU-FU+FU * -FU *  * \n"
    "P7+FU+FU *  *  *  *  *  *  * \n"
    "P8+KY+GI+GI-UM *  *  *  *  * \n"
    "P9+OU+KE *  *  *  *  * +KE * \n"
    "P-00FU\n"
    "P-00FU\n"
    "P-00FU\n"
    "P-00FU\n"
    "P-00FU\n"
    "P-00FU\n"
    "P-00GI\n"
    "P+00KI\n"
    "P-00KA\n"
    "+\n";
  HashEffectState state((CsaString(stateString).getInitialState()));
  const Move m = newDrop(newPosition(7,1),GOLD,BLACK);
  RepetitionCounter::MoveInfo info(m, state);
  CPPUNIT_ASSERT_EQUAL(false, info.blackWillLose);
  CPPUNIT_ASSERT_EQUAL(false, info.whiteWillLose);
  
  CPPUNIT_ASSERT_EQUAL(false, PlayerMoveAdaptor<Check>::isMember(state, m));
  CPPUNIT_ASSERT_EQUAL(false, EffectUtil::isKingInCheck(WHITE,state));
}

void RepetitionCounterTest::testFile(const std::string& filename)
{
  typedef RepetitionCounter::list_t list_t;

  Record rec=CsaFile(filename).getRecord();
  HashEffectState state(rec.getInitialState());
  vector<osl::Move> moves=rec.getMoves();
  vector<SimpleState> states;
  RepetitionCounter counter;
  for (size_t i=0;i<moves.size();i++)
  {
    const Move move=moves[i];
#if 0
    if (i == 126)
      std::cerr << "\n" << state << move << "\n";
#endif
    counter.push(i, state, move);
    state.doMove(move);
    states.push_back(state);
    const HashKey& key = state.getHash();
    if (counter.countRepetition(key) > 1)
    {
      const list_t& l = counter.getRepetitions(key);
      assert(l.size() > 1);
      list_t::const_iterator p=l.begin();
      const SimpleState& s0 = states.at(p->second);
      ++p;
      for (; p!= l.end(); ++p)
      {
	CPPUNIT_ASSERT(s0 == states.at(p->second));
      }      
      if (counter.countRepetition(key) >= 4)
      {
	const RepetitionCounter::MoveInfo info = counter.getLastMoveInfo(key);
	if (info.blackWillLose || info.whiteWillLose) 
	{
	  std::cerr << "王手がらみの4回目\n";
	  counter.printMatches(key);
	}
#if 0
	CPPUNIT_ASSERT_EQUAL(false, info.blackWillLose);
	CPPUNIT_ASSERT_EQUAL(false, info.whiteWillLose);
#endif
      }
    }
  }
}

void RepetitionCounterTest::testCsaFiles()
{
  extern bool isShortTest;
  std::ifstream ifs("../data/kifdat/FILES");
  CPPUNIT_ASSERT(ifs);
  int i=0;
  int count=1000;
  if (isShortTest)
      count=10;
  std::string filename;
  while((ifs >> filename) && (++i<count)) {
    if(filename == "") 
	break;
    if (! isShortTest)
      std::cerr << filename << " ";
    testFile("../data/kifdat/" + filename);
  }
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
