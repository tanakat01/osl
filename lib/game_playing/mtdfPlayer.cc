/* mtdfPlayer.cc
 */
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/searchPlayer.tcc"
#include "osl/search/mtdf.h"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/eachPlayerProgressEval.h"
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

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
PlainMtdfPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef MTDF<PieceEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  mtdf_t searcher(gs.state(), checker, *table_ptr, *recorder_ptr);  
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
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
PairMtdfPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef MTDF<eval::PiecePairPieceEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  mtdf_t searcher(gs.state(), checker, *table_ptr, *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
ProgressMtdfPlayer::ProgressMtdfPlayer()
{
}

osl::game_playing::
ProgressMtdfPlayer::~ProgressMtdfPlayer()
{
}


const osl::Move osl::game_playing::
ProgressMtdfPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef MTDF<eval::ProgressEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  mtdf_t searcher(gs.state(), checker, *table_ptr, *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
EachPlayerProgressMtdfPlayer::EachPlayerProgressMtdfPlayer()
{
}

osl::game_playing::
EachPlayerProgressMtdfPlayer::~EachPlayerProgressMtdfPlayer()
{
}


const osl::Move osl::game_playing::
EachPlayerProgressMtdfPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef MTDF<eval::EachPlayerProgressEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> mtdf_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  mtdf_t searcher(gs.state(), checker, *table_ptr, *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
