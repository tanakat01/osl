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
#include "osl/state/numEffectState.h"
#include "osl/moveLogProb.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaIOError.h"
#include "osl/record/kanjiPrint.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/apply_move/applyMove.h"
#include <boost/format.hpp>
#include <iostream>
#include <string>
#include <map>
#include <unistd.h>
using namespace osl;
using namespace osl::category;
using namespace osl::category::analyzer;

#define BOOST_FORMAT_BUG

/**
 * @file 
 * カテゴリの成績を測る
 */

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-va] [-C name] [-l limit] [-O order-limit] [-f skip] csafiles\n"
       << "-v verbose output\n"
       << "-V very verbose output\n"
       << "-a analyze all legal moves\n"
       << "-C show state if category of given name generates recorded move\n"
       << endl;
  exit(1);
}

/** print state if generated move has a greater probability limit than this */
int limit = 0;
/** print state if generated move has a greater order than this */
int orderLimit=0;
/** skip first n moves */
size_t firstSkip = 0;
bool verbose = false;
bool very_verbose = false;
bool all_moves = false;
std::string focused_category = "";

stat::Average total_prob_average, total_all_prob_average,
  total_order_average, total_generated_average;
const size_t ph_width = 200, ph_length=8;
/** 棋譜の指手の確率 */
stat::Histogram total_prob_histogram(ph_width, ph_length);
/** 作成した全ての指手の確率 */
stat::Histogram total_all_prob_histogram(ph_width, ph_length);
const size_t oh_width = 10, oh_length=10;
stat::Histogram total_order_histogram(oh_width, oh_length);
stat::Histogram total_generated_histogram(oh_width, oh_length);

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
  /** 一時データ本当は別のクラスに分けるべき */
  Move analysis_target;
  const CategoryEnv *current_env;
public:
  /** OrderOfMove::Output としての働き やはり別のクラスに分けるべき */
  void generatorOfEachMove(const char *name, const MoveLogProb& move)
  {
    if (analysis_target == move.getMove())
    {
      book[name].prob.add(move.getLogProb());
      book[name].order.add(order);
      if (focused_category == name)
      {
	std::cerr << *current_env->state << move << "\n";
	if (current_env->history->lastMove().isNormal())
	  std::cerr << " " << current_env->history->lastMove() << "\n";
      }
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
    analysis_target = target;
    current_env = &env;
    OrderOfMove order_analyzer(env, target, *this);
    const MoveLogProb result = order_analyzer.generate(StandardMoveGenerator());
    *order = this->order;
    *generated = this->generated;
    if (! result.validMove())
      return MoveLogProb(target, 2000);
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
      const char *format = "%c%22s  % 8d  % 8d  %5.1f  % 6.1f  % 6.1f\n";
      const char good_category 
	= ((ratio >= 10.0) 
	   ? '*' 
	   : (ratio < 5.0) ? '-' : ' ');
#ifndef BOOST_FORMAT_BUG
      os << boost::format(format)
	% good_category
	% p->second.first
	% hit % red % ratio
	% p->second.second->order.getAverage()
	% p->second.second->prob.getAverage();
#else
      std::string line(800, ' ');
      snprintf(&line[0], line.size(), format, good_category,
	       p->second.first.c_str(),  hit, red, ratio,
	       p->second.second->order.getAverage(),
	       p->second.second->prob.getAverage());
      os << line.c_str();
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
  while ((c = getopt(argc, argv, "aC:l:f:O:sVvh")) != EOF)
  {
    switch(c)
    {
    case 'a':	all_moves = true;
      break;
    case 'C':	focused_category = std::string(optarg);
      break;
    case 'l':	limit = atoi(optarg);
      break;
    case 'f':	firstSkip = atoi(optarg);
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
  nice(20);
  
  for (int i=0; i<argc; ++i)
  {
    if ((! verbose) && (i % 128 == 0))
      std::cerr << '.';
    testFile(argv[i]);
  }

  std::cout << "\n"
	    << "average order " << total_order_average.getAverage() << "\n";
  total_order_histogram.show(std::cout);
  std::cout << "average generated moves " << total_generated_average.getAverage() << "\n";
  total_generated_histogram.show(std::cout);
  std::cout << "average probability of recorded moves " << total_prob_average.getAverage() << "\n";
  total_prob_histogram.show(std::cout);
  std::cout << "average probability of all moves " << total_all_prob_average.getAverage() << "\n";
  total_all_prob_histogram.show(std::cout);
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
  CategoryEnv env(&state, 2000, &history);

  stat::Histogram prob_histogram(ph_width,ph_length);
  stat::Histogram order_histogram(oh_width, oh_length);
  stat::Histogram generated_histogram(oh_width, oh_length);
  stat::Average order_average, generated_average, prob_average;

  for (size_t i=0; i<moves.size(); ++i)
  {
    const Move move = moves[i];
    assert(state.isValidMove(move));
    env.quiet = true;
    /** 定跡が終ってから */
    if (i >= firstSkip)
    {
      int order=0, generated = 0;
      const MoveLogProb found = 
	book.analyzeMove<StandardMoveGenerator>(env, move, &order, &generated);

      assert(found.validMove() 
	     || (std::cerr << state << move << " " << found << " " << filename << "\n",0));
      order_histogram.add(order);
      order_average.add(order);
      generated_histogram.add(generated);
      generated_average.add(generated);
      prob_histogram.add(found.getLogProb());
      prob_average.add(found.getLogProb());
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

      MoveLogProbSet all_moves;
      CategoryListUtil::gatherAllMoves<StandardMoveGenerator>(env, all_moves);
      for (MoveLogProbSet::const_iterator p=all_moves.begin(); 
	   p!=all_moves.end(); ++p)
      {
	total_all_prob_histogram.add(p->getLogProb());
	total_all_prob_average.add(p->getLogProb());
      }
    }
    ApplyMoveOfTurn::doMove(state, move);
    history.push(move);
  }
  if (verbose)
  {
    std::cout << "arevage order " << order_average.getAverage() << "\t";
    std::cout << "arevage prob. " << prob_average.getAverage() << "\n";
  }
  
  total_order_average.merge(order_average);
  total_order_histogram.merge(order_histogram);
  total_generated_average.merge(generated_average);
  total_generated_histogram.merge(generated_histogram);
  total_prob_average.merge(prob_average);
  total_prob_histogram.merge(prob_histogram);
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
