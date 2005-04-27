/* searchPlayer.tcc
 */
#ifndef GAMEPLAYING_SEARCHPLAYER_TCC
#define GAMEPLAYING_SEARCHPLAYER_TCC
#include "osl/game_playing/searchPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/category/bigramPosition.h"
#include "osl/container/moveStack.h"
#include "osl/misc/realTime.h"

#ifdef USE_NTESUKI
#  include "osl/ntesuki/dfpnNtesuki.h"
#  include "osl/ntesuki/ntesukiMoveGenerator.h"
#endif

#include <boost/scoped_ptr.hpp>

struct osl::game_playing::SearchPlayer::CheckmateSearcher
  : public osl::checkmate::DualCheckmateSearcher<>
{
  explicit CheckmateSearcher(size_t node_limit) 
    : DualCheckmateSearcher<>(node_limit)
  {
  }
};

struct osl::game_playing::SearchPlayer::SearchResult
{
  HashKey root;
  Move best_move;
};

#ifdef USE_NTESUKI
struct
osl::game_playing::SearchPlayer::NtesukiThread
{

public:
  NtesukiThread(Move& nextMove,
		volatile bool *thread_finished,
		volatile bool *stop_flag,
		NumEffectState state)
    : nextMove(nextMove), thread_finished(thread_finished),
      stop_flag(stop_flag), state(state)
  {
  }

  void operator() () {
    std::cerr << "start ntesuki search\n";
    *thread_finished = false;

    const Player P = state.getTurn();
    const HashKey key = osl::HashKey::calcHash(state);;

    boost::scoped_ptr<osl::ntesuki::NtesukiAttackMoveGenerator>
      gam(new osl::ntesuki::GetAttackMoves());
    boost::scoped_ptr<osl::ntesuki::NtesukiDefenseMoveGenerator>
      gdm(new osl::ntesuki::GetDefenseMoves());

    osl::ntesuki::NtesukiSearcher
      searcher(state, gam.get(), gdm.get(), P, 500000u, stop_flag, true, 2);

    try
    {
      int ntesukiNum = searcher.searchSlow(P, 10000000);
      if (-1 != ntesukiNum)
      {
	const osl::ntesuki::PdNtesukiTable& table
	  = searcher.getTable();
	const osl::ntesuki::PdNtesukiRecord *record
	  = table.find(key, Position::STAND());
	nextMove = record->getBestMove(ntesukiNum);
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
private:
  Move& nextMove;
  volatile bool *thread_finished;
  volatile bool *stop_flag;
  NumEffectState state;
};
#endif

template <class Searcher>
const osl::Move osl::game_playing::
SearchPlayer::searchWithSecondsForThisMove(const GameState& state, Searcher& searcher, 
					   int seconds_for_this_move)
{
  typedef typename Searcher::eval_t eval_t;
  if (! eval_t::initialized())
    throw std::runtime_error("evaluation function not initialized");
  
  const MoveStack& history = state.moveHistory();

#ifdef USE_NTESUKI
  volatile bool thread_finished;
  volatile bool stop_ntesuki;
  Move nextMove = Move::INVALID();

  NtesukiThread thread(nextMove, &thread_finished,
		       &stop_ntesuki, state.state());
  boost::thread ntesukiThread(thread);
  std::cerr << "start normal search\n";
#endif
  category::BigramHistory::setupTable(state.getInitialState(),
				      state.state(), history);
  searcher.setHistory(history);
#ifdef GLOBAL_BIGRAMKILLERMOVE
  searcher.setBigramKillerMove(*bigram_ptr);
#endif
  int deepening_step_for_this_move = deepening_step;
  if (seconds_for_this_move < 10)
    deepening_step_for_this_move = std::min(100, deepening_step);
  stop_flag = searcher.alarmSwitch();
  const Move best_move = 
    searcher.computeBestMoveIteratively(limit, deepening_step_for_this_move,
					initial_limit,
					node_limit,
					misc::RealTime(seconds_for_this_move));
  stop_flag = AlarmSwitch(0);
#ifdef GLOBAL_BIGRAMKILLERMOVE
  *bigram_ptr = searcher.bigramKillerMove();
#endif
  search_result_ptr->root = state.state().getHash();
  search_result_ptr->best_move = best_move;
#ifdef USE_NTESUKI
  if (nextMove.isNormal())
  {
    std::cerr << "move chosen by ntesuki\n";
    return nextMove;
  }

  if (!thread_finished)
  {
    stop_ntesuki = true;
    ntesukiThread.join();
    std::cerr << "ntesuki_forced_finish\t" << thread_finished << "\n";
  }
  else
  {
    std::cerr << "ntesuki_finished\t\t" << thread_finished << "\n";
  }


#endif
  return best_move;
}

template <class Searcher>
bool osl::game_playing::
SearchPlayer::isReasonableMove(Searcher& searcher, Move move, int pawn_sacrifice)
{
  return searcher.isReasonableMove(move, pawn_sacrifice);
}

#endif /* GAMEPLAYING_SEARCHPLAYER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
