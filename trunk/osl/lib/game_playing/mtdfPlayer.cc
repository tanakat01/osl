/* mtdfPlayer.cc
 */
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/game_playing/historyToTable.h"
#include "osl/search/mtdf.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/search/timeControl.h"
#include "osl/state/compositEvalHashEffectState.h"
#include "osl/state/evalHashEffectState.h"
#include "osl/category/standardMoveGenerator.h"

osl::game_playing::
MtdfPlayer::MtdfPlayer()	// TODO
  : limit(1200), node_limit(200000), table_size(1000000),
    table_record_limit(-5), initial_limit(600), deepening_step(200)
{
}

osl::game_playing::
MtdfPlayer::~MtdfPlayer()
{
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

template <class Searcher>
const osl::Move osl::game_playing::
MtdfPlayer::search(const GameState& state, Searcher& searcher, int seconds)
{
  const MoveStack& history = state.moveHistory();
  const int seconds_for_this_move = 
	search::TimeControl::secondsForThisMove(seconds);
  const Move best_move = 
    searcher.computeBestMoveIteratively(limit,
					history.lastMove(),
					deepening_step, initial_limit,
					node_limit,
					misc::RealTime(seconds_for_this_move));
  return best_move;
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
  SimpleHashTable table(table_size, table_record_limit, verbose);
  CountRecorder recorder;

  typedef MTDF<EvalHashEffectState,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  HistoryToTable::adjustTable
    (gs, table, mtdf_t::winValue(BLACK), 0, mtdf_t::winValue(WHITE));

  EvalHashEffectState state(gs.state());
  mtdf_t searcher(state, table, recorder);  
  return search(gs, searcher, seconds);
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
  SimpleHashTable table(table_size, table_record_limit, verbose);
  CountRecorder recorder;

  typedef MTDF<CompositEvalHashEffectState,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  HistoryToTable::adjustTable
    (gs, table, mtdf_t::winValue(BLACK), 0, mtdf_t::winValue(WHITE));

  CompositEvalHashEffectState state(gs.state());
  mtdf_t searcher(state, table, recorder);
  return search(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
