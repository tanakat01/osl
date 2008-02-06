/* featureSet.cc
 */
#include "osl/rating/featureSet.h"
#include "osl/rating/group.h"
#include "osl/rating/group/captureGroup.h"
#include "osl/rating/group/escape.h"
#include "osl/rating/group/positionGroup.h"
#include "osl/rating/group/patternGroup.h"
#include "osl/rating/group/bigramGroup.h"
#include "osl/rating/group/king8Group.h"
#include "osl/rating/feature/checkmate.h"
#include "osl/move_generator/legalMoves.h"
#include "osl/container/moveVector.h"
#include "osl/stat/variance.h"
#include "osl/oslConfig.h"
#include <map>
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cmath>

// statistics for each feature
// #define RATING_STAT
// show statistics loaded for each feature
// #define VERBOSE_RATING
// statistics between rating and limit
// #define RATING_STAT2

const int MinRating = -4000;

struct osl::rating::FeatureSet::Statistics
{
  /** group 以降の性質 */
  int average_after, sigma_after;
  /** group 単独の性質 */
  double average, variance, probability;
  Statistics() : average_after(0), sigma_after(0), 
		 average(0), variance(0), probability(0)
  {
  }  
};


osl::rating::
FeatureSet::FeatureSet()
  : capture_group(-1), checkmate_if_capture_group(-1), sendoff_group(-1)
{
}

osl::rating::
FeatureSet::~FeatureSet()
{
#ifdef RATING_STAT
  showStatistics(std::cerr);
#endif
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
  assert(normal_groups.size() == groups.size());
  weights.resize(features.size(), 1.0);
  weightslog10.resize(features.size(), 1);
  assert(weights.size() == features.size());
  ranges.resize(groups.size());
  for (size_t i=0; i<groups.size(); ++i)
    ranges[i] = makeRange(i);
  variance_match.resize(groups.size());
  variance_all.resize(groups.size());
  frequency.resize(groups.size());
  statistics.resize(groups.size());
}

void osl::rating::
FeatureSet::add(Feature *f)
{
  add(new Group(f));
}

void osl::rating::
FeatureSet::addCommon(Group *g)
{
  for (size_t i=0; i<g->size(); ++i) {
    features.push_back(&(*g)[i]);
  }
  groups.push_back(g);
  effective_in_check.push_back(g->effectiveInCheck());
}

void osl::rating::
FeatureSet::add(Group *g)
{
  normal_groups.push_back(true);
  addCommon(g);
}

void osl::rating::
FeatureSet::add(CaptureGroup *g)
{
  capture_group = normal_groups.size();
  normal_groups.push_back(false);
  addCommon(g);
}

void osl::rating::
FeatureSet::add(SendOffGroup *g)
{
  sendoff_group = normal_groups.size();
  normal_groups.push_back(false);
  addCommon(g);
}

void osl::rating::
FeatureSet::add(CheckmateIfCapture *f)
{
  checkmate_if_capture_group = normal_groups.size();
  normal_groups.push_back(false);  
  addCommon(new Group(f));
}

bool osl::rating::
FeatureSet::tryLoad(const std::string& input_directory) 
{
  bool result = true;
  for (size_t i=0; i<groups.size(); ++i) {
    const bool success = groups[i].load(input_directory, ranges[i], weights);
    if (! success && result)
      std::cerr << "warning: rating load failed " << groups[i].group_name << " " << i 
		<< " in " << input_directory << "\n";
    result &= success;
  }
  for (size_t i=0; i<features.size(); ++i)
    weightslog10[i] = static_cast<int>(400*log10(weights[i]));
#ifndef RATING_STAT
  std::string filename = input_directory + "/statistics.txt";
  std::ifstream is(filename.c_str());
  typedef std::map<std::string,Statistics> map_t;
  map_t table;
  std::string name;
  double a, s, p, dummy;
  while (is >> name >> a >> s >> dummy >> dummy >> p) {
    Statistics& stat = table[name];
    stat.average = a;
    stat.variance = s*s;
    stat.probability = p;
  }
  for (size_t i=0; i<groups.size(); ++i) {
    double a = 0.0, v = 0.0;
    for (size_t j=i+1; j<groups.size(); ++j) {
      map_t::iterator q = table.find(groups[j].group_name);
      if (q == table.end()) {
	result = false;
	break;
      }
      a += q->second.probability * q->second.average;
      v += q->second.probability * q->second.variance;
    }
    statistics[i] = table[groups[i].group_name];
    statistics[i].average_after = static_cast<int>(a);
    statistics[i].sigma_after = static_cast<int>(sqrt(v)*2);
#  ifdef VERBOSE_RATING
    std::cerr << groups[i].group_name
	      << " " << statistics[i].average_after
	      << " " << statistics[i].sigma_after << "\n";
#  endif
  }
#endif
  return result;
}

