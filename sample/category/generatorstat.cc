#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/categoryUtil.h"
#include "osl/category/analyzer/probOfEachCategory.h"
#include "osl/category/analyzer/orderOfMove.h"
#include "osl/stat/histogram.h"
#include "osl/stat/average.h"
#include "osl/container/moveStack.h"
#include "osl/container/moveLogProbSet.h"
#include "osl/eval/pieceEval.h"
#include "osl/eval/progressEval.h"
#include "osl/state/numEffectState.h"
#include "osl/moveLogProb.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaIOError.h"
#include "osl/record/kanjiPrint.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/apply_move/applyMove.h"
#include <boost/format.hpp>
#include <boost/version.hpp>
#include <iostream>
#include <string>
#include <map>
using namespace osl;
using namespace osl::eval;
using namespace osl::category;
using namespace osl::category::analyzer;

#if (BOOST_VERSION / 100) < 1033 // 1033?
// BOOST_FORMAT did not work in linux x64 in some old version
#  define BOOST_FORMAT_BUG
#endif

/**
 * @file 
 * カテゴリの成績を測る
 */

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-va] [-l limit] [-O order-limit] [-f skip] csafiles\n"
       << "-v verbose output\n"
       << "-V very verbose output\n"
       << "-a analyze all legal moves\n"
       << endl;
  exit(1);
}

/** print state if generated move has a greater probability limit than this */
int limit = 0;
/** print state if generated move has a greater order than this */
int orderLimit=0;
/** skip first n moves */
size_t first_skip = 0;
bool verbose = false;
bool very_verbose = false;
bool all_moves = false;

stat::Average totalProbAverage, totalAllProbAverage,
  totalOrderAverage, totalGeneratedAverage;
const size_t phWidth = 200, phLength=8;
/** 棋譜の指手の確率 */
stat::Histogram totalProbHistogram(phWidth, phLength);
/** 作成した全ての指手の確率 */
stat::Histogram totalAllProbHistogram(phWidth, phLength);
const size_t ohWidth = 10, ohLength=10;
stat::Histogram totalOrderHistogram(ohWidth, ohLength);
stat::Histogram totalGeneratedHistogram(ohWidth, ohLength);

void testFile(const char *fileName);

struct CategoryRollBook : private OrderOfMove::Output
{
  struct Data
  {
    /** カテゴリが正解手に付けた確率 */
    stat::Average prob;
    /** その時の順位 */
    stat::Average order;
    /** 正解手よりも良い確率の手を作ってしまった数 */
    int redherring;
    Data() : redherring(0)
    {
    }
  };
private:
  typedef std::map<std::string, Data> map_t;
  map_t book;
public:
  /** 一時データ本当は別のクラスに分けるべき */
  Move analysisTarget;
  /** OrderOfMove::Output としての働き やはり別のクラスに分けるべき */
  void generatorOfEachMove(const char *name, const MoveLogProb& move)
  {
    if (analysisTarget == move.getMove())
    {
      book[name].prob.add(move.getLogProb());
      book[name].order.add(order);
    }
    else
    {
      book[name].redherring++;
    }
  }
public:
  CategoryRollBook();
  template <class MG>
  MoveLogProb analyzeMove(const CategoryEnv& env, Move target,
			  int *order, int *generated)
  {
    this->order = 0;
    this->generated = 0;
    analysisTarget = target;
    OrderOfMove orderAnalyzer(env, target, *this);
    const MoveLogProb result = orderAnalyzer.generate(StandardMoveGenerator());
    *order = this->order;
    *generated = this->generated;
    return result;
  }
  typedef std::multimap<int, std::pair<std::string, const Data*>, 
			std::greater<int> > sorter_t;
  void show(std::ostream& os, const sorter_t& sorter) const
  {
    os << "\nname 正解生成回数 高確率手作成回数 正解以上の確率の手の正解率 順番 確率\n";
    for (sorter_t::const_iterator p=sorter.begin(); p!=sorter.end(); ++p)
    {
      const int hit = p->first;
      const int red = p->second.second->redherring;
      const double ratio = 100.0*static_cast<double>(hit)/(hit+red);
#ifndef BOOST_FORMAT_BUG
      os << boost::format("%22s  % 8d  % 8d  %5.1f  % 6.1f  % 6.1f\n") 
	% p->second.first
	% hit % red % ratio
	% p->second.second->order.getAverage()
	% p->second.second->prob.getAverage();
#else
      os << p->second.first
	 << " " <<  hit << " " << red << " " << ratio
	 << " " <<  p->second.second->order.getAverage()
	 << " " <<  p->second.second->prob.getAverage() << "\n";
#endif
    }
  }
  void show(std::ostream& os) const
  {
    sorter_t sorter;
    for (map_t::const_iterator p=book.begin(); p!=book.end(); ++p)
    {
      sorter.insert(std::make_pair(p->second.order.numElements(),
				   std::make_pair(p->first, &p->second)));
    }
    show(os, sorter);
  }
};
CategoryRollBook::CategoryRollBook()
{
}

