#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryUtil.h"
#include "osl/category/probTable.tcc"
#include "osl/moveStack.h"
#include "osl/pieceEval.h"
#include "osl/moveLogProbSet.h"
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

/**
 * 0 から 2000 までのヒストグラム
 */
struct Histogram
{
  boost::scoped_array<int> data;
  int width;
  int length;
  Histogram(int w)
    : data(new int[2000/w+1]), width(w), length(2000/w+1) // 多くても気にしない
  {
    std::fill(&data[0], &data[0]+length, 0);
  }
  void add(int prob)
  {
    ++data[prob/width];
  }
  void show(std::ostream& os)
  {
    int prob=0;
    for (int i=0; i<length; ++i, prob+= width)
    {
      os << prob << " " << data[i] << "\t";
    }
    os << "\n";
  }
};

struct Analyzer
{
  template <typename Head, typename Tail>
  void analyze(CategoryList<Head, Tail>, const CategoryEnv& env,
	       Move m)
  {
    analyze(Head(), env, m);
    analyze(Tail(), env, m);
  }
  template <typename Head>
  void analyze(Head, const CategoryEnv& env, Move m)
  {
    MoveLogProbVector moves;
    CategoryUtil<Head>::generate(env,moves);
    for (size_t i=0; i<moves.size(); ++i)
    {
      if (moves[i].getMove() == m)
	std::cerr << Head::getName() << " " << moves[i].getLogProb() << "\n";
    }
  }
  void analyze(NullCategory, const CategoryEnv& env, Move m)
  {
  }
  template <typename SubCategories>
  void analyze(Classify<SubCategories>, const CategoryEnv& env, Move m)
  {
    analyzeClassify(SubCategories(), env, m);
  }
  template <typename Head, typename Tail>
  void analyzeClassify(CategoryList<Head,Tail>, const CategoryEnv& env, Move m)
  {
    const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,m);
    if (r.first)
    {
      std::cerr << Head::getName() << " " << r.second << "\n";
    }
    analyzeClassify(Tail(), env, m);
  }
  void analyzeClassify(NullCategory, const CategoryEnv& env, Move m)
  {
  }
};

static void testFile(std::string const& fileName)
{
  const Record rec=CsaFile(fileName).getRecord();
  NumEffectState state(rec.getInitialState());
  const std::vector<osl::Move> moves=rec.getMoves();
  MoveStack history;
  const size_t limit = 2000;	// 本当は1500くらいに下げたい
  CategoryEnv env(&state, limit, &history);

  Histogram h(200);
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move move = moves[i];
    MoveLogProbSet generated;
    CategoryListUtil::gatherAllMoves<StandardMoveGenerator>(env, generated);
    const MoveLogProb *found = generated.find(move);
    CPPUNIT_ASSERT(found);
    h.add(found->getLogProb());
    if ((! isShortTest) && (found->getLogProb() > 1500))
    {
      std::cerr << state << *found << "\n";
      const int diff
	= PieceEval::computeDiffAfterMoveForRP(state, getPlayer(move), move);
      std::cerr << "soma " << diff << "\n\n";
      Analyzer a;
      a.analyze(StandardMoveGenerator(), env, move);
    }
    CPPUNIT_ASSERT(found->getLogProb() < 1500);

    state.doMove(move);
    history.push(move);
  }
  if (! isShortTest)
  {
    h.show(std::cout);
  }
}

void StandardMoveGeneratorTest::testCover()
{
  std::ifstream ifs("./kifdat/FILES");
  std::string fileName;
  for(int i=0;i<100 && (ifs >> fileName) ; i++){
    if(fileName == "") 
      break;
    testFile("./kifdat/" + fileName);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
