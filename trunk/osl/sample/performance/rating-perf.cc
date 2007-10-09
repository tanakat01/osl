#include "osl/rating/featureSet.h"
#include "osl/rating/ratingEnv.h"
#include "osl/stat/histogram.h"
#include "osl/stat/average.h"
#include "osl/eval/progressEval.h"
#include "osl/effect_util/sendOffPosition.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/record/csaRecord.h"
#include "osl/record/csaIOError.h"
#include "osl/apply_move/applyMove.h"
#include "osl/misc/perfmon.h"

#include <boost/format.hpp>
#include <string>
#include <iostream>
#include <iomanip>
#include <cmath>
using namespace osl;
using namespace osl::rating;

/**
 * @file 
 * rating付加の速度を測る
 */

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-v] [-f skip] csafiles\n"
       << "-v verbose output\n"
       << endl;
  exit(1);
}

size_t first_skip = 0;
bool verbose = false;

stat::Average moves, cycles, cycles_per_move, probs, order, top_score, selected_score;
const int width = 2, length = 10;
stat::Histogram moves_histogram(width, length), selected_histogram(width, length);
const int tb_width = 100, tb_length = 10;
stat::Histogram takeback_histogram(tb_width, tb_length), selected_takeback(tb_width, tb_length);
stat::Histogram seeplus_histogram(tb_width, tb_length), selected_seeplus(tb_width, tb_length);
stat::Histogram king_escape_histogram(tb_width, tb_length), selected_king_escape(tb_width, tb_length);
int min_selected = 1000;

void test_file(const FeatureSet&, const char *filename);
void showLogProb(const stat::Histogram& numerator, const stat::Histogram& denominator)
{
  assert(numerator.width() == denominator.width());
  assert(numerator.length() == denominator.length());
  stat::Histogram logprob(numerator.width(), numerator.length());
  for (int i=0; i<length; ++i) {
    const double n = numerator.frequency(i);
    const double d = denominator.frequency(i);
    const double prob = n / d;
    logprob.frequency(i) = -100.0*log(prob)/log(2.0);
  }  
  logprob.show(std::cerr);
}

int main(int argc, char **argv)
{
  const char *program_name = argv[0];
  bool error_flag = false;
  extern char *optarg;
  extern int optind;
    
  char c;
  while ((c = getopt(argc, argv, "f:vh")) != EOF)
  {
    switch(c)
    {
    case 'f':	first_skip = atoi(optarg);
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

  eval::ProgressEval::setUp();
  StandardFeatureSet f;

  for (int i=0; i<argc; ++i)
  {
    if (i % 128 == 0)
      std::cerr << '.';
    test_file(f, argv[i]);
  }

  std::cout << "\n"
	    << "average moves/position " << moves.getAverage() << "\n"
	    << "average order " << order.getAverage() << "\n"
	    << "average selected score " << selected_score.getAverage() << "\n"
	    << "min selected score " << min_selected << "\n"
	    << "average top score " << top_score.getAverage() << "\n";
  std::cout << "average cycles/position " << cycles.getAverage() << "\n"
	    << "average cycles/position/move " << cycles_per_move.getAverage()
	    << "\n";
  std::cerr << "order to logprob\n";
  showLogProb(selected_histogram, moves_histogram);
  std::cerr << "score to logprob (takeback)\n";
  showLogProb(selected_takeback, takeback_histogram);
  std::cerr << "score to logprob (see+)\n";
  showLogProb(selected_seeplus, seeplus_histogram);
  std::cerr << "score to logprob (king_escape)\n";
  showLogProb(selected_king_escape, king_escape_histogram);
}

/* ------------------------------------------------------------------------- */

size_t num_positions = 0;
void test_position(const FeatureSet& f, Move next_move, Move last_move, const RatingEnv& env,
		   const NumEffectState& state)
{
  MoveLogProbVector my_moves;

  misc::PerfMon clock;
  f.generateRating(state, env, my_moves);
  
  const size_t consumed = clock.stop();
  if (my_moves.size())
    top_score.add(my_moves[0].getLogProb());
  const MoveLogProb *p = my_moves.find(next_move);
  int count = my_moves.size();
  if (p) {
    order.add(p - &*my_moves.begin());
    selected_histogram.add(p - &*my_moves.begin());
    selected_score.add(p->getLogProb());
    if (p->getLogProb() < min_selected)
      min_selected = p->getLogProb();
    if (p->getLogProb() < -1000) {
      std::cerr << state << "selected " << *p << "\n" << my_moves;
    }
  }
  else {
    order.add(count);
  }
  moves.add(count);
  for (int i=0; i<count; ++i)
    moves_histogram.add(i);
  cycles.add(consumed);
  cycles_per_move.add(consumed/count);
  ++num_positions;

  if (EffectUtil::isKingInCheck(state.getTurn(), state)) {
    for (int i=0; i<count; ++i) {
      king_escape_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_king_escape.add(my_moves[i].getLogProb());
    }
  }
  else {
    for (int i=0; i<count; ++i) {
      if (my_moves[i].getMove().to() != last_move.to())
	continue;
      takeback_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_takeback.add(my_moves[i].getLogProb());
    }

    for (int i=0; i<count; ++i) {
      if (my_moves[i].getMove().to() == last_move.to())
	continue;
      if (PieceEval::computeDiffAfterMoveForRP(state, my_moves[i].getMove()) <= 0)
	continue;
      seeplus_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_seeplus.add(my_moves[i].getLogProb());
    }
  }
}

void test_file(const FeatureSet& f, const char *filename)
{
  Record rec;
  try {
    rec = CsaFile(filename).getRecord();
  }
  catch (CsaIOError& e) {
    std::cerr << "skip " << filename <<"\n";
    std::cerr << e.what() << "\n";
    return;
  }
  catch (...) {
    throw;
  }
  
  NumEffectState state(rec.getInitialState());
  const osl::stl::vector<osl::Move> moves=rec.getMoves();

  RatingEnv env;
  for (size_t i=0; i<moves.size(); ++i) {
    const Move move = moves[i];
    assert(state.isValidMove(move));
    if (i >= first_skip) {
      test_position(f, moves[i], (i>0 ? moves[i-1] : Move::PASS(alt(moves[i].player()))),
		    env, state);
    }
    ApplyMoveOfTurn::doMove(state, move);
    env.history.push(move);
    env.sendoffs.clear();
    const Position king_position = state.getKingPosition(alt(state.getTurn()));
    effect_util::SendOffPosition::find(state.getTurn(), state, king_position, 	
				       env.sendoffs);
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
