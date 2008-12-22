/*
 * 
 */

#include "osl/record/csaRecord.h"
#include "osl/record/kisen.h"
#include "osl/state/numEffectState.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/apply_move/applyMove.h"

#include <iostream>
#include <cstdlib>
#include <unistd.h>

using namespace osl;

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-N atmost-N-games] [-k kisenFileName] csa-filenames "
       << endl;
  // kisenファイル と csaファイル を再生
  exit(1);
}

void processKifu (osl::vector<Move> const& moves)
{
  NumEffectState state((SimpleState(HIRATE)));
  std::cout << state << std::endl;
  for (size_t i=0; i<moves.size (); ++i)
    {
      if (EffectUtil::isKingInCheck(alt(state.getTurn()), state))
      {
	// 自分の手番で相手の王が利きがある => 直前の手が非合法手
	std::cerr << "e"; // state;
	break;
      }
      ApplyMoveOfTurn::doMove(state, moves[i]);
      std::cout << state << std::endl;
    }
  std::cout << state << std::endl;
}

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  bool verbose = false;
  const char *kisenFilename = 0;
  
  extern char *optarg;
  extern int optind;
  char c;
  size_t num_records = 1;
  while ((c = getopt(argc, argv, "N:k:vh")) != EOF)
    {
      switch(c)
	{
	case 'k': kisenFilename = optarg;
	  break;
	case 'N': num_records = atoi(optarg);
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
      size_t record_processed = 0;
      
      //最初は Kisenファイルを処理
      if (kisenFilename)
	{
	  KisenFile kisenFile(kisenFilename);
	  
	  for (size_t i=0; i<kisenFile.size(); i++)
	    {
	      if (++record_processed > num_records)
		break;
	      const vector<Move> moves=kisenFile.getMoves(i);
	      processKifu (moves);
	    }
	}

      //次に CSAファイルを処理
      for (int i=0; i<argc; ++i)
	{
	  if (++record_processed > num_records)
	    break;
	  CsaFile file(argv [i]);
	  const vector<Move> moves=file.getRecord().getMoves();

	  processKifu (moves);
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