void osl::rating::
FeatureSet::setWeight(size_t feature_id, const double& value)
{
  weights[feature_id] = value; 
  weightslog10[feature_id] = static_cast<int>(400*log10(value));
}

void osl::rating::
FeatureSet::generateRating(const NumEffectState& state, const RatingEnv& env,
			   int limit, RatedMoveVector& out, bool in_pv) const
{
#if (defined RATING_STAT) || (defined RATING_STAT2)
  in_pv = true;
#endif
  MoveVector moves;
  LegalMoves::generate(state, moves);
  const bool in_check = EffectUtil::isKingInCheck(state.getTurn(), state);
  for (size_t i=0; i<moves.size(); ++i) {
    if (in_pv)
      out.push_back(makeRate(state, in_check, env, moves[i]));
    else {
      RatedMove r = makeRateWithCut(state, in_check, env, limit, moves[i]);
      if (r.rating() > MinRating)
	out.push_back(r);
    }
  }
  out.sort();
}

// width 4, [0,80]
static const osl::CArray<int, 20> order_to_depth = {{
    200, 250, 300, 320, 345, 370, 375, 400, 405, 420,
    420, 420, 420, 420, 420, 420, 420, 420, 430, 470,
}};
static const osl::CArray<int, 20> order_to_width = {{
    265, 440, 570, 650, 725, 800, 845, 900, 915, 945,
    970, 980, 1010,1015,1060,1085,1085,1085,1120,1290,
}};

const int sc_width = 100, sc_length = 12, sc_start = -500;
static const osl::CArray<int, sc_length> score_to_depth = {{
  360, 360, 360, 355, 345, 320, 300, 270, 260, 245, 215, 150,
}};
static const osl::CArray<int, sc_length> score_to_width = {{
  1240,1020, 920, 820, 715, 610, 525, 450, 415, 385, 335, 220,
}};

static const osl::CArray<int, sc_length> relative_score_to_depth = {{
  210, 240, 265, 290, 310, 330, 355, 370, 375, 395, 405, 425,
}};
static const osl::CArray<int, sc_length> relative_score_to_width = {{
  230, 300, 375, 460, 525, 595, 665, 730, 790, 860, 915, 1110,
}};

inline int make_prob(int score, int order, int limit, int highest) 
{
  const int order_index = std::min((int)order/4, 19);
  int result = limit+1;
  if (order_to_width[order_index] <= limit) {
    result = (order == 0) ? 100 : order_to_depth[order_index];
  }  
  score = std::max(sc_start, score);
  highest = std::max(sc_start, highest);
  const int score_index = std::min((score - sc_start)/sc_width, sc_length-1);
  if (limit > 600 && score_to_width[score_index] <= limit) {
    result = std::min(result, score_to_depth[score_index]);
  }
  if (limit > 700 && order > 0) {
    const int rscore_index = std::min((highest - score)/100, sc_length-1);
    assert(rscore_index >= 0);
    if (relative_score_to_width[rscore_index] <= limit)
      result = std::min(result, relative_score_to_depth[rscore_index]);
  }
  return result;
}

