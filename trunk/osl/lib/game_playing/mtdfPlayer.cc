/* mtdfPlayer.cc
 */
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/search/mtdf.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/compositEvalHashEffectState.h"
#include "osl/evalHashEffectState.h"
#include "osl/category/standardMoveGenerator.h"
#include "osl/real_time.h"

osl::game_playing::
MtdfPlayer::MtdfPlayer()	// TODO
  : limit(1200), node_limit(200000), table_size(1000000)
{
}

osl::game_playing::
MtdfPlayer::~MtdfPlayer()
{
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
PlainMtdfPlayer::selectBestMove(const GameState& gs)
{
  SimpleHashTable table(table_size,-5);
  CountRecorder recorder;

  typedef MTDF<EvalHashEffectState,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;
  EvalHashEffectState state(gs.state());
  mtdf_t searcher(state, table, recorder);
  const Move best_move =
    searcher.computeBestMoveIteratively(limit,
					    Move::PASS(),
					    200,600,
					    node_limit,
					    RealTime(5));
  return best_move;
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
PairMtdfPlayer::selectBestMove(const GameState& gs)
{
  SimpleHashTable table(table_size,-5);
  CountRecorder recorder;

  typedef MTDF<CompositEvalHashEffectState,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;
  CompositEvalHashEffectState state(gs.state());
  mtdf_t searcher(state, table, recorder);
  const Move best_move =
    searcher.computeBestMoveIteratively(limit,
					    Move::PASS(),
					    200,600,
					    node_limit,
					    RealTime(5));
  return best_move;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
