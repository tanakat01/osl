/* bradleyTerry.cc
 */
#include "osl/rating/bradleyTerry.h"
#include "osl/rating/group.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/effect_util/sendOffPosition.h"
#include "osl/effect_util/pin.h"
#include "osl/apply_move/applyMove.h"
#include "osl/record/kisen.h"
#include "osl/container/moveVector.h"

#include <boost/thread/thread.hpp>
#include <iostream>
#include <iomanip>

osl::rating::
BradleyTerry::BradleyTerry(FeatureSet& f, const std::string& kisen_file, int kisen_start)
  : features(f), kisen_filename(kisen_file), kisen_start(kisen_start), num_cpus(1), num_records(200),
    verbose(1)
{
}

osl::rating::BradleyTerry::~BradleyTerry()
{
}

bool osl::rating::
BradleyTerry::addPosition(size_t g, const NumEffectState& state, 
			  const RatingEnv& env, Move selected,
			  valarray_t& wins, std::valarray<long double>& denominator) const
{
  MoveVector moves;
  LegalMoves::generate(state, moves);
  if (! moves.isMember(selected))
    return false;			// checkmate or illegal move
  
  const range_t range = features.range(g);
  {
    int found = features.group(g).findMatch(state, selected, env);
    if (found >= 0)
      ++wins[found+range.first];
  }
  valarray_t sum_c(0.0, range.second-range.first);
  long double sum_e = 0.0;
  for (size_t i=0; i<moves.size(); ++i) {
    Move m = moves[i];
    double product = 1.0;
    int count = 0;
    int match_id = -1;
    for (size_t j=0; j<features.groupSize(); ++j) {
      int found = features.group(j).findMatch(state, m, env);
      if (found < 0)
	continue;
      found += features.range(j).first;
      product *= features.weight(found);
      ++count;
      if (j == g) {
	assert(range.first <= found && found < range.second);
	match_id = found;
      }
    }
    assert(count);
    sum_e += product;
    if (match_id >= 0)
      sum_c[match_id-range.first] += product / features.weight(match_id);
  }
  assert(sum_e > 0);
  for (int f=range.first; f<range.second; ++f)
    denominator[f] += sum_c[f-range.first]/sum_e;
  return true;
}

struct osl::rating::
  BradleyTerry::Thread
{
  const BradleyTerry *features;
  size_t target;
  size_t first, last;
  valarray_t *wins;
  std::valarray<long double> *denominator;
  Thread(const BradleyTerry *a, size_t t, size_t f, size_t l, valarray_t *w, std::valarray<long double> *d)
    : features(a), target(t), first(f), last(l), wins(w), denominator(d)
  {
  }
  void operator()()
  {
    features->accumulate(target, first, last, *wins, *denominator);
  }
};

void osl::rating::
BradleyTerry::accumulate(size_t g, size_t first, size_t last, valarray_t& wins, std::valarray<long double>& denominator) const
{
  assert(wins.size() == features.featureSize());

  KisenFile kisen_file(kisen_filename.c_str());
  for (size_t i=first; i<last; i++) {
    if ((i % 4000) == 0)
      std::cerr << ".";
    NumEffectState state(kisen_file.getInitialState());
    RatingEnv env;
    const vector<Move> moves=kisen_file.getMoves(i+kisen_start);
    for (size_t j=0; j<moves.size(); j++) {
      if (j<2)
	goto next;
      {
	const Player turn = state.getTurn();
	if (! EffectUtil::isKingInCheck(turn, state)
	    && ImmediateCheckmate::hasCheckmateMove(turn, state))
	  break;
      }
      if (! addPosition(g, state, env, moves[j], wins, denominator))
	break;
    next:
      ApplyMoveOfTurn::doMove(state, moves[j]);
      env.history.push(moves[j]);
      env.sendoffs.clear();
      const Position king_position = state.getKingPosition(alt(state.getTurn()));
      effect_util::SendOffPosition::find(state.getTurn(), state, king_position, 
					 env.sendoffs);
      env.my_pin = effect_util::Pin::make(state, state.getTurn());
      env.op_pin = effect_util::Pin::make(state, alt(state.getTurn()));
    }
  }
}

void osl::rating::
BradleyTerry::update(size_t g)
{
  std::valarray<valarray_t> wins(valarray_t(0.0, features.featureSize()), num_cpus);
  std::valarray<std::valarray<long double> > denominator(std::valarray<long double>(0.0, features.featureSize()), num_cpus);
  assert(wins.size() == num_cpus);

  KisenFile kisen_file(kisen_filename.c_str());
  if (num_records==0)
    num_records=kisen_file.size();
  if (num_cpus == 1) {
    accumulate(g, 0, num_records, wins[0], denominator[0]);
  }
  else {
    size_t cur = 0;
    size_t last = num_records, step = (last - cur)/num_cpus;
    boost::ptr_vector<boost::thread> threads;  
    for (size_t i=0; i<num_cpus; ++i, cur += step) {
      size_t next = (i+1 == num_cpus) ? last : cur + step;
      threads.push_back(new boost::thread(Thread(this, g, cur, next, &wins[i], &denominator[i])));
    }
    for (size_t i=0; i<num_cpus; ++i) 
      threads[i].join();
  }

  const range_t range = features.range(g);
  for (int f=range.first; f<range.second; ++f) {
    double sum_win = 1.0;
    long double sum_denom = (1.0 / (features.weight(f) + 1.0)) * 2;	// prior 1 win, 1 loss
    for (size_t i=0; i<num_cpus; ++i) {
      sum_win += wins[i][f];
      sum_denom += denominator[i][f];
    }
#ifdef DEBUG
    std::cerr << "  " << std::setw(14) << features.feature(f)->name() 
	      << " " << feature.weight(f) << " => " << sum_win/sum_denom
	      << "  " << sum_wins << " / " << sum_denom
	      << "  " << 400*log10(sum_win/sum_denom) << "\n";
#endif
    // update
    if (sum_denom)
      features.setWeight(f, sum_win/sum_denom);
    assert(! std::isinf(features.weight(f)));
    assert(! std::isnan(features.weight(f)));
  }
  
  features.showGroup(std::cerr, g);
}

void osl::rating::
BradleyTerry::iterate()
{
  for (int j=0; j<16; ++j) {
    std::cerr << "\nnew iteration " << j << "\n";
    for (size_t i=0; i<features.groupSize(); ++i) {
      update(i);
      features.save(output_directory, i); 
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
