/* show_repetition.cc
 */
#include "osl/repetitionCounter.h"
#include "osl/apply_move/applyMove.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csa.h"
#include <iostream>
#include <cstdio>

void usage(const char *program_name)
{
}

using namespace osl;

void processRecord(osl::vector<Move> const& moves)
{
  HashEffectState state((SimpleState(HIRATE)));
  RepetitionCounter counter(state);
  for (size_t i=0; i<moves.size (); ++i)
  {
    std::cout << i+1 << " " << record::csa::show(moves[i]) << std::endl;
    std::cout << counter.isSennichite(state, moves[i]) << std::endl;
    std::cout << "(" 
	      << counter.isAlmostSennichite(state.getHash().newHashWithMove(moves[i]))
	      << ")\n";
    ApplyMoveOfTurn::doMove(state, moves[i]);
    counter.push(state);
    const int times = counter.countRepetition(state.getHash());
    if (times > 1)
    {
      std::cout << times
		<< "-times, first appeared at "
		<< counter.getFirstMove(state.getHash())
		<< " check " << counter.checkCount(BLACK) 
		<< " " << counter.checkCount(WHITE)
		<< "\n";
    }
    std::cout << "\n";
  }
  std::cout << state << std::endl;
}

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  bool verbose = false;
  
  // extern char *optarg;
  extern int optind;
  char c;
  while ((c = getopt(argc, argv, "vh")) != EOF)
  {
    switch(c)
    {
    case 'v': verbose = true;
      break;
    default:	error_flag = true;
    }
  }
  argc -= optind;
  argv += optind;

  if (error_flag)
    usage(program_name);

  nice(20);
      
  //次に CSAファイルを処理
  for (int i=0; i<argc; ++i)
  {
    CsaFile file(argv [i]);
    const vector<Move> moves=file.getRecord().getMoves();

    processRecord(moves);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
