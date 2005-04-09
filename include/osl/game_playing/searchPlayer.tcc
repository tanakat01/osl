/* searchPlayer.tcc
 */
#ifndef GAMEPLAYING_SEARCHPLAYER_TCC
#define GAMEPLAYING_SEARCHPLAYER_TCC
#include "osl/category/bigramPosition.h"
#include "osl/game_playing/mtdfPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/container/moveStack.h"
#include "osl/misc/realTime.h"
#include "osl/ntesuki/dfpnNtesuki.h"
#include "osl/state/hashEffectState.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"

#include <boost/scoped_ptr.hpp>

#define USE_NTESUKI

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
  NumEffectState nstate = state.state();
  const Player P = nstate.getTurn();
  const HashKey key = osl::HashKey::calcHash(nstate);;
#if 0
  boost::scoped_ptr<osl::ntesuki::NtesukiAttackMoveGenerator> gam(new osl::ntesuki::GetAttackMoves());
  boost::scoped_ptr<osl::ntesuki::NtesukiDefenseMoveGenerator> gdm(new osl::ntesuki::GetDefenseMoves());
#else
  boost::scoped_ptr<osl::ntesuki::NtesukiAttackMoveGenerator> gam(new osl::ntesuki::GetAllAttackMoves());
  boost::scoped_ptr<osl::ntesuki::NtesukiDefenseMoveGenerator> gdm(new osl::ntesuki::NtesukiDefenseMoveGenerator());
#endif
  osl::ntesuki::NtesukiSearcher
    nsearcher(nstate, gam.get(), gdm.get(), 10000u, true, 2);
  try
  {
    int ntesukiNum = nsearcher.searchSlow(P, 1000000);
    if (-1 != ntesukiNum)
    {
      std::cout << ntesukiNum
		<< "(" << nsearcher.getNodeCount () << ", "
		<< nsearcher.getTable().size () << ")\t";
      const osl::ntesuki::PdNtesukiTable& ntable = nsearcher.getTable();
      const osl::ntesuki::PdNtesukiRecord *record = ntable.find(key, Position::STAND());
      return record->getBestMove();
    }
  }
  catch (ntesuki::TableFull tf)
  {
  }
  catch (ntesuki::ReadNodeLimit rnl)
  {
  }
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
  return best_move;
}

#endif /* GAMEPLAYING_SEARCHPLAYER_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
