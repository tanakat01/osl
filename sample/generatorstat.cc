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
const size_t histogramWidth = 200, histogramLength=8;
stat::Histogram totalHistogram(histogramWidth, histogramLength);

void testFile(const char *fileName);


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
  std::cout << "prob. average " << totalProbAverage.getAverage() << "\n";
  totalHistogram.show(std::cout);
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

  stat::Histogram histogram(histogramWidth,histogramLength);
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
      orderAverage.add(order);
      histogram.add(found.getLogProb());
      probAverage.add(found.getLogProb());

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
  std::cout << "arevage order " << orderAverage.getAverage() << "\n";
  std::cout << "arevage prob. " << probAverage.getAverage() << "\n";
  std::cout << "prob. histogram ";
  histogram.show(std::cout);

  totalOrderAverage.merge(orderAverage);
  totalProbAverage.merge(probAverage);
  totalHistogram.merge(histogram);
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
