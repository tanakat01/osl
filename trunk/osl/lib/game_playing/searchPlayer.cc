/* searchPlayer.cc
 */
#include "osl/game_playing/searchPlayer.h"
#include "osl/game_playing/searchPlayer.tcc"
#include "osl/game_playing/historyToTable.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/tableStack.h"
#include "osl/search/searchRecorder.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/timeControl.h"
#include "osl/search/fixedEval.h"
#include "osl/search/bigramKillerMove.h"
#include "osl/search/searchMoveList.h"
#include "osl/search/hashRejections.h"
#include "osl/search/analyzer/tableAnalyzer.h"
#include "osl/checkmate/checkmateSearcher.h"
#include "osl/enter_king/enterKing.h"
#include "osl/progress/effect5x3.h"
#include "osl/container/moveStack.h"
#include "osl/misc/nonBlockDelete.h"
#include "osl/misc/ctime.h"
#include <iostream>
#include <ctime>
#include <cmath>

#ifdef __MINGW32__
#define OSL_DEV_NULL "nul"
#else
#define OSL_DEV_NULL "/dev/null"
#endif

osl::game_playing::SearchPlayer::
Config::Config()
  : limit(1200), node_limit(800000), table_size(10000),
    table_record_limit(0), initial_limit(600), deepening_step(200),
    total_checkmate_limit(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT),
    verbose(0), next_iteration_coefficient(4), draw_coef(-1)
{
}

bool osl::game_playing::operator==(const SearchPlayer::Config& l, 
				   const SearchPlayer::Config& r)
{
  return (l.limit == r.limit) && (l.node_limit == r.node_limit)
    && (l.table_size == r.table_size) 
    && (l.table_record_limit == r.table_record_limit)
    && (l.initial_limit == r.initial_limit)
    && (l.deepening_step == r.deepening_step)
    && (l.total_checkmate_limit == r.total_checkmate_limit)
    && (l.verbose == r.verbose)
    && (l.next_iteration_coefficient == r.next_iteration_coefficient)
    && (l.draw_coef == r.draw_coef);
}

osl::game_playing::
SearchPlayer::SearchPlayer()
  : recorder_ptr(new SearchRecorder(OSL_DEV_NULL)),
    bigram_ptr(new search::BigramKillerMove()),
    table_stack_ptr(new TableStack()),
    rejections_ptr(new search::HashRejections),
    key_of_move(new KeyOfMove()),
    searching(0),
    plan_stop(false), root_ignore_moves(0)
{
}

osl::game_playing::
SearchPlayer::SearchPlayer(const SearchPlayer& copy)
  : ComputerPlayer(copy), config(copy.config),
    recorder_ptr(new SearchRecorder(OSL_DEV_NULL)),
    bigram_ptr(new search::BigramKillerMove()),
    table_stack_ptr(),
    rejections_ptr(new search::HashRejections),
    key_of_move(new KeyOfMove()),
    searching(0), plan_stop(false),
    root_ignore_moves(0)
{
  if (copy.table_stack_ptr)
    table_stack_ptr.reset(new TableStack(*copy.table_stack_ptr));
}

osl::game_playing::
SearchPlayer::~SearchPlayer()
{
}

void osl::game_playing::
SearchPlayer::enableTableStack(bool enable)
{
  if (enable)
  {
    if (! table_stack_ptr)
      table_stack_ptr.reset(new TableStack());
  }
  else
  {
    table_stack_ptr.reset();
  }
}

void osl::game_playing::
SearchPlayer::swapTable(SearchPlayer& other)
{
  table_ptr.swap(other.table_ptr);
}

bool osl::game_playing::
SearchPlayer::canStopSearch()
{
  return searching;
}

bool osl::game_playing::
SearchPlayer::stopSearchNow()
{
  plan_stop = true;
  if (! searching)
  {
    std::cerr << "SearchPlayer not searching ";
    const time_t now = time(0);
    char ctime_buf[64];
    std::cerr << ctime_r(&now, ctime_buf);
    return false;
  }
  searcher->stopNow();
  return true;
}

