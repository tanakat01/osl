/* mtdfPlayer.cc
 */
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/mtdfPlayer.tcc"
#include "osl/game_playing/historyToTable.h"
#include "osl/search/mtdf.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/compositEval.h"
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

osl::game_playing::
MtdfPlayer::MtdfPlayer()
  : limit(1200), node_limit(200000), table_size(1000000),
    table_record_limit(-5), initial_limit(600), deepening_step(200),
    recorder_ptr(new SearchRecorder("/dev/null"))
{
}

osl::game_playing::
MtdfPlayer::~MtdfPlayer()
{
}

void osl::game_playing::
MtdfPlayer::resetRecorder(search::SearchRecorder *new_recorder)
{
  recorder_ptr.reset(new_recorder);
}

void osl::game_playing::
MtdfPlayer::setUpTable(const GameState& gs,
		       int black_win, int draw, int white_win)
{
  if (! table_ptr.get())
    table_ptr.reset(new SimpleHashTable(table_size, table_record_limit, verbose));
  else
    table_ptr->clear();
  HistoryToTable::adjustTable(gs, *table_ptr, black_win, draw, white_win);
}

void osl::game_playing::
MtdfPlayer::setDepthLimit(int l, int il, int ds)
{
  limit = l;
  initial_limit = il;
  deepening_step = ds;
}

void osl::game_playing::
MtdfPlayer::setNodeLimit(int nl)
{
  node_limit = nl;
}

void osl::game_playing::
MtdfPlayer::setTableLimit(int size, int record_limit)
{
  table_size = size;
  table_record_limit = record_limit;

  table_ptr.reset();
}

void osl::game_playing::
MtdfPlayer::setVerbose(bool v)
{
  verbose = v;
}

void osl::game_playing::
MtdfPlayer::pushMove(Move)
{
}
void osl::game_playing::
MtdfPlayer::popMove()
{
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
PlainMtdfPlayer::PlainMtdfPlayer()
{
}

osl::game_playing::
PlainMtdfPlayer::~PlainMtdfPlayer()
{
}

const osl::Move osl::game_playing::
PlainMtdfPlayer::selectBestMove(const GameState& gs, int seconds)
{
  typedef MTDF<PieceEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  setUpTable(gs, mtdf_t::winValue(BLACK), 0, mtdf_t::winValue(WHITE));
  mtdf_t searcher(gs.state(), *table_ptr, *recorder_ptr);  
  return searchWithTotalTimeLeft(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
PairMtdfPlayer::PairMtdfPlayer()
{
}

osl::game_playing::
PairMtdfPlayer::~PairMtdfPlayer()
{
}


const osl::Move osl::game_playing::
PairMtdfPlayer::selectBestMove(const GameState& gs, int seconds)
{
  typedef MTDF<eval::CompositEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  setUpTable(gs, mtdf_t::winValue(BLACK), 0, mtdf_t::winValue(WHITE));

  mtdf_t searcher(gs.state(), *table_ptr, *recorder_ptr);
  return searchWithTotalTimeLeft(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
