/*
 * 
 */

#include "osl/checkmate/dominanceTable.h"
#include "osl/record/csa.h"

#include "osl/record/record.h"
#include "osl/record/kisen.h"
#include "osl/hashEffectState.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

using namespace osl;

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-k kisenFileName] csa-filenames "
       << endl;
  // kisenファイル と csaファイル を再生
  exit(1);
}

void processKifu (SimpleState& state,
		  osl::vector<Move> const& moves)
{
  size_t index = 0;
  for (;;)
    {
      std::cout << state << std::endl;
      if (index == moves.size ())
	break;
      state.doMove(moves[index]);
      ++index;
    }
}

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  bool verbose;
  const char *kisenFilename = 0;
  
  extern char *optarg;
  extern int optind;
  char c;
  while ((c = getopt(argc, argv, "k:vh")) != EOF)
    {
      switch(c)
	{
	case 'k': kisenFilename = optarg;
	  break;
	case 'v': verbose = true;
	  break;
	default:	error_flag = true;
	}
    }
  argc -= optind;
  argv += optind;

  if (error_flag)
    usage(program_name);

  try
    {
      nice(20);

      //最初は Kisenファイルを処理
      if (kisenFilename)
	{
	  KisenFile kisenFile(kisenFilename);
	  
	  for (size_t i=0; i<10; i++)
	    {
	      const vector<Move> moves=kisenFile.getMoves(i);
	      HashEffectState state(kisenFile.getInitialState());
	      
	      processKifu (state, moves);
	    }
	}

      //次に CSAファイルを処理
      for (int i=0; i<argc; ++i)
	{
	  CsaFile file(argv [i]);
	  SimpleState state = file.getInitialState();
	  const vector<Move> moves=file.getRecord().getMoves();

	  processKifu (state, moves);
	}
    }

  catch (std::exception& e)
    {
      std::cerr << e.what() << "\n";
      return 1;
    }
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
