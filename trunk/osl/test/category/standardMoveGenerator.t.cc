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
  size_t length;
  boost::scoped_array<size_t> data;
  size_t width;
  explicit Histogram(size_t w)
    : length(2000/w+1), // 多くても気にしない
      data(new size_t[length]), width(w) 
  {
    std::fill(&data[0], &data[0]+length, 0);
  }
  void add(size_t prob)
  {
    size_t i = prob/width;
    if (i >= length)
      i = length-1;
    ++data[i];
  }
  void show(std::ostream& os)
  {
    size_t prob=0;
    for (size_t i=0; i<length; ++i, prob+= width)
    {
      os << prob << " " << data[i] << "\t";
    }
    os << "\n";
  }
};


/**
 * 指手に対して各カテゴリがどの確率を付けたかを調べる
 */
class ProbOfEachCategory
{
public:
  struct CallBack
  {
    virtual ~CallBack() {}
    virtual void found(const char *name, int prob){}
    virtual void notFound(const char *name) {}
  };
private:
  const CategoryEnv& env;
  Move target;
  CallBack *function;
public:
  ProbOfEachCategory(const CategoryEnv& e, Move t, CallBack *f)
    : env(e), target(t), function(f)
  {
  }
  template <typename Head, typename Tail>
  void analyze(CategoryList<Head, Tail>)
  {
    analyze(Head());
    analyze(Tail());
  }
private:
  template <typename Head>
  void analyze(Head)
  {
    MoveLogProbVector moves;
    CategoryUtil<Head>::generate(env,moves);
    for (size_t i=0; i<moves.size(); ++i)
    {
      if (moves[i].getMove() == target)
      {
	function->found(Head::getName(), moves[i].getLogProb());
	return;
      }
    }
    function->notFound(Head::getName());
  }
  void analyze(NullCategory)
  {
  }
  template <typename SubCategories>
  void analyze(Classify<SubCategories>)
  {
    analyzeClassify(SubCategories());
  }
  template <typename Head, typename Tail>
  void analyzeClassify(CategoryList<Head,Tail>)
  {
    const std::pair<bool,int> r = CategoryUtil<Head>::getProbIf(env,target);
    if (r.first)
      function->found(Head::getName(), r.second);
    else
      function->notFound(Head::getName());
    analyzeClassify(Tail());
  }
  void analyzeClassify(NullCategory)
  {
  }
};

struct Reporter : public ProbOfEachCategory::CallBack
{
  void found(const char *name, int prob)
  {
    std::cerr << name << " " << prob << "\n";
  }
  void notFound(const char *name)
  {
    std::cerr << name << " N/A\n";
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
  Reporter reporter;
  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move move = moves[i];
    MoveLogProbSet generated;
    CategoryListUtil::gatherAllMoves<StandardMoveGenerator>(env, generated);
    const MoveLogProb *found = generated.find(move);
    CPPUNIT_ASSERT(found);
    h.add(found->getLogProb());
    if ((! isShortTest) && (found->getLogProb() > 1000))
    {
      std::cerr << state << *found << "\n";
      const int diff
	= PieceEval::computeDiffAfterMoveForRP(state, getPlayer(move), move);
      std::cerr << "soma " << diff << "\n";
      ProbOfEachCategory a(env, move, &reporter);
      a.analyze(StandardMoveGenerator());
      std::cerr << "\n";
    }
    // CPPUNIT_ASSERT(found->getLogProb() < 1500);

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
    testFile("./kifdat/" + fileName);
  }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
