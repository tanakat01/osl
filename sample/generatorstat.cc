#include "osl/category/standardMoveGenerator.h"
#include "osl/category/categoryListUtil.h"
#include "osl/category/probOfEachCategory.h"
#include "osl/category/orderOfMove.h"
#include "osl/category/categoryUtil.h"
#include "osl/stat/histogram.h"
#include "osl/stat/average.h"
#include "osl/moveStack.h"
#include "osl/pieceEval.h"
#include "osl/numEffectState.h"
#include "osl/moveLogProb.h"
#include "osl/csa.h"
#include "osl/csaIOError.h"
#include "osl/kanjiPrint.h"
#include <boost/format.hpp>
#include <string>
#include <map>
using namespace osl;
using namespace osl::category;

/**
 * @file 
 * カテゴリの成績を測る
 */

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-l limit] [-f skip] csafiles"
       << endl;
  exit(1);
}

/** print state if generated move has a greater limit than this */
int limit = 0;
/** skip first n moves */
size_t firstSkip = 0;
bool verbose = false;

stat::Average totalOrderAverage, totalProbAverage;
const size_t phWidth = 200, phLength=8;
stat::Histogram totalProbHistogram(phWidth, phLength);
const size_t ohWidth = 10, ohLength=8;
stat::Histogram totalOrderHistogram(ohWidth, ohLength);

void testFile(const char *fileName);

struct CategoryRollBook : private ProbOfEachCategory::CallBack
{
  struct Data
  {
    stat::Average prob, order;
  };
  typedef std::map<std::string, Data> map_t;
  map_t book;
  void found(const char *name, int prob)
  {
    book[name].prob.add(prob);
  }
  void registerOrder(const char *name, int order)
  {
    book[name].order.add(order);
  }
  template <class MG>
  void analyzeMove(const CategoryEnv& env, Move move)
  {
    ProbOfEachCategory a(env, move, this);
    a.analyze(MG());
  }
  typedef std::multimap<int, std::pair<std::string, double>, std::greater<int> >
    sorter_t;
  void show(std::ostream& os, const sorter_t& sorter) const
  {
    for (sorter_t::const_iterator p=sorter.begin(); p!=sorter.end(); ++p)
    {
	os << boost::format("%22s  % 5.1f  % 8d\n") 
	  % p->second.first 
	  % p->second.second
	  % p->first;
    }
  }
  void show(std::ostream& os) const
  {
    sorter_t sorter;
    os << "\nname  norder  match\n";
    for (map_t::const_iterator p=book.begin(); p!=book.end(); ++p)
    {
      if (p->second.order.numElements())
	sorter.insert(std::make_pair(p->second.order.numElements(),
				     std::make_pair(p->first,
						    p->second.order.getAverage())));
    }
    show(os, sorter);
    sorter.clear();
    os << "\nname prob.  match\n";
    for (map_t::const_iterator p=book.begin(); p!=book.end(); ++p)
    {
      if (p->second.prob.numElements())
	sorter.insert(std::make_pair(p->second.prob.numElements(),
				     std::make_pair(p->first,
						    p->second.prob.getAverage())));
    }
    show(os, sorter);
  }
};

CategoryRollBook book;

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  extern char *optarg;
  extern int optind;
    
  char c;
  while ((c = getopt(argc, argv, "l:f:svh")) != EOF)
  {
    switch(c)
    {
    case 'l':	limit = atoi(optarg);
      break;
    case 'f':	firstSkip = atoi(optarg);
      break;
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
    testFile(argv[i]);

  std::cout << "\n"
	    << "order average " << totalOrderAverage.getAverage() << "\n";
  totalOrderHistogram.show(std::cout);
  std::cout << "prob. average " << totalProbAverage.getAverage() << "\n";
  totalProbHistogram.show(std::cout);
  book.show(std::cout);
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
  std::vector<osl::Move> moves=rec.getMoves();

  KanjiPrint printer(std::cout);
  MoveStack history;
  CategoryEnv env(&state, 2000, &history);

  stat::Histogram probHistogram(phWidth,phLength);
  stat::Histogram orderHistogram(ohWidth, ohLength);
  stat::Average orderAverage, probAverage;
  ProbOfEachCategory::Reporter reporter(std::cout);

  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move move = moves[i];
    assert(state.isValidMove(move));
    /** 定跡が終ってから */
    if (i >= firstSkip)
    {
      int order=0;
      const char *category=0;
      OrderOfMove orderAnalyzer(env, move, &order, category);
      const MoveLogProb found = orderAnalyzer.generate(StandardMoveGenerator());
      assert(found.validMove() 
	     || (std::cerr << state << move << " " << found << " " << filename << "\n",0));
      orderHistogram.add(order);
      orderAverage.add(order);
      probHistogram.add(found.getLogProb());
      probAverage.add(found.getLogProb());
      book.registerOrder(category, order);
      book.analyzeMove<StandardMoveGenerator>(env, move);

      if (limit && (found.getLogProb() > limit))
      {
	printer.print(state);
	std::cout << found << "\n";
	const int diff
	  = PieceEval::computeDiffAfterMoveForRP(state, getPlayer(move), move);
	std::cout << "soma " << diff << "\n";
	ProbOfEachCategory a(env, move, &reporter);
	a.analyze(StandardMoveGenerator());
	std::cout << "\n";
      }
    }
    state.doMove(move);
    history.push(move);
  }
  std::cout << "arevage order " << orderAverage.getAverage() << "\t";
  std::cout << "arevage prob. " << probAverage.getAverage() << "\n";

  totalOrderAverage.merge(orderAverage);
  totalProbAverage.merge(probAverage);
  totalOrderHistogram.merge(orderHistogram);
  totalProbHistogram.merge(probHistogram);
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