void osl::game_playing::
SearchPlayer::setTotalCheckmateLimit(int limit)
{
  config.total_checkmate_limit = limit;
}

void osl::game_playing::
SearchPlayer::resetRecorder(search::SearchRecorder *new_recorder)
{
  recorder_ptr.reset(new_recorder);
}

const osl::MilliSeconds::Interval osl::game_playing::
SearchPlayer::setUpTable(const GameState& gs, int pawn_value)
{
  const MilliSeconds started = MilliSeconds::now();
  time_t t = time(0);
  char ctime_buf[64];
  if (table_ptr.get() && table_ptr->verboseLevel() > 2)
  {
    std::cerr << "setUpTable " << ctime_r(&t, ctime_buf)
	      << std::flush;
  }
  
  // release cherkmate_ptr first
  NonBlockDelete::reset(checkmate_ptr);

  const int black_win = search::FixedEval::winByLoop(BLACK);
  const int white_win = search::FixedEval::winByLoop(WHITE);
  if (table_ptr.get()) {
    table_ptr->clear();
  }
  else {
    try 
    {
      table_ptr.reset(new SimpleHashTable(config.table_size, 
					  config.table_record_limit, config.verbose));
    }
    catch (std::bad_alloc&)
    {
      enableTableStack(false);
      NonBlockDelete::deleteAll();
      std::cerr << "\atable allocation failed, try agaian" << std::endl;
      table_ptr.reset(new SimpleHashTable(config.table_size, 
					  config.table_record_limit, config.verbose));
    }
  }
  table_ptr->setVerbose(config.verbose);
  if (table_stack_ptr)
    table_stack_ptr->migrate(*table_ptr);

  HistoryToTable::adjustTable(gs, *table_ptr, black_win, config.draw_coef*pawn_value, white_win);
  HistoryToTable::adjustRejections(gs, *rejections_ptr);
  try 
  {
    checkmate_ptr.reset(new CheckmateSearcher(config.total_checkmate_limit));
  }
  catch (std::bad_alloc&)
  {
    enableTableStack(false);
    NonBlockDelete::deleteAll();
    std::cerr << "\acheckmate allocation failed, try agaian" << std::endl;
    checkmate_ptr.reset(new CheckmateSearcher(config.total_checkmate_limit));
  }
  checkmate_ptr->writeRootHistory(gs.counter(), gs.moveHistory(),
				  gs.state(), gs.state().getTurn());

  if (table_ptr->verboseLevel() > 2)
  {
    t = time(0);
    std::cerr << "setup done " << ctime_r(&t, ctime_buf) 
	      << std::flush;
  }
  return MilliSeconds::now() - started;
}

void osl::game_playing::
SearchPlayer::setDepthLimit(int l, int il, int ds)
{
  config.limit = l;
  config.initial_limit = il;
  config.deepening_step = ds;
}

void osl::game_playing::
SearchPlayer::setNodeLimit(int nl)
{
  config.node_limit = nl;
}

void osl::game_playing::
SearchPlayer::setTableLimit(int size, int record_limit)
{
  config.table_size = size;
  config.table_record_limit = record_limit;

  table_ptr.reset();
}

void osl::game_playing::
SearchPlayer::setVerbose(int v)
{
  config.verbose = v;
  if (table_ptr)
    table_ptr->setVerbose(v);
}

void osl::game_playing::
SearchPlayer::setNextIterationCoefficient(double new_value)
{
  config.next_iteration_coefficient = new_value;
  if (searcher)
    searcher->setNextIterationCoefficient(new_value);
}

void osl::game_playing::
SearchPlayer::pushMove(Move move)
{
  if (table_stack_ptr)
  {
    try
    {
      if (table_ptr.get() && (move == key_of_move->best_move))
      {
	table_stack_ptr->pushMove(move, key_of_move->root, *table_ptr);
      }
      else
      {
	table_stack_ptr->pushMove(move);
      }
    }
    catch (std::bad_alloc&)
    {
      std::cerr << "disabled table stack because of bad_alloc\n";
      enableTableStack(false);
      NonBlockDelete::deleteAll();
    }
  }
}
void osl::game_playing::
SearchPlayer::popMove()
{
  if (table_stack_ptr)
    table_stack_ptr->popMove();
}

