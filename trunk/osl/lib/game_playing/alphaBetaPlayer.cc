/* alphaBetaPlayer.cc
 */
#include "osl/game_playing/alphaBetaPlayer.h"
#include "osl/game_playing/searchPlayer.tcc"
#include "osl/search/alphaBeta.h"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/progressEval.h"
#include "osl/eval/eachPlayerProgressEval.h"
#include "osl/eval/pieceEval.h"
#include "osl/category/standardMoveGenerator.h"

/* ------------------------------------------------------------------------- */

osl::game_playing::
PlainAlphaBetaPlayer::PlainAlphaBetaPlayer()
{
}

osl::game_playing::
PlainAlphaBetaPlayer::~PlainAlphaBetaPlayer()
{
}

const osl::Move osl::game_playing::
PlainAlphaBetaPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef AlphaBeta<PieceEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> searcher_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  searcher_t searcher(gs.state(), checker, table_ptr.get(), *recorder_ptr);  
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */

osl::game_playing::
PairAlphaBetaPlayer::PairAlphaBetaPlayer()
{
}

osl::game_playing::
PairAlphaBetaPlayer::~PairAlphaBetaPlayer()
{
}


const osl::Move osl::game_playing::
PairAlphaBetaPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef AlphaBeta<eval::PiecePairPieceEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> searcher_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  searcher_t searcher(gs.state(), checker, 
		      table_ptr.get(), *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */
osl::game_playing::
ProgressAlphaBetaPlayer::ProgressAlphaBetaPlayer()
{
}

osl::game_playing::
ProgressAlphaBetaPlayer::~ProgressAlphaBetaPlayer()
{
}


const osl::Move osl::game_playing::
ProgressAlphaBetaPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef AlphaBeta<eval::ProgressEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> searcher_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  searcher_t searcher(gs.state(), checker, table_ptr.get(), *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */
osl::game_playing::
EachPlayerProgressAlphaBetaPlayer::EachPlayerProgressAlphaBetaPlayer()
{
}

osl::game_playing::
EachPlayerProgressAlphaBetaPlayer::~EachPlayerProgressAlphaBetaPlayer()
{
}


const osl::Move osl::game_playing::
EachPlayerProgressAlphaBetaPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef AlphaBeta<eval::EachPlayerProgressEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> searcher_t;

  setUpTable(gs, 0);

  DualCheckmateSearcher<> checker(total_checkmate_limit);
  searcher_t searcher(gs.state(), checker, table_ptr.get(), *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