#ifdef RATING_STAT2
namespace osl
{
  namespace 
  {
    CArray2d<stat::Average,14,20> data;
    void add_stat(int limit, int rating, bool added) 
    {
      limit = std::min(limit, 999);
      limit -= 300;
      limit = std::max(limit, 0);
      rating = std::max(-999,rating);
      rating = std::min(999,rating);
      data[limit/50][(rating+1000)/100].add(added);
    }
    struct Reporter
    {
      ~Reporter()
      {
	for (size_t i=0; i<data.size2(); ++i) {
	  for (size_t j=0; j<data.size1(); ++j)
	    std::cerr << std::setprecision(3) << std::setw(8) << data[j][i].getAverage();
	  std::cerr << "\n";
	}
      }
    } _reporter;
  }
}
#endif

void osl::rating::
FeatureSet::generateLogProb(const NumEffectState& state, const RatingEnv& env,
			    int limit, MoveLogProbVector& out, bool in_pv) const
{
  RatedMoveVector score;
  generateRating(state, env, limit, score, in_pv);
  if (score.empty())
    return;
  const int highest = score[0].rating();
  for (size_t i=0; i<score.size(); ++i) {
    const int log_prob = make_prob(score[i].rating(), i, limit, highest);
#ifdef RATING_STAT2
    add_stat(limit, score[i].rating(), log_prob <= limit);
#endif
    out.push_back(MoveLogProb(score[i].move(), log_prob));
  }
}

const int max_score = 999, min_score = 0;
static const osl::CArray<int, 10> score_to_depth_takeback = {{
  // 184, 280, 243, 176, 158, 131,  71,  74,  92,  64,
  250, 250, 180, 160, 130,  80,  80,  80,  65, 50
}};
static const osl::CArray<int, 10> score_to_depth_seeplus = {{
  // 408, 444, 289, 287, 246, 203, 179, 190, 145, 127,
  450, 300, 300, 250, 200, 180, 180, 150, 130, 100,
}};
static const osl::CArray<int, 10> score_to_depth_kingescape = {{
  // 75,  97,  97,  35, 100, 127,  47,  79,  48,  57, 
  100, 100, 100, 100, 100, 100, 80, 80, 50, 50,
}};

int osl::rating::
FeatureSet::logProbTakeBack(const NumEffectState& state, const RatingEnv& env, Move move) const
{
  const bool in_check = EffectUtil::isKingInCheck(state.getTurn(), state);
  const int score = makeRate(state, in_check, env, move).rating();
  return score_to_depth_takeback[std::max(min_score, std::min(max_score, score))/100];
}
int osl::rating::
FeatureSet::logProbSeePlus(const NumEffectState& state, const RatingEnv& env,
			   Move move) const
{
  const bool in_check = EffectUtil::isKingInCheck(state.getTurn(), state);
  const int score = makeRate(state, in_check, env, move).rating();
  return score_to_depth_seeplus[std::max(min_score, std::min(max_score, score))/100];
}
int osl::rating::
FeatureSet::logProbKingEscape(const NumEffectState& state, const RatingEnv& env,
			      Move move) const
{
  const bool in_check = EffectUtil::isKingInCheck(state.getTurn(), state);
  const int score = makeRate(state, in_check, env, move).rating();
  const int prob = score_to_depth_kingescape[std::max(min_score, std::min(max_score, score))/100];
  assert(prob > 0);
  return prob;
}

int osl::rating::
FeatureSet::rating(const NumEffectState& state, 
		   const RatingEnv& env, Move move, size_t group_id) const
{
  int found = groups[group_id].findMatch(state, move, env);
  if (found < 0) {
#ifdef RATING_STAT
    frequency[group_id].add(0);
    variance_all[group_id].add(0);
#endif
    return 0;
  }
  found += ranges[group_id].first;
#ifdef RATING_STAT
  frequency[group_id].add(1);
  variance_match[group_id].add(weightslog10[found]);
  variance_all[group_id].add(weightslog10[found]);
#endif
  return weightslog10[found];
}

