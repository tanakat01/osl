/* alphaBetaPlayer.cc
 */
#include "osl/game_playing/alphaBetaPlayer.h"
#include "osl/game_playing/searchPlayer.tcc"
#include "osl/search/alphaBeta.h"
#include "osl/search/alphaBeta.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/pieceEval.h"
#include "osl/eval/compositEval.h"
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

  setUpTable(gs, searcher_t::winValue(BLACK), 0, searcher_t::winValue(WHITE));

  DualCheckmateSearcher<HashEffectState> checker;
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

  setUpTable(gs, searcher_t::winValue(BLACK), 0, searcher_t::winValue(WHITE));

  DualCheckmateSearcher<HashEffectState> checker;
  searcher_t searcher(gs.state(), checker, 
		      table_ptr.get(), *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}

/* ------------------------------------------------------------------------- */
osl::game_playing::
CompositAlphaBetaPlayer::CompositAlphaBetaPlayer()
{
}

osl::game_playing::
CompositAlphaBetaPlayer::~CompositAlphaBetaPlayer()
{
}


const osl::Move osl::game_playing::
CompositAlphaBetaPlayer::searchWithSecondsForThisMove(const GameState& gs, int seconds)
{
  typedef AlphaBeta<eval::CompositEval,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> searcher_t;

  setUpTable(gs, searcher_t::winValue(BLACK), 0, searcher_t::winValue(WHITE));

  DualCheckmateSearcher<HashEffectState> checker;
  searcher_t searcher(gs.state(), checker, table_ptr.get(), *recorder_ptr);
  return SearchPlayer::searchWithSecondsForThisMove(gs, searcher, seconds);
}
/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
