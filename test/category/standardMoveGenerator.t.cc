#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryUtil.h"
#include "osl/category/probTable.tcc"
#include "osl/category/probOfEachCategory.h"
#include "osl/category/orderOfMove.h"
#include "osl/stat/histogram.h"
#include "osl/stat/average.h"
#include "osl/moveStack.h"
#include "osl/moveLogProbSet.h"
#include "osl/pieceEval.h"
#include "osl/record.h"
#include "osl/csa.h"
#include <cppunit/TestCase.h>
#include <cppunit/extensions/HelperMacros.h>
#include <boost/scoped_array.hpp>
#include <string>
#include <fstream>

class StandardMoveGeneratorTest : public CppUnit::TestFixture 
{
  CPPUNIT_TEST_SUITE(StandardMoveGeneratorTest);
  CPPUNIT_TEST(testCover);
  CPPUNIT_TEST_SUITE_END();
public:
  void testCover();
};

CPPUNIT_TEST_SUITE_REGISTRATION(StandardMoveGeneratorTest);

using namespace osl;
using namespace osl::category;
extern bool isShortTest;


static void testFile(std::string const& fileName)
{
  const Record rec=CsaFile(fileName).getRecord();
  NumEffectState state(rec.getInitialState());
  const std::vector<osl::Move> moves=rec.getMoves();
  MoveStack history;
  const size_t limit = 1500;	// 理想は800位?
  CategoryEnv env(&state, limit, &history);

  stat::Histogram stat(200,10);
  stat::Average orderAverage;
  ProbOfEachCategory::Reporter reporter(std::cerr);
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move move = moves[i];

    // 合法手生成のテスト
    {
      MoveLogProbSet allMoves;
      CategoryListUtil::gatherAllMoves<StandardMoveGenerator>(env, allMoves);
      for (MoveLogProbSet::iterator p=allMoves.begin(); p!=allMoves.end(); ++p)
	CPPUNIT_ASSERT(state.isAlmostValidMove(p->getMove()));
    }
    // 確率のテスト
    int order=0, generated=0;
    const char *category=0;
    OrderOfMove orderAnalyzer(env, move, &order, &generated, category);
    const MoveLogProb found = orderAnalyzer.generate(StandardMoveGenerator());
    CPPUNIT_ASSERT(found.validMove()
		   || (std::cerr << state << move << "\n", 0));
    stat.add(found.getLogProb());
    // std::cerr << "order " << order << " " << category << "\n";
    orderAverage.add(order);

    if ((! isShortTest) && (found.getLogProb() > 1500))
    {
      std::cerr << state << found << "\n";
      ProbOfEachCategory a(env, move, &reporter);
      a.analyze(StandardMoveGenerator());
      std::cerr << "\n";
    }
    // CPPUNIT_ASSERT(found.getLogProb() < 1500);

    state.doMove(move);
    history.push(move);
  }
  if (! isShortTest)
  {
    std::cout << "arevage order " << orderAverage.getAverage() << "\n";
    stat.show(std::cout);
  }
  CPPUNIT_ASSERT(orderAverage.getAverage() < 20);
}

void StandardMoveGeneratorTest::testCover()
{
  std::ifstream ifs("./kifdat/FILES");
  std::string fileName;
  for(int i=0;i<100 && (ifs >> fileName) ; i++){
    testFile("./kifdat/" + fileName);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