const osl::rating::RatedMove osl::rating::
FeatureSet::makeRate(const NumEffectState& state, bool in_check,
		     const RatingEnv& env, Move move) const
{
  int sum = 0;
  for (size_t j=0; j<groups.size(); ++j) {
    if (! normal_groups[j])
      continue;
    if (in_check && ! effectiveInCheck(j))
      continue;
    sum += rating(state, env, move, j);
  }
  int capture = 0;
  if (capture_group >= 0)
    capture = rating(state, env, move, capture_group);
  int checkmate_if_capture = 0;
  if (checkmate_if_capture_group >= 0)
    checkmate_if_capture = rating(state, env, move, checkmate_if_capture_group);
  sum += checkmate_if_capture;
  int sendoff = 0;
  if (sendoff_group >= 0)
    sendoff = rating(state, env, move, sendoff_group);
  sum += sendoff;

  if (checkmate_if_capture > 0)
    capture = std::max(0, capture);
  else if (sendoff > 0 && capture < 0)
    capture /= 2;
  const int optimistic = sum + std::max(0, capture);
  sum += capture;
  
  return RatedMove(move, sum, optimistic);
}


static const osl::CArray<int, 16> threshold = {{
    // 0, 50, 100, 150, 200, ...
    0, 0, 0, 0, 0, 0, 
    0, 0, 0, -100, 
    -200, -300, -300, -400,
    -500, -600, 
}};

const osl::rating::RatedMove osl::rating::
FeatureSet::makeRateWithCut(const NumEffectState& state, 
			    bool in_check,
			    const RatingEnv& env, 
			    int limit, Move move) const
{
  if (limit >= 800)
    return makeRate(state, in_check, env, move);

  limit /= 50;
  int sum = 0;
  int capture = 0;
  int checkmate_if_capture = 0;
  for (size_t j=0; j<groups.size(); ++j) {
    if (in_check && ! effectiveInCheck(j))
      continue;
    const int r = rating(state, env, move, j);
    sum += r;
    if ((int)j == capture_group) {
      capture = r;
    }
    else if ((int)j == checkmate_if_capture_group) {
      checkmate_if_capture = r;
      if (checkmate_if_capture > 0 && capture < 0) {
	sum -= capture;
	capture = 0;
      }
    }
    // cut?
    if (j % 4 == 3) {
      int sigma = statistics[j].sigma_after;
      if (sum + statistics[j].average_after + sigma < threshold[limit]) {
	return RatedMove(move, MinRating, MinRating);
      }
    }
  }

  const int optimistic = sum + std::max(0, capture);  
  return RatedMove(move, sum, optimistic);
}

