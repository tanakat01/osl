/* searchPlayer.cc
 */
#include "osl/game_playing/searchPlayer.h"
#include "osl/game_playing/historyToTable.h"
#include "osl/game_playing/gameState.h"
#include "osl/search/searchRecorder.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/timeControl.h"
#include "osl/search/searchEvalBase.h"
#include "osl/search/bigramKillerMove.h"
#include "osl/checkmate/checkmateSearcher.h"
#include "osl/container/moveStack.h"
#include <iostream>

osl::game_playing::
SearchPlayer::SearchPlayer()
  : limit(1200), node_limit(200000), table_size(1000000),
    table_record_limit(-5), initial_limit(600), deepening_step(200),
    total_checkmate_limit(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT),
    verbose(false), 
    recorder_ptr(new SearchRecorder("/dev/null")),
    bigram_ptr(new search::BigramKillerMove()),
    stop_flag(0)
{
}

osl::game_playing::
SearchPlayer::~SearchPlayer()
{
}

void osl::game_playing::
SearchPlayer::stopSearchNow()
{
  if (! stop_flag.notify)
  {
    std::cerr << "SearchPlayer stop_flag is null\n";
    return;
  }
  *stop_flag.notify = Alarm::TIMEOUT;
}

void osl::game_playing::
SearchPlayer::setTotalCheckmateLimit(int limit)
{
  total_checkmate_limit = limit;
}

void osl::game_playing::
SearchPlayer::resetRecorder(search::SearchRecorder *new_recorder)
{
  recorder_ptr.reset(new_recorder);
}

void osl::game_playing::
SearchPlayer::setUpTable(const GameState& gs, int draw)
{
  const int black_win = search::FixedEval::winByLoop(BLACK);
  const int white_win = search::FixedEval::winByLoop(WHITE);
  if (! table_ptr.get())
    table_ptr.reset(new SimpleHashTable(table_size, table_record_limit, verbose));
  else
    table_ptr->clear();
  HistoryToTable::adjustTable(gs, *table_ptr, black_win, draw, white_win);
}

void osl::game_playing::
SearchPlayer::setDepthLimit(int l, int il, int ds)
{
  limit = l;
  initial_limit = il;
  deepening_step = ds;
}

void osl::game_playing::
SearchPlayer::setNodeLimit(int nl)
{
  node_limit = nl;
}

void osl::game_playing::
SearchPlayer::setTableLimit(int size, int record_limit)
{
  table_size = size;
  table_record_limit = record_limit;

  table_ptr.reset();
}

void osl::game_playing::
SearchPlayer::setVerbose(bool v)
{
  verbose = v;
}

void osl::game_playing::
SearchPlayer::pushMove(Move)
{
}
void osl::game_playing::
SearchPlayer::popMove()
{
}

const osl::Move osl::game_playing::
SearchPlayer::selectBestMove(const GameState& state, int total_seconds)
{
  // 330手指せるようにする
  // http://www32.ocn.ne.jp/~yss/csa14rep.html
  // 早指しが目立つので240にしておく
  total_seconds -= (240 - static_cast<int>(state.moveHistory().size()));
  const int seconds_for_this_move 
    = ((total_seconds <= 1) 
       ? 1
       : search::TimeControl::secondsForThisMove(total_seconds));
  return searchWithSecondsForThisMove(state, seconds_for_this_move);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
