#include "osl/apply_move/applyMove.h"
#include "osl/state/numEffectState.h"
#include "osl/record/kisen.h"
#include "osl/record/csaIOError.h"

#include <boost/scoped_ptr.hpp>
#include <iostream>

void usage (const char *program_name)
{
  std::cerr << "Usage: " << program_name << " KISEN-FILE [out]"
	    << std::endl;
  exit(1);
}

void check_all(const char*filename, const char *output)
{
  osl::record::KisenFile kisen(filename);
  boost::scoped_ptr<std::ofstream> os;
  boost::scoped_ptr<osl::record::OKisenStream> out;
  if (output) {
    os.reset(new std::ofstream(output));
    out.reset(new osl::record::OKisenStream(*os));
  }

  for (size_t i = 0; i < kisen.size(); i++)
  {
    std::cout << i;
    if ((i % 16) == 15 || i + 1 == kisen.size())
      std::cout << std::endl;
    else
      std::cout << ' ';
    osl::state::NumEffectState state(kisen.getInitialState());
    osl::vector<osl::Move> moves;
    size_t j = 0;
    try {
      moves = kisen.getMoves(i);
      for (; j < moves.size(); j++)
      {
	const osl::Position opKingPosition 
	  = state.getKingPosition(alt(state.getTurn()));
	if (state.hasEffectBy(state.getTurn(), opKingPosition))
	{
	  if (j)
	    --j;
	  break;
	}
	osl::apply_move::ApplyMoveOfTurn::doMove(state, moves[j]);
      }
      moves.resize(j);
    }
    catch (osl::record::csa::CsaIOError& e) {
      std::cerr << e.what();
    }
    
    if (out)
      out->save(kisen.getInitialState(), moves);
  }
}

int main(int argc, char **argv)
{
  if (! (argc == 2 || argc == 3))
    usage(argv[0]);

  check_all(argv[1], (argc == 3) ? argv[2] : "");

  return 0;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
