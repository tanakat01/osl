/* legal_moves.cc
 */
#include "osl/state/numEffectState.h"
#include "osl/record/csa.h"
#include "osl/record/csaRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/move_action/store.h"
#include "osl/move_generator/addEffectWithEffect.h"
#include "osl/move_generator/addEffect_.h"
#include "osl/search/quiescenceGenerator.tcc"
#include "osl/checkmate/king8Info.h"
#include "osl/apply_move/applyMove.h"
#include "osl/record/csa.h"
#include <boost/program_options.hpp>
#include <iostream>
using namespace osl;

/**
 * @file 合法手の表示
 */

int main(int argc, char **argv)
{
  bool csa, generate_check, quiesce_check, generate_old_check;
  boost::program_options::options_description command_line_options;
  command_line_options.add_options()
    ("csa",
     boost::program_options::value<bool>(&csa)->default_value(false),
     "Show legal moves in CSA format")
    ("input-file", boost::program_options::value< std::vector<std::string> >(),
     "input files in kisen format")
    ("generate-check", 
     boost::program_options::value<bool>(&generate_check)->default_value(false),
     "generate only check moves instead of all legal moves")
    ("generate-old-check", 
     boost::program_options::value<bool>(&generate_old_check)->default_value(false),
     "generate only check moves by old generator, instead of all legal moves")
    ("generate-quiesce-check", 
     boost::program_options::value<bool>(&quiesce_check)->default_value(false),
     "generate only check moves used in quiescence search")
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
      std::cerr << "Usage: " << argv[0] << " [options] CSA_FILE1 CSA_FILE2 ..."
		<< std::endl;
      std::cout << command_line_options << std::endl;
      return 0;
    }
  }
  catch (std::exception &e)
  {
    std::cerr << "error in parsing options" << std::endl
	      << e.what() << std::endl;
    std::cerr << "Usage: " << argv[0] << " [options] CSA_FILE1 CSA_FILE2 ..."
	      << std::endl;
    std::cerr << command_line_options << std::endl;
    return 1;
  }

  const std::vector<std::string> files =
    vm["input-file"].as< std::vector<std::string> >();

  for (size_t i = 0; i < files.size(); ++i)
  {
    const Record record = CsaFile(files[i]).getRecord();
    NumEffectState state(record.getInitialState());
    const vector<Move> moves=record.getMoves();
    for (vector<Move>::const_iterator p=moves.begin(); p!=moves.end(); ++p)
    {
      ApplyMoveOfTurn::doMove(state, *p);
    }
    MoveVector legal_moves;
    if (generate_check)
    {
      move_action::Store store(legal_moves);
      move_generator::GenerateAddEffectWithEffect<true>::generate
	(state.getTurn(), state, state.getKingPiece(alt(state.getTurn())).position(), store);
    }
    else if (generate_old_check)
    {
      move_action::Store store(legal_moves);
      move_generator::GenerateAddEffect<true>::generate
	(state.getTurn(), state, state.getKingPiece(alt(state.getTurn())).position(), store);
    }
    else if (quiesce_check) 
    {
      const checkmate::King8Info info(state.Iking8Info(state.getTurn()));
      if (state.getTurn() == BLACK)
	search::QuiescenceGenerator<BLACK>::check(state, state.pin(WHITE), legal_moves, info.libertyCount()==0);
      else
	search::QuiescenceGenerator<WHITE>::check(state, state.pin(WHITE), legal_moves, info.libertyCount()==0);
    }
    else 
    {
      LegalMoves::generate(state, legal_moves);
    }
    if (i > 0)
    {
      std::cout << std::endl;
    }
    if (csa)
    {
      for (size_t i = 0; i < legal_moves.size(); ++i)
      {
	std::cout << osl::record::csa::show(legal_moves[i]) << std::endl;
      }
    }
    else
    {
      std::cout << legal_moves;
    }
  }
}



/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
