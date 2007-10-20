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

void usage(const char *prog)
{
  using namespace std;
  cerr << "Usage: " << prog << " [-v] [-f skip] csafiles\n"
       << endl;
  exit(1);
}

size_t first_skip = 0;
bool verbose = false;

struct KeepMin
{
  int min;
  explicit KeepMin(int initial = 10000) : min(initial)
  {
  }
  void add(int value) { min = std::min(value, min); }
  int value() const { return min; }
};

struct KeepMax
{
  int max;
  explicit KeepMax(int initial = -10000) : max(initial)
  {
  }
  void add(int value) { max = std::max(value, max); }
  int value() const { return max; }
};

stat::Average moves, probs, order, top_score, selected_score;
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
KeepMin min_selected, min_top;
KeepMax max_notakeback, max_nocapture;
const int sc_length_2d = sc_length;
const int sc_start_2d = -100;

namespace osl
{
  struct RatingDiff
  {
    stat::Histogram selected;
    stat::Histogram generated;
    stat::Histogram all_generated;

    RatingDiff() : selected(1,sc_length*sc_length), generated(1,sc_length*sc_length), all_generated(1,sc_length*sc_length)
    {
    }

    static int index(int score, int diff) 
    {
      const int score_index = std::max(0, std::min((score - sc_start_2d) / sc_width, sc_length_2d-1));
      const int diff_index = std::min(diff / sc_width, sc_length_2d-1);
      assert(diff_index >= 0);
      return score_index*sc_length_2d + diff_index;
    }
    void add(const NumEffectState& state, RatedMoveVector& moves, Move selected)
    {
      if (moves.empty() || EffectUtil::isKingInCheck(state.getTurn(), state))
	return;
      const int highest = moves[0].rating();
      const RatedMove *found = moves.find(selected);
      assert(found);
      if (! found)
	return;
      const size_t selected_order = found - &*moves.begin();
      const int selected_index = index(found->rating(), highest - found->rating());
      this->selected.add(selected_index);
      for (size_t i=0; i<moves.size(); ++i) {
	const int index = this->index(moves[i].rating(), highest - moves[i].rating());
	all_generated.add(index);
	if (i <= selected_order)
	  generated.add(index);
      }
    }
  
    void show(std::ostream& os)
    {
      os << "depth\n";
      for (size_t i=0; i<sc_length_2d; ++i) {
	for (size_t j=0; j<sc_length_2d; ++j) {
	  double s = selected.frequency(i*sc_length_2d+j);
	  double g = generated.frequency(i*sc_length_2d+j);
	  // os << std::setw(5) << (g > 20 ? s/g : 0.0);
	  os << std::setw(5) << (std::min(s,g) > 20 ? static_cast<int>(-100.0*log(s/g)/log(2.0)) : 0);
	}
	os << "\n";
      }
      os << "width\n";
      for (size_t i=0; i<sc_length_2d; ++i) {
	for (size_t j=0; j<sc_length_2d; ++j) {
	  double s = selected.frequency(i*sc_length_2d+j);
	  double a = all_generated.frequency(i*sc_length_2d+j);
	  // os << std::setw(5) << (a > 20 ? s/a : 0.0);
	  os << std::setw(5) << (std::min(s,a) > 20 ? static_cast<int>(-100.0*log(s/a)/log(2.0)) : 0);
	}
	os << "\n";
      }
#if DEBUG
      // numerator
      os << "numerator\n";
      for (size_t i=0; i<sc_length_2d; ++i) {
	for (size_t j=0; j<sc_length_2d; ++j) {
	  double s = selected.frequency(i*sc_length_2d+j);
	  os << std::setw(5) << s;
	}
	os << "\n";
      }
      // denominator
      os << "depth\n";
      for (size_t i=0; i<sc_length_2d; ++i) {
	for (size_t j=0; j<sc_length_2d; ++j) {
	  double g = generated.frequency(i*sc_length_2d+j);
	  os << std::setw(8) << g;
	}
	os << "\n";
      }
      os << "width\n";
      for (size_t i=0; i<sc_length_2d; ++i) {
	for (size_t j=0; j<sc_length_2d; ++j) {
	  double a = all_generated.frequency(i*sc_length_2d+j);
	  os << std::setw(8) << a;
	}
	os << "\n";
      }
#endif
    }
  };
}

