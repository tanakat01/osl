/* show-state.cc
 */

#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/ppair/piecePairRawEval.h"
#include "osl/container/pieceValues.h"
#include "osl/record/csaRecord.h"
#include "osl/state/pawnMaskState.h"
#include "osl/apply_move/applyMove.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <unistd.h>

using namespace osl;
using namespace osl::eval;

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-f pair-file-name] csa-filename"
       << endl;
  exit(1);
}

void show(const char *filename);

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  const char *table_filename = OSL_HOME "/data/sibling.pair";
  
  extern char *optarg;
  extern int optind;
  char c;
  while ((c = getopt(argc, argv, "f:vh")) != EOF)
  {
    switch(c)
    {
    case 'f':	table_filename = optarg;
      break;
    default:	error_flag = true;
    }
  }
  argc -= optind;
  argv += optind;

  if (error_flag)
    usage(program_name);

  PiecePairPieceTable::Table.setUp(table_filename);

  for (int i=0; i<argc; ++i)
  {
    show(argv[i]);
  }
}

void showValues(const SimpleState& state, const PieceValues& values)
{
  std::cout << state;
  for (int y=1;y<=9;y++) {
    std::cout << y;  
    for (int x=9;x>0;x--) {
      const Piece piece = state.getPieceOnBoard(Position(x,y));
      std::cout << std::setw(6);
      if (piece.isEmpty())
	std::cout << 0;
      else
	std::cout << values[piece.number()];
    }
    std::cout << std::endl;
  }
  std::cout << "black stand: ";
  for (int i=0; i<Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if ((piece.owner() == BLACK)
	&& (piece.position().isPieceStand()))
      std::cout << piece.ptype() << " " << values[piece.number()] << " ";
  }
  std::cout << "\n";
  std::cout << "white stand: ";
  for (int i=0; i<Piece::SIZE; ++i)
  {
    const Piece piece = state.getPieceOf(i);
    if ((piece.owner() == WHITE)
	&& (piece.position().isPieceStand()))
      std::cout << piece.ptype() << " " << values[piece.number()] << " ";
  }
  std::cout << "\n";
  std::cout << "total: " << values.sum() << "\n";
}

void show(const SimpleState& state)
{
  PieceValues values;
  PiecePairPieceEval::setValues(state, values);
  showValues(state, values);
}

void show_r(const SimpleState& state)
{
  PieceValues values;
  PiecePairRawEval::setValues(state, values);
  showValues(state, values);
}

void show(const char *filename)
{
  CsaFile file(filename);
  const vector<osl::Move> moves = file.getRecord().getMoves();
  PawnMaskState state(file.getInitialState());
  for (unsigned int i=0; i<moves.size(); i++)
  {
    show(state);
    const Move m = moves[i];
    ApplyMoveOfTurn::doMove(state, m);
  }
  show(state);
  show_r(state);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
