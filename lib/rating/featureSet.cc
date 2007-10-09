/* featureSet.cc
 */
#include "osl/rating/featureSet.h"
#include "osl/rating/group.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/container/moveVector.h"
#include "osl/oslConfig.h"
#include <iostream>
#include <iomanip>
#include <cmath>

osl::rating::
FeatureSet::FeatureSet()
{
}

osl::rating::
FeatureSet::~FeatureSet()
{
}

const osl::rating::range_t osl::rating::
FeatureSet::makeRange(size_t group) const
{
  int first = 0;
  for (size_t i=0; i<groups.size(); ++i) {
    if (i == group)
      return std::make_pair(first, first+groups[i].size());
    first += groups[i].size();
  }
  assert(0);
  abort();
}

void osl::rating::
FeatureSet::addFinished()
{
  weights.resize(features.size(), 1.0);
  weightslog10.resize(features.size(), 1.0);
  assert(weights.size() == features.size());
  ranges.resize(groups.size());
  for (size_t i=0; i<groups.size(); ++i)
    ranges[i] = makeRange(i);
}

void osl::rating::
FeatureSet::add(Feature *f)
{
  features.push_back(f);
  groups.push_back(new Group(f));
}

void osl::rating::
FeatureSet::add(Group *g)
{
  for (size_t i=0; i<g->size(); ++i) {
    features.push_back(&(*g)[i]);
  }
  groups.push_back(g);
}

void osl::rating::
FeatureSet::tryLoad(const std::string& input_directory) 
{
  for (size_t i=0; i<groups.size(); ++i)
    groups[i].load(input_directory, ranges[i], weights);
  for (size_t i=0; i<features.size(); ++i)
    weightslog10[i] = static_cast<int>(400*log10(weights[i]));
}

void osl::rating::
FeatureSet::setWeight(size_t feature_id, const double& value)
{
  weights[feature_id] = value; 
  weightslog10[feature_id] = static_cast<int>(400*log10(value));
}

void osl::rating::
FeatureSet::generateRating(const NumEffectState& state, const RatingEnv& env,
			   MoveLogProbVector& out) const
{
  MoveVector moves;
  LegalMoves::generate(state, moves);
  for (size_t i=0; i<moves.size(); ++i) {
    out.push_back(MoveLogProb(moves[i], makeRate(state, env, moves[i])));
  }
  out.sortByProbabilityReverse();
}

static const osl::CArray<int, 20> order_to_logprob = {{
  // osl/sample/performance/rating-perf
  // 100, 204, 355, 443, 508, 572, 587, 650, 666, 725,
  100, 204, 355, 400, 400, 400, 450, 450, 450, 450, 
  500, 500, 500, 500, 500, 600, 600, 600, 600, 700
}};
const int max_score = 999, min_score = 0;
static const osl::CArray<int, 10> score_to_logprob_tackback = {{
  633, 445, 440, 364, 252, 175, 134, 126, 128,  83,
}};
static const osl::CArray<int, 10> score_to_logprob_seeplus = {{
  729, 610, 516, 407, 344, 297, 258, 247, 220, 147,
}};
static const osl::CArray<int, 10> score_to_logprob_kingescape = {{
  358, 247, 199, 226, 171, 118, 128,  94, 100,  80,
}};

void osl::rating::
FeatureSet::generateLogProb(const NumEffectState& state, const RatingEnv& env,
			    MoveLogProbVector& out) const
{
  MoveLogProbVector score;
  generateRating(state, env, score);
  for (size_t i=0; i<score.size(); ++i) {
    const int prob = order_to_logprob[i/2 >= 20 ? 9 : i/2];
    out.push_back(MoveLogProb(score[i].getMove(), prob));
  }
}

int osl::rating::
FeatureSet::logProbTakeBack(const NumEffectState& state, const RatingEnv& env, Move move) const
{
  const int score = makeRate(state, env, move);
  return score_to_logprob_tackback[std::max(min_score, std::min(max_score, score))/100];
}
int osl::rating::
FeatureSet::logProbSeePlus(const NumEffectState& state, const RatingEnv& env,
			   Move move) const
{
  const int score = makeRate(state, env, move);
  return score_to_logprob_seeplus[std::max(min_score, std::min(max_score, score))/100];
}
int osl::rating::
FeatureSet::logProbKingEscape(const NumEffectState& state, const RatingEnv& env,
			      Move move) const
{
  const int score = makeRate(state, env, move);
  return score_to_logprob_kingescape[std::max(min_score, std::min(max_score, score))/100];
}

int osl::rating::
FeatureSet::makeRate(const NumEffectState& state, 
		     const RatingEnv& env, Move move) const
{
  int sum = 0;
  for (size_t j=0; j<groups.size(); ++j) {
    int found = groups[j].findMatch(state, move, env);
    if (found < 0)
      continue;
    found += ranges[j].first;
    sum += weightslog10[found];
  }
  return sum;
}

void osl::rating::
FeatureSet::showGroup(std::ostream& os, size_t group_id) const
{
  os << std::setprecision(3);
  group(group_id).show(os, 12, range(group_id), weights);
}

void osl::rating::
FeatureSet::save(const std::string& output_directory, size_t group_id) const
{
  group(group_id).saveResult(output_directory, range(group_id), weights);
}

/* ------------------------------------------------------------------------- */

osl::rating::
StandardFeatureSet::StandardFeatureSet()
{
  add(new TakeBackGroup());
  add(new CaptureGroup());
  add(new ContinueCapture());
  add(new Karanari());
  add(new RookDefense());
  add(new CheckGroup());
  add(new CheckmateIfCapture());
  add(new SendOff());
  add(new FromEffectGroup());
  add(new PtypeAttackedGroup());
  add(new ToSupported());
  add(new ShadowEffectGroup());
  add(new BlockGroup());
  add(new Open());

  add(new RelativeKingXGroup(true));
  add(new RelativeKingYGroup(true));
  add(new RelativeKingXGroup(false));
  add(new RelativeKingYGroup(false));
  add(new PositionXGroup());
  add(new PositionYGroup());
  
  add(new PatternGroup(U));
  add(new PatternGroup(UL));
  add(new PatternGroup(UR));
  add(new PatternGroup(L));
  add(new PatternGroup(R));
  add(new PatternGroup(D));
  add(new PatternGroup(DL));
  add(new PatternGroup(DR));

  add(new PatternGroup(UUL));
  add(new PatternGroup(UUR));

  add(new PatternLongGroup(0));
  add(new PatternLongGroup(1));
  add(new PatternLongGroup(2));
  add(new PatternLongGroup(3));

  add(new PatternLongGroup2(0));
  add(new PatternLongGroup2(1));
  add(new PatternLongGroup2(2));
  add(new PatternLongGroup2(3));

  addFinished();
  tryLoad(OslConfig::home()+"/data/rating");
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