int osl::game_playing::
SearchPlayer::secondsForThisMove(const GameState& state, int time_limit, int elapsed,
				 int byoyomi) const
{
  return secondsForThisMove(state, time_limit, elapsed, byoyomi,
			    table_ptr.get() ? table_ptr->verboseLevel() : 0);
}

int osl::game_playing::
SearchPlayer::secondsForThisMove(const GameState& state, int time_limit, int elapsed,
				 int byoyomi, int verboseness)
{
  if (byoyomi < 0)
    return -1; // 無限

  if (time_limit - elapsed < byoyomi)
    return byoyomi;
  const int time_limit_org = time_limit;
  const int moves = state.moveHistory().size();
  if (byoyomi == 0)
  {
    // 330手指せるようにする
    // http://www32.ocn.ne.jp/~yss/csa14rep.html
    // 90秒から1秒将棋に入るので240で良い (330-90)
    time_limit -= std::max(0, (240 - moves));
  }
  const int time_left = time_limit - elapsed;
  if (time_left <= 1)
    return 1;
  const int seconds_for_this_move 
    = search::TimeControl::secondsForThisMove(time_left);

  // Think more if book leads us to near endgame
  const progress::Effect5x3 progress(state.state());
  if (time_left >= 600*time_limit_org/1500)
  {
    if ((progress.progress16().value() >= 15)
	&& ((progress.progress16(BLACK).value() >= 13)
	    || (progress.progress16(WHITE).value() >= 13))) {
      if (verboseness)
	std::cerr << "  time control endgame ext\n";
      return seconds_for_this_move*2;
    }
  }
  if (byoyomi == 0) 
  {
    // do not think too much in opening
    if (progress.progress16().value() == 0) {
      if (verboseness)
	std::cerr << "  time control progress0 limit " << 25*time_limit_org/1500 << "\n";
      return std::min(std::max(1, 25*time_limit_org/1500), seconds_for_this_move);
    }
    if (progress.progress16().value() <= 3 && moves <= 40) {
      if (verboseness)
	std::cerr << "  time control progress4 limit " << 38*time_limit_org/1500 << "\n";
      return std::min(std::max(1, 38*time_limit_org/1500), seconds_for_this_move);
    }
  }
  // others
  return std::max(byoyomi, seconds_for_this_move);
}


const osl::search::TimeAssigned osl::game_playing::
SearchPlayer::assignTime(const GameState& state, int limit, int elapsed,
			 int byoyomi) const
{
  const int seconds_for_this_move
    = secondsForThisMove(state, limit, elapsed, byoyomi);
  const int seconds_max = (byoyomi && (limit - elapsed) < byoyomi)
    ? seconds_for_this_move
    : std::min(seconds_for_this_move*5, std::max(seconds_for_this_move, (limit-elapsed)/2));
  return search::TimeAssigned(MilliSeconds::Interval(seconds_for_this_move*1000),
			      MilliSeconds::Interval(seconds_max*1000));
}

const osl::game_playing::MoveWithComment osl::game_playing::
SearchPlayer::selectBestMove(const GameState& state, int limit, int elapsed,
			     int byoyomi)
{
  if (EnterKing::canDeclareWin(state.state()))
    return MoveWithComment(Move::DeclareWin());
  if (byoyomi > 0 
      && (limit - elapsed) < byoyomi 
      && config.next_iteration_coefficient > 1.0)
    setNextIterationCoefficient(1.0);
  return searchWithSecondsForThisMove(state, assignTime(state, limit, elapsed, byoyomi));
}

