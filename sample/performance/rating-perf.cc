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
       << "-v verbose statistical output\n"
       << endl;
  exit(1);
}

size_t first_skip = 0;
bool verbose = false;

stat::Average moves, cycles, cycles_per_move, probs, order, top_score, selected_score;
const int width = 8, length = 10;
stat::Histogram moves_histogram(width, length), selected_histogram(width, length);
stat::Histogram all_moves_histogram(width, length);
const int sc_width = 100, sc_length = 12, sc_start = -500;
stat::Histogram takeback_histogram(sc_width, sc_length, sc_start), selected_takeback(sc_width, sc_length, sc_start);
stat::Histogram seeplus_histogram(sc_width, sc_length, sc_start), selected_seeplus(sc_width, sc_length, sc_start);
stat::Histogram king_escape_histogram(sc_width, sc_length, sc_start), selected_king_escape(sc_width, sc_length, sc_start);
stat::Histogram score_histogram(sc_width, sc_length, sc_start), selected_score_histogram(sc_width, sc_length, sc_start);
stat::Histogram all_score_histogram(sc_width, sc_length, sc_start);
stat::Histogram rscore_histogram(sc_width, sc_length), rselected_score_histogram(sc_width, sc_length);
stat::Histogram rall_score_histogram(sc_width, sc_length);
int min_selected = 1000;

void test_file(const FeatureSet&, const char *filename);
void showLogProb(const stat::Histogram& numerator, const stat::Histogram& denominator)
{
  assert(numerator.width() == denominator.width());
  assert(numerator.length() == denominator.length());
  assert(numerator.start() == denominator.start());
  stat::Histogram logprob(numerator.width(), numerator.length(), numerator.start());
  for (int i=0; i<numerator.length(); ++i) {
    const double n = numerator.frequency(i);
    const double d = denominator.frequency(i);
    const double prob = n / d;
    logprob.frequency(i) = d > 20 ? static_cast<int>(-100.0*log(prob)/log(2.0)) : 0;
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
  if (verbose) {
    std::cerr << "order to logprob\n";
    showLogProb(selected_histogram, moves_histogram);
    std::cerr << "order to logprob (accumulated)\n";
    showLogProb(selected_histogram, all_moves_histogram);
    std::cerr << "score to logprob (takeback)\n";
    showLogProb(selected_takeback, takeback_histogram);
    std::cerr << "score to logprob (see+)\n";
    showLogProb(selected_seeplus, seeplus_histogram);
    std::cerr << "score to logprob (king_escape)\n";
    showLogProb(selected_king_escape, king_escape_histogram);
    std::cerr << "score to logprob (all)\n";
    showLogProb(selected_score_histogram, score_histogram);
    std::cerr << "score to logprob (all/accumulated)\n";
    showLogProb(selected_score_histogram, all_score_histogram);
    std::cerr << "relative score to logprob (all)\n";
    showLogProb(rselected_score_histogram, rscore_histogram);
    std::cerr << "relative score to logprob (all/accumulated)\n";
    showLogProb(rselected_score_histogram, rall_score_histogram);
  }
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
  int order = p ? p - &*my_moves.begin() +1 : count;
  if (p) {
    ::order.add(order);
    selected_histogram.add(order);
    selected_score.add(p->getLogProb());
    if (p->getLogProb() < min_selected)
      min_selected = p->getLogProb();
    if (p->getLogProb() < -2000) {
      std::cerr << state << "selected " << *p << "\n" << my_moves;
    }
  }
  else {
    ::order.add(count);
  }
  for (int i=0; i<order; ++i)
    moves_histogram.add(i);
  for (size_t i=0; i<my_moves.size(); ++i)
    all_moves_histogram.add(i);
  moves.add(count);
  cycles.add(consumed);
  cycles_per_move.add(consumed/count);
  ++num_positions;

  if (EffectUtil::isKingInCheck(state.getTurn(), state)) {
    for (int i=0; i<order; ++i) {
      king_escape_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_king_escape.add(my_moves[i].getLogProb());
    }
  }
  else {
    for (int i=0; i<order; ++i) {
      if (my_moves[i].getMove().to() != last_move.to())
	continue;
      takeback_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_takeback.add(my_moves[i].getLogProb());
    }

    for (int i=0; i<order; ++i) {
      if (my_moves[i].getMove().to() == last_move.to())
	continue;
      if (PieceEval::computeDiffAfterMoveForRP(state, my_moves[i].getMove()) <= 0)
	continue;
      seeplus_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_seeplus.add(my_moves[i].getLogProb());
    }

    for (int i=0; i<order; ++i) {
      score_histogram.add(my_moves[i].getLogProb());
      if (my_moves[i].getMove() == next_move)
	selected_score_histogram.add(my_moves[i].getLogProb());
    }
    for (size_t i=0; i<my_moves.size(); ++i) {
      all_score_histogram.add(my_moves[i].getLogProb());
    }
    if (my_moves[0].getMove() != next_move) {
      const int top_score = my_moves[0].getLogProb();
      for (int i=1; i<order; ++i) {
	rscore_histogram.add(top_score - my_moves[i].getLogProb());
	if (my_moves[i].getMove() == next_move)
	  rselected_score_histogram.add(top_score - my_moves[i].getLogProb());
      }
      for (size_t i=1; i<my_moves.size(); ++i) {
	rall_score_histogram.add(top_score - my_moves[i].getLogProb());
      }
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
