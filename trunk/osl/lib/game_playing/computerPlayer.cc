/* computerPlayer.cc
 */
#include "osl/game_playing/computerPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/record/openingBook.h"
#include "osl/search/mtdf.h"
#include "osl/search/mtdf.tcc"
#include "osl/search/nullWindowSearch.tcc"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/utility/legalMoves.h"
#include "osl/compositEvalHashEffectState.h"
#include "osl/category/standardMoveGenerator.h"
#include "osl/real_time.h"

osl::game_playing::
ComputerPlayer::~ComputerPlayer()
{
}
/* ------------------------------------------------------------------------- */

osl::game_playing::
RandomPlayer::~RandomPlayer()
{
}

void osl::game_playing::
RandomPlayer::pushMove(Move)
{
}
void osl::game_playing::
RandomPlayer::popMove()
{
}
const osl::Move osl::game_playing::
RandomPlayer::selectBestMove(const GameState& state)
{
  MoveVector moves;
  utility::LegalMoves::generate(state.state(), moves);
  if (moves.empty())
    return Move::PASS();
  return moves[random() % moves.size()];
}

/* ------------------------------------------------------------------------- */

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

const osl::Move osl::game_playing::
MtdfPlayer::selectBestMove(const GameState& gs)
{
  SimpleHashTable table(table_size,-5);
  CountRecorder recorder;

  // TODO: 他の型は後で
  typedef MTDF<CompositEvalHashEffectState,StandardMoveGenerator,
    SimpleHashTable,CountRecorder,RealizationProbability> MtdfPairCount;
  typedef MtdfPairCount mtdf_t;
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

osl::game_playing::
ComputerPlayerWithBook::
ComputerPlayerWithBook(record::opening::OpeningBookTracer* b,
		       ComputerPlayer* s)
  : book(b), searcher(s)
{
}
osl::game_playing::
ComputerPlayerWithBook::~ComputerPlayerWithBook()
{
}

void osl::game_playing::
ComputerPlayerWithBook::pushMove(Move m)
{
  book->update(m);
  searcher->pushMove(m);
}
void osl::game_playing::
ComputerPlayerWithBook::popMove()
{
  book->popMove();
  searcher->popMove();
}

const osl::Move osl::game_playing::
ComputerPlayerWithBook::selectBestMove(const GameState& state)
{
  if (! book->isOutOfBook())
  {
    const Move best_move = book->selectMove();
    if ((! best_move.isPass())
	&& state.state().isValidMove(best_move))
      return best_move;
  }
  return searcher->selectBestMove(state);
}


/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