void osl::game_playing::
SearchPlayer::pickUpBestMoves(const GameState& game_state, MoveVector& out) const
{
  if (!table_ptr)
    return;

  const HashKey& key = game_state.state().getHash();
  const SimpleHashRecord *record = table_ptr->find(key);
  if (! record)
    return;

  if (record->qrecord.bestMove().isNormal())
    out.push_back(record->qrecord.bestMove());

  const Player turn = game_state.state().getTurn();

  int best_value = search::FixedEval::winByCheckmate(alt(turn));
  Move best_move = Move::INVALID();
  for (int limit=600; limit<=1200; limit+=200)
  {
    SearchMoveSet::const_range r(record->moves());
    for (SearchMoveSet::const_iterator it=r.first; it != r.last; it++)
    {
      if (! it->record)
	continue;
      if (out.isMember(it->getMove()))
	continue;
      if (! it->getMove().isNormal())
	continue;
      if (it->getLogProb() > limit)
	continue;
      if (it->record->hasLowerBound(0)
	  && eval::betterThan(turn, it->record->lowerBound(), best_value) 
	  && (! out.isMember(it->getMove())))
      {
	best_move = it->getMove();
	best_value = it->record->upperBound();
      }
    }
    if (best_move.isNormal())
    {
      out.push_back(best_move);
      break;
    }
  }
  if (record->bestMove().getMove().isNormal())
    out.push_back(record->bestMove().getMove());
  out.unique();
}

void osl::game_playing::
SearchPlayer::fillMoveComment(MoveWithComment& move, const GameState& state,
			      const SimpleHashTable *table, int pawn_value)
{
  if (! table)
    return;
  HashKey key = state.state().getHash();
  move.root = key;
  const SimpleHashRecord *record = table->find(key);
  if (! record || ! record->hasLowerBound(0))
    return;
  move.value = static_cast<int>(record->lowerBound() * 100.0 / pawn_value);
  try
  {
    if (! move.move.isInvalid()) {
      MoveVector pv;
      table->getPV(key.newHashWithMove(move.move), pv);
      for (size_t i=0; i<pv.size(); ++i) {
	move.moves.push_back(pv[i]);
      }
    }
  }
  catch (std::bad_alloc&)
  {
    std::cerr << "stop fillMoveComment by bad_alloc" << std::cerr;
    NonBlockDelete::deleteAll();
  }
}

void osl::game_playing::
SearchPlayer::setTimeAssign(const search::TimeAssigned& new_assign)
{
  if (searcher)
  {
    searcher->setTimeAssign(new_assign);
  }
}
const osl::MilliSeconds osl::game_playing::
SearchPlayer::startTime() const
{
  if (searcher)
  {
    return searcher->startTime();
  }
  return MilliSeconds();
}

#ifdef USE_NTESUKI
osl::game_playing::SearchPlayer::
NtesukiThread::NtesukiThread(Move& next_move,
	      volatile bool *thread_finished,
	      volatile bool *stop_flag,
	      NumEffectState state)
  : next_move(next_move), thread_finished(thread_finished),
    stop_flag(stop_flag), state(state)
{
}

void osl::game_playing::SearchPlayer::
NtesukiThread::operator()()
{
  std::cerr << "start ntesuki search\n";
  *thread_finished = false;

  const Player P = state.getTurn();
  const HashKey key = osl::HashKey::calcHash(state);;

  boost::scoped_ptr<osl::ntesuki::NtesukiAttackMoveGenerator>
    gam(new osl::ntesuki::GetAttackMoves());
  boost::scoped_ptr<osl::ntesuki::NtesukiDefenseMoveGenerator>
    gdm(new osl::ntesuki::GetDefenseMoves());

  osl::ntesuki::NtesukiSearcher
    searcher(state, gam.get(), gdm.get(), 500000u, stop_flag, true, 2);
   
  try
  {
    int ntesuki_num = searcher.searchSlow(P, 10000000);
    if (-1 != ntesuki_num)
    {
      const osl::ntesuki::PdNtesukiTable& table
	= searcher.getTableSlow(P);
      const osl::ntesuki::PdNtesukiRecord *record
	= table.find(key);
      next_move = record->getBestMove(ntesuki_num).getMove();
    }
  }
  catch (ntesuki::ReadNodeLimit& e)
  {
  }
  catch (ntesuki::TableFull& e)
  {
  }
  catch (std::runtime_error& e)
  {
    std::cerr << e.what() << "\n";
  }
  std::cerr << "end ntesuki search\n";
  *thread_finished = true;
}
#endif
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
