#include "osl/apply_move/applyMove.h"
#include "osl/state/numEffectState.h"
#include "osl/hash/hashKey.h"

#include <boost/program_options.hpp>
#include <boost/format.hpp>
#include "osl/record/kisen.h"
#include "osl/record/csa.h"
#include "osl/record/csaRecord.h"
#include "osl/stl/hash_set.h"

#include <iostream>
#include <fstream>

struct hash
{
  unsigned long operator() (const osl::state::SimpleState &state) const
  {
    return osl::hash::HashKey(state).getSignature();
  }
};

int main(int argc, char **argv)
{
  std::string kisen_filename;
  boost::program_options::options_description command_line_options;
  command_line_options.add_options()
    ("kisen",
     boost::program_options::value<std::string>(&kisen_filename)->
     default_value(""),
     "Kisen filename to search")
    ("input-file", boost::program_options::value< std::vector<std::string> >(),
     "input files in kisen format")
    ("help", "Show help message");
  boost::program_options::variables_map vm;
  boost::program_options::positional_options_description p;
  p.add("input-file", -1);

  try
  {
    boost::program_options::store(
      boost::program_options::command_line_parser(
	argc, argv).options(command_line_options).positional(p).run(), vm);
    boost::program_options::notify(vm);
    if (vm.count("help"))
    {
      std::cerr << "Usage: " << argv[0] << " [options] CSA_FILES"
		<< std::endl;
      std::cout << command_line_options << std::endl;
      return 0;
    }
  }
  catch (std::exception &e)
  {
    std::cerr << "error in parsing options" << std::endl
	      << e.what() << std::endl;
    std::cerr << "Usage: " << argv[0] << " [options] CSA_FILES" << std::endl;
    std::cerr << command_line_options << std::endl;
    return 1;
  }

  const std::vector<std::string> files =
    vm["input-file"].as< std::vector<std::string> >();

  osl::stl::hash_set<osl::state::SimpleState, hash> states;
  for (size_t i = 0; i < files.size(); ++i)
  {
    osl::record::csa::CsaFile file(files[i]);
    states.insert(file.getInitialState());
  }
  if (states.empty())
  {
    std::cerr << "No input found" << std::endl;
  }
  osl::record::KisenFile kisen(kisen_filename);
  for (size_t i = 0; i < kisen.size(); i++)
  {
    const osl::vector<osl::Move> moves = kisen.getMoves(i);
    osl::state::NumEffectState state = kisen.getInitialState();
    for (size_t j = 0; j < moves.size(); j++)
    {
      const osl::Position opKingPosition 
	= state.getKingPosition(alt(state.getTurn()));
      if (state.hasEffectBy(state.getTurn(), opKingPosition))
      {
	break;
      }
      osl::apply_move::ApplyMoveOfTurn::doMove(state, moves[j]);
      if (states.find(state) != states.end())
      {
	std::cout << i << " " << j << std::endl << state;
      }
    }
  }

  return 0;
}
