#include "osl/standardMoveGenerator.h"
#include "osl/moveGeneratorUtil.h"
#include "osl/evalHashEffectState.h"
#include "osl/moveLogProb.h"
#include "osl/csa.h"
#include "osl/csaIOError.h"
#include "osl/kanjiPrint.h"

using namespace osl;

/**
 * @file 
 *
 */

size_t limit = 500;
/** skip first n moves */
size_t firstSkip = 20;
bool sortMoves = true;

void testFile(const char *fileName);

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-l limit] [-f skip] [-s] csafiles"
       << "-s no sort\n"
       << endl;
  exit(1);
}

size_t totalNumFound = 0;
size_t totalTried = 0;
size_t totalMovesBefore = 0;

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
    case 's':	sortMoves = false;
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

  std::cerr << "total\n";
  std::cerr << "generated: "
	    << totalNumFound << " / " << totalTried
	    << " = " << static_cast<double>(totalNumFound)/totalTried
	    << "\n";
  std::cerr << "average order: "
	    << static_cast<double>(totalMovesBefore) / totalNumFound << "\n";
}

struct MoveLookUp
{
  Move expected;
  bool *found;
  int *ith;
  MoveLookUp(Move m, bool *f, int *i) : expected(m), found(f), ith(i)
  {
  }
  bool operator()(const char *name, MoveLogProbVector& moves)
  {
    if (sortMoves)
      moves.sortByProbability();
    
    for (size_t i=0; i<moves.size(); ++i)
    {
      *ith += 1;
      if (moves[i].getMove() == expected)
      {
	*found = true;
	return false;
      }
    }
    return true;		// try next
  }
};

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
  
  BitSimpleState state=rec.getInitialState();
  NumEffectState neState(state);
  EvalHashEffectState eState((HashEffectState(neState)));
  std::vector<osl::Move> moves=rec.getMoves();

  int numFound = 0;
  int movesBoforeMoved = 0;
  KanjiPrint printer(std::cout);
  for (size_t i=0; i<moves.size(); ++i)
  {
    /** 定跡の間は気にしない */
    if (i < firstSkip)
    {
      eState.doMove(moves[i]);
      continue;
    }

    int ith=0;
    bool found=false;
    const Move lastMove = (i == 0) ? MOVE_INVALID : moves[i-1];
    MoveLookUp lookup(moves[i], &found, &ith);
    MoveGeneratorUtil::forEachCategory(StandardMoveGenerator(), eState,
				       getTo(lastMove), limit, (i == 0), lookup);
    std::cout << "move " << i << " ";
    if (! found)
    {
      std::cout << " not found\n";
      printer.print(eState);
      csaShow(std::cout, moves[i]);
      std::cout << "\n";
    }
    else
    {
      std::cout << ith << "\n";
      ++numFound;
      movesBoforeMoved += ith;
    }
    eState.doMove(moves[i]);
  }
  std::cerr << "generated: "
	    << numFound << " / " << moves.size() - firstSkip 
	    << " = " << static_cast<double>(numFound)/(moves.size()-firstSkip)
	    << "\n";
  std::cerr << "average order: "
	    << static_cast<double>(movesBoforeMoved) / numFound << "\n";
  totalNumFound += numFound;
  totalTried += moves.size()-firstSkip;
  totalMovesBefore += movesBoforeMoved;
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