RatingDiff rating_diff;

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
	    << "min selected score " << min_selected.value() << "\n"
	    << "average top score " << top_score.getAverage() << "\n"
	    << "min top score " << min_top.value() << "\n"
	    << "max top score (notakeback) " << max_notakeback.value() << "\n"
	    << "max top score (nocapture) " << max_nocapture.value() << "\n";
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
  rating_diff.show(std::cerr);
}

/* ------------------------------------------------------------------------- */

size_t num_positions = 0;
void test_position(const FeatureSet& f, Move next_move, Move last_move, const RatingEnv& env,
		   const NumEffectState& state)
{
  const bool in_check = EffectUtil::isKingInCheck(state.getTurn(), state);
  RatedMoveVector my_moves;
  f.generateRating(state, env, my_moves);

  rating_diff.add(state, my_moves, next_move);
  
  bool notakeback_added = in_check, nocapture_added = in_check;
  if (my_moves.size()) {
    min_top.add(my_moves[0].rating());
    top_score.add(my_moves[0].rating());
    if (! notakeback_added
	&& my_moves[0].move().to() != last_move.to()) {
      nocapture_added = true;
      max_notakeback.add(my_moves[0].rating());
    }
    if (! nocapture_added
	&& my_moves[0].move().capturePtype() == PTYPE_EMPTY
	&& ! my_moves[0].move().isPromote()) {
      nocapture_added = true;
      max_nocapture.add(my_moves[0].rating());
    }
  }
  const RatedMove *p = my_moves.find(next_move);
  int count = my_moves.size();
  int order = p ? p - &*my_moves.begin() +1 : count;
  if (p) {
    ::order.add(order);
    selected_histogram.add(order);
    selected_score.add(p->rating());
    min_selected.add(p->rating());
    if (p->rating() < -2000) {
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
  ++num_positions;

  if (in_check) {
    for (int i=0; i<order; ++i) {
      king_escape_histogram.add(my_moves[i].rating());
      if (my_moves[i].move() == next_move)
	selected_king_escape.add(my_moves[i].rating());
    }
  }
  else {
    for (int i=0; i<order; ++i) {
      if (my_moves[i].move().to() != last_move.to())
	continue;
      takeback_histogram.add(my_moves[i].rating());
      if (my_moves[i].move() == next_move)
	selected_takeback.add(my_moves[i].rating());
    }

    for (int i=0; i<order; ++i) {
      if (my_moves[i].move().to() == last_move.to())
	continue;
      if (PieceEval::computeDiffAfterMoveForRP(state, my_moves[i].move()) <= 0)
	continue;
      seeplus_histogram.add(my_moves[i].rating());
      if (my_moves[i].move() == next_move)
	selected_seeplus.add(my_moves[i].rating());
    }

    for (int i=0; i<order; ++i) {
      score_histogram.add(my_moves[i].rating());
      if (my_moves[i].move() == next_move)
	selected_score_histogram.add(my_moves[i].rating());
    }
    for (size_t i=0; i<my_moves.size(); ++i) {
      all_score_histogram.add(my_moves[i].rating());
      if (! notakeback_added && my_moves[i].move().to() != last_move.to()) {
	notakeback_added = true;
	max_notakeback.add(my_moves[i].rating());
      }
      if (! nocapture_added && my_moves[i].move().capturePtype() == PTYPE_EMPTY
	  && ! my_moves[i].move().isPromote()) {
	nocapture_added = true;
	if (max_nocapture.value() < my_moves[i].rating()) {
	  std::cerr << state << my_moves[i] << "\n";
	}
	max_nocapture.add(my_moves[i].rating());
      }
    }
    if (my_moves[0].move() != next_move) {
      const int top_score = my_moves[0].rating();
      for (int i=1; i<order; ++i) {
	rscore_histogram.add(top_score - my_moves[i].rating());
	if (my_moves[i].move() == next_move)
	  rselected_score_histogram.add(top_score - my_moves[i].rating());
      }
      for (size_t i=1; i<my_moves.size(); ++i) {
	rall_score_histogram.add(top_score - my_moves[i].rating());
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
