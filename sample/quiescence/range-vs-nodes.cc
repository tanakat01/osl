/* quiescencestat.cc
 */
#include "osl/search/quiescenceSearch.h"
#include "osl/search/simpleHashTable.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/state/hashEffectState.h"
#include "osl/record/csaString.h"
#include "osl/record/csaRecord.h"
#include "osl/eval/progressEval.h"
#include "osl/apply_move/applyMove.h"

#include <iostream>
#include <fstream>

using namespace osl;
using namespace osl::search;
using namespace osl::misc;

void qsearch(const char *filename);

void usage(const char *program_name)
{
  std::cerr << program_name << " [-d depth] [-s skip] [-v] csafiles\n";
  exit(1);
}

int record_depth = -6;
bool verbose = false;
size_t skip_first = 0;

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;

  extern char *optarg;
  extern int optind;
  char c;
  while ((c = getopt(argc, argv, "d:s:vh")) != EOF)
  {
    switch(c)
    {
    case 'd':	record_depth = atoi(optarg);
      break;
    case 's':	skip_first = atoi(optarg);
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

  std::cerr << "using table record depth " << record_depth << "\n";
  try
  {
    for (int i=0; i<argc; ++i)
    {
      qsearch(argv[i]);
    }
  }
  catch (std::exception& e)
  {
    std::cerr << e.what() << "\n";
    return 1;
  }
  catch (...)
  {
    throw;
  }
}

typedef DualCheckmateSearcher<HashEffectState> checkmate_t;
typedef QuiescenceSearch<HashEffectState,eval::ProgressEval,
			 checkmate_t> qsearch_t;

/**
 * [center-half_range, center+half_range] で探索した時のノード数を測る
 */
int count_node(Player turn, qsearch_t& qs, int center, int half_range,
	   qsearch_t::eval_t ev, Move last_move)
{
  const int alpha = eval::max(turn, center - half_range + eval::delta(turn),
			      FixedEval::winThreshold(alt(turn)));
  const int beta = eval::max(alt(turn), center + half_range + eval::delta(turn),
			     FixedEval::winThreshold(turn));
  const int before = qs.nodeCount();
  if (turn == BLACK)
    qs.search<BLACK>(alpha, beta, ev, last_move);
  else
    qs.search<WHITE>(alpha, beta, ev, last_move);
  const int after = qs.nodeCount();
  return after - before;
}

/**
 * [0, max(0+min_range, ev.value()-frontier_range] で探索した時のノード数を測る
 */
int count_node_adaptive(Player turn, qsearch_t& qs, 
			int min_range, int frontier_range,
			qsearch_t::eval_t ev, Move last_move)
{
  const int value = ev.value();
  int alpha, beta;
  if (eval::betterThan(turn, 0, value))
  {
    alpha = eval::min(turn, value+frontier_range, 0-min_range);
    beta = 0;
  }
  else
  {
    alpha = 0;
    beta = eval::max(turn, value-frontier_range, 0+min_range);
  }
  alpha = eval::max(turn, alpha+1, FixedEval::winThreshold(alt(turn)));
  beta  = eval::min(turn, beta+1, FixedEval::winThreshold(turn));
  const int before = qs.nodeCount();
  if (turn == BLACK)
    qs.search<BLACK>(alpha, beta, ev, last_move);
  else
    qs.search<WHITE>(alpha, beta, ev, last_move);
  const int after = qs.nodeCount();
  return after - before;
}

size_t records = 0;
size_t total_full_nodes = 0;
size_t total_pawn_range4 = 0;
size_t total_pawn_range2 = 0;
size_t total_pawn_range4_real = 0;
size_t total_pawn_range2_real = 0;
size_t total_pawn_range4_zero = 0;
size_t total_pawn_range2_zero = 0;
size_t total_pawn_range4_adaptive = 0;
size_t total_pawn_range2_adaptive = 0;


void qsearch(const char *filename)
{
  Record rec=CsaFile(filename).getRecord();
  HashEffectState state(rec.getInitialState());
  const vector<osl::Move> moves=rec.getMoves();

  checkmate_t checkmate;

  SimpleHashTable table(100000,record_depth,verbose);
  eval::ProgressEval ev(state);
  size_t i=0;
  while (true)
  {
    if (i >= skip_first)
    {
      const Player turn = state.getTurn();
      const int pawn_value
	= qsearch_t::eval_t::captureValue(newPtypeO(alt(turn),PAWN));

      qsearch_t qs(state, table, &checkmate);
      const Move last_move = (i > 0) ? moves[i-1] : Move::PASS(alt(moves[0].player()));
      if (verbose)
	std::cerr << i << " " << record::csa::show(last_move) << "\n";
      const int val = qs.search(state.getTurn(), ev, last_move);
      const int full = qs.nodeCount();
      table.clear();

      const int direct_value = ev.value();
      const int pawn4
	= count_node(turn, qs, direct_value, pawn_value/4, ev, last_move);
      table.clear();
      const int pawn2 = count_node(turn, qs, direct_value, pawn_value/2, ev, last_move);
      table.clear();

      const int pawn4_real = count_node(turn, qs, val, pawn_value/4, ev, last_move);
      table.clear();
      const int pawn2_real = count_node(turn, qs, val, pawn_value/2, ev, last_move);
      table.clear();

      const int pawn4_zero = count_node(turn, qs, 0, pawn_value/4, ev, last_move);
      table.clear();
      const int pawn2_zero = count_node(turn, qs, 0, pawn_value/2, ev, last_move);
      table.clear();

      const int pawn4_adaptive
	= count_node_adaptive(turn, qs, pawn_value/4, pawn_value*8, ev, last_move);
      table.clear();
      const int pawn2_adaptive 
	= count_node_adaptive(turn, qs, pawn_value/2, pawn_value*8, ev, last_move);
      table.clear();

      if (verbose)
	std::cerr << full << "\t" << pawn4_real << "\t" << pawn2_real
		  << "\t" << pawn4 << "\t" << pawn2 
		  << "\t" << pawn4_zero << "\t" << pawn2_zero
		  << "\t" << pawn4_adaptive << "\t" << pawn2_adaptive
		  << "\n";

      total_full_nodes       += full;
      total_pawn_range4      += pawn4;
      total_pawn_range2      += pawn2;
      total_pawn_range4_real += pawn4_real;
      total_pawn_range2_real += pawn2_real;
      total_pawn_range4_zero += pawn4_zero;
      total_pawn_range2_zero += pawn2_zero;
      total_pawn_range4_adaptive += pawn4_adaptive;
      total_pawn_range2_adaptive += pawn2_adaptive;
    }
    if (i >= moves.size())
      break;
    const Move move = moves[i++];
    ApplyMoveOfTurn::doMove(ev, state, move);
    ApplyMoveOfTurn::doMove(state, move);
  }
  std::cerr << "\nrecords " << ++records << "\n";
  std::cerr << total_full_nodes       << "\n";
  std::cerr << total_pawn_range4       << "\n";
  std::cerr << total_pawn_range2      << "\n";
  std::cerr << total_pawn_range4_real  << "\n";
  std::cerr << total_pawn_range2_real << "\n";
  std::cerr << total_pawn_range4_zero  << "\n";
  std::cerr << total_pawn_range2_zero << "\n";
  std::cerr << total_pawn_range4_adaptive  << "\n";
  std::cerr << total_pawn_range2_adaptive << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