CategoryRollBook book;

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  extern char *optarg;
  extern int optind;
    
  char c;
  while ((c = getopt(argc, argv, "al:f:O:sVvh")) != EOF)
  {
    switch(c)
    {
    case 'a':	all_moves = true;
      break;
    case 'l':	limit = atoi(optarg);
      break;
    case 'f':	first_skip = atoi(optarg);
      break;
    case 'O':	orderLimit = atoi(optarg);
      break;
    case 'V':	very_verbose = true;
      // fall through
    case 'v':	verbose = true;
      break;
    default:	error_flag = true;
    }
  }
  argc -= optind;
  argv += optind;

  if (error_flag || (argc < 1))
    usage(program_name);

  for (int i=0; i<argc; ++i)
  {
    if ((! verbose) && (i % 128 == 0))
      std::cerr << '.';
    testFile(argv[i]);
  }

  std::cout << "\n"
	    << "average order " << totalOrderAverage.getAverage() << "\n";
  totalOrderHistogram.show(std::cout);
  std::cout << "average generated moves " << totalGeneratedAverage.getAverage() << "\n";
  totalGeneratedHistogram.show(std::cout);
  std::cout << "average probability of recorded moves " << totalProbAverage.getAverage() << "\n";
  totalProbHistogram.show(std::cout);
  std::cout << "average probability of all moves " << totalAllProbAverage.getAverage() << "\n";
  totalAllProbHistogram.show(std::cout);
  book.show(std::cout);
}

void analyze_move(const CategoryEnv& env, const NumEffectState& state, Move move)
{
  csaShow(std::cout, move);
  ProbOfEachCategory::Reporter reporter(std::cout, very_verbose);
  const int diff
    = PieceEval::computeDiffAfterMoveForRP(state, move);
  std::cout << " soma " << diff << "\n";
  ProbOfEachCategory a(env, move, &reporter);
  a.analyze(StandardMoveGenerator());
  std::cout << "\n";
}
void analyze_all_moves(const CategoryEnv& env, const NumEffectState& state)
{
  MoveVector moves;
  LegalMoves::generate(state, moves);

  for (unsigned int i=0; i<moves.size(); ++i)
  {
    analyze_move(env, state, moves[i]);
  }
}

void testFile(const char *filename)
{
  Record rec;
  try
  {
    rec = CsaFile(filename).getRecord();
  }
  catch (CsaIOError& e)
  {
    std::cerr << "skip " << filename <<"\n";
    std::cerr << e.what() << "\n";
    return;
  }
  catch (...)
  {
    throw;
  }
  
  NumEffectState state(rec.getInitialState());
  vector<osl::Move> moves=rec.getMoves();

  record::KanjiPrint printer(std::cout);
  MoveStack history;
  ProgressEval eval(state);

  stat::Histogram probHistogram(phWidth,phLength);
  stat::Histogram orderHistogram(ohWidth, ohLength);
  stat::Histogram generatedHistogram(ohWidth, ohLength);
  stat::Average orderAverage, generatedAverage, probAverage;

  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move move = moves[i];
    assert(state.isValidMove(move));
    /** 定跡が終ってから */
    if (i >= first_skip)
    {
      CategoryEnv env(&state, 2000, &history, eval.progress32());

      int order=0, generated = 0;
      const MoveLogProb found = 
	book.analyzeMove<StandardMoveGenerator>(env, move, &order, &generated);

      assert(found.validMove() 
	     || (std::cerr << state << move << " " << found << " " << filename << "\n",0));
      orderHistogram.add(order);
      orderAverage.add(order);
      generatedHistogram.add(generated);
      generatedAverage.add(generated);
      probHistogram.add(found.getLogProb());
      probAverage.add(found.getLogProb());
      if (verbose
	  || (limit && (found.getLogProb() > limit))
	  || (orderLimit && (order > orderLimit)))
      {
	printer.print(state);
	std::cout << found << "\n";
	if (all_moves)
	  analyze_all_moves(env, state);
	else
	  analyze_move(env, state, move);
      }

      MoveLogProbSet allMoves;
      CategoryListUtil::gatherAllMoves<StandardMoveGenerator>(env, allMoves);
      for (MoveLogProbSet::const_iterator p=allMoves.begin(); 
	   p!=allMoves.end(); ++p)
      {
	totalAllProbHistogram.add(p->getLogProb());
	totalAllProbAverage.add(p->getLogProb());
      }
    }
    ApplyMoveOfTurn::doMove(eval, state, move);
    ApplyMoveOfTurn::doMove(state, move);
    history.push(move);
  }
  if (verbose)
  {
    std::cout << "arevage order " << orderAverage.getAverage() << "\t";
    std::cout << "arevage prob. " << probAverage.getAverage() << "\n";
  }
  
  totalOrderAverage.merge(orderAverage);
  totalOrderHistogram.merge(orderHistogram);
  totalGeneratedAverage.merge(generatedAverage);
  totalGeneratedHistogram.merge(generatedHistogram);
  totalProbAverage.merge(probAverage);
  totalProbHistogram.merge(probHistogram);
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
