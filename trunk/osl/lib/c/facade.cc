/* facade.c
 */
#include "osl/c/facade.h"
#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/game_playing/alphaBetaPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/search/simpleHashTable.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/record/csaString.h"
#include "osl/record/csa.h"
#include <string>
#include <cstdio>

extern "C" 
int checkmate_attack(const char *state_str, int& limit, char *move)
{
  osl::DualCheckmateSearcher<> checkmate;
  osl::Move checkmate_move;
  osl::NumEffectState state(osl::CsaString(state_str).getInitialState());
  osl::HashKey key(state);
  osl::PathEncoding pe(state.getTurn());
  const bool win = checkmate.isWinningState(limit, state, key, pe,
					    checkmate_move);
  limit = checkmate.totalNodeCount();
  if (win) {
    const std::string checkmate_move_str = 
      osl::record::csa::show(checkmate_move);
    sprintf(move, "%s", checkmate_move_str.c_str());
  }
  return win;
}

extern "C" 
int checkmate_escape(const char *state_str, int limit)
{
  osl::DualCheckmateSearcher<> checkmate;
  osl::Move checkmate_move;
  osl::NumEffectState state(osl::CsaString(state_str).getInitialState());
  osl::HashKey key(state);
  osl::PathEncoding pe(state.getTurn());
  const bool escape = checkmate.isLosingState(limit, state, key, pe);
  return escape;
}
  
extern "C" 
int search(const char *state_str, int seconds, int verbose, char *move)
{
  osl::game_playing::AlphaBeta2OpenMidEndingEvalPlayer player;
  player.setNextIterationCoefficient(1.7);
  player.setVerbose(verbose);
  if (osl::OslConfig::isMemoryLimitEffective()) 
  {
    player.setTableLimit(std::numeric_limits<size_t>::max(), 200);
    player.setTotalCheckmateLimit(std::numeric_limits<size_t>::max());
    player.setNodeLimit(std::numeric_limits<size_t>::max());
  }
  else 
  {
    player.setTableLimit(3000000, 200);
  }
  player.setDepthLimit(2000, 400, 200);

  osl::game_playing::GameState state(osl::CsaString(state_str).getInitialState());
  osl::Move best_move = player.searchWithSecondsForThisMove(state, osl::search::TimeAssigned(osl::MilliSeconds::Interval(seconds*1000))).move;

  const std::string best_move_str = osl::record::csa::show(best_move);
  sprintf(move, "%s", best_move_str.c_str());

  const osl::SimpleHashTable *table = player.table();
  const osl::HashKey key(state.state());

  const osl::SimpleHashRecord *record = table->find(key);
  int value = record ? record->lowerBound() : 0;
  return value;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