const std::string osl::rating::
FeatureSet::annotate(const NumEffectState& state, 
		     const RatingEnv& env, Move move) const
{
  const bool in_check = EffectUtil::isKingInCheck(state.getTurn(), state);
  vector<std::pair<int, std::string> > values;
  for (size_t j=0; j<groups.size(); ++j) {
    if (in_check && ! effectiveInCheck(j))
      continue;
    int found = groups[j].findMatch(state, move, env);
    if (found < 0)
      continue;
    found += ranges[j].first;
    values.push_back(std::make_pair(weightslog10[found], groups[j].group_name));
  }
  std::sort(values.begin(), values.end());
  std::reverse(values.begin(), values.end());
  std::ostringstream ss;
  for (size_t i=0; i<values.size(); ++i) {
    if (i)
      ss << "  ";
    ss << values[i].second << " " << values[i].first;
  }
  return ss.str();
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

void osl::rating::
FeatureSet::showStatistics(std::ostream& os) const
{
  os << std::setprecision(3);
  for (size_t i=0; i<groups.size(); ++i) {
    os << groups[i].group_name 
       << "\t" << variance_match[i].getAverage() 
       << "\t" << sqrt(variance_match[i].variance())
       << "\t" << variance_all[i].getAverage() 
       << "\t" << sqrt(variance_all[i].variance())
       << "\t" << frequency[i].getAverage() 
       << "\n";
  }
}

/* ------------------------------------------------------------------------- */

osl::rating::
StandardFeatureSet::StandardFeatureSet(bool allow_load_failure)
{
  add(new CaptureGroup());
  add(new FromEffectGroup());
  add(new RelativeKingXGroup(true));
  add(new RelativeKingYGroup(true));
  add(new PositionYGroup());
  add(new PatternGroup(U));
  add(new PatternGroup(D));
  add(new TakeBackGroup());
  add(new CheckGroup());

  add(new RelativeKingXGroup(false));
  add(new PtypeAttackedGroup());
  add(new ToSupported());
  add(new PatternLongGroup(0));
  add(new PatternGroup(L));
  add(new PositionXGroup());
  add(new BlockGroup());
  add(new PatternGroup(R));
  add(new PatternGroup(DR));
  add(new RelativeKingYGroup(false));
  add(new PatternGroup(UL));
  add(new PatternGroup(UR));
  add(new PatternGroup(DL));

  add(new ImmediateAddSupportGroup()); // 300 cycles
  add(new PatternGroup(UUR));
  add(new PatternGroup(UUL));
  add(new AttackKing8Group());
  add(new DefenseKing8Group());

  add(new PatternGroup(U,U));
  add(new PatternLongGroup(3));
  add(new PatternBlockGroup(ROOK));
  add(new PatternLongGroup(2));
  add(new ChaseGroup());
  add(new OpenGroup());
  add(new PatternGroup(R,R));
  add(new PatternGroup(L,L));

  add(new PatternLongGroup(1));
  add(new PatternBlockGroup(BISHOP));
  add(new PatternLongGroup2(1));
  add(new PatternLongGroup2(0));
  add(new PatternGroup(UR,R));
  add(new PatternGroup(UL,L));

  add(new PatternBlockGroup(LANCE));
  add(new BigramAttackGroup(true, true));
  add(new BigramAttackGroup(false, true));
  add(new PatternLongGroup2(2));
  add(new PatternLongGroup2(3));
  add(new BigramAttackGroup(true, false));
  add(new KaranariGroup());
  add(new BigramAttackGroup(false, false));

  add(new Threatmate());
  add(new ContinueCapture());
  add(new DropCapturedGroup());
  add(new ImmediateEscapeGroup());

  add(new BadLanceGroup());
  add(new SendOffGroup());
  add(new PawnAttack());
  add(new RookDefense());

  add(new ShadowEffectGroup());
  add(new CheckmateIfCapture());

  add(new KingEscapeGroup());
  add(new PinGroup());
  add(new EscapePin());

  addFinished();
  bool success = tryLoad(OslConfig::home()+"/data/rating");
  if (! allow_load_failure && ! success) {
    std::cerr << "error: unable to load rating from " << OslConfig::home()+"/data/rating";
    throw std::runtime_error("load failed " + OslConfig::home()+"/data/rating");
  }
}

osl::rating::
CaptureSet::CaptureSet(bool allow_load_failure)
{
  add(new CaptureGroup());
  add(new ShadowEffectGroup());

  addFinished();
  bool success = tryLoad(OslConfig::home()+"/data/rating");
  if (! allow_load_failure && ! success) {
    std::cerr << "error: unable to load rating from " << OslConfig::home()+"/data/rating";
    throw std::runtime_error("load failed " + OslConfig::home()+"/data/rating");
  }
}

osl::rating::
TacticalSet::TacticalSet(bool allow_load_failure)
{
  add(new TakeBackGroup());
  add(new CaptureGroup());
  add(new ContinueCapture());
  add(new PinGroup());
  add(new CheckGroup());
  add(new CheckmateIfCapture());
  add(new Threatmate());
  add(new SendOffGroup());
  add(new FromEffectGroup());
  add(new PtypeAttackedGroup());
  add(new ToSupported());
  add(new ShadowEffectGroup());
  add(new BlockGroup());
  add(new OpenGroup());

  addFinished();
  bool success = tryLoad(OslConfig::home()+"/data/rating");
  if (! allow_load_failure && ! success) {
    std::cerr << "error: unable to load rating from " << OslConfig::home()+"/data/rating";
    throw std::runtime_error("load failed " + OslConfig::home()+"/data/rating");
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
