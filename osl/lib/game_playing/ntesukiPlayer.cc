#include "osl/game_playing/ntesukiPlayer.h"
#include "osl/game_playing/gameState.h"
#include "osl/ntesuki/ntesukiSearcher.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/misc/perfmon.h"

const osl::game_playing::MoveWithComment
osl::game_playing::NtesukiPlayer::
searchWithSecondsForThisMove(const GameState& gstate,
			     int seconds)
{
  volatile int stop_ntesuki;
  std::cerr << "thinking for " << seconds << "\n";

  NumEffectState state(gstate.state());

  misc::AlarmSwitch ntesuki_alarm(&stop_ntesuki);
  Move next_move = Move::INVALID();

  if (!misc::Alarm::set(25, ntesuki_alarm))
  {
    std::cerr << "cannot set alarm\n";
  }
  else
  {
    misc::MeasureTimeLock ntesuki_time(std::cerr, "ntesuki");

    const Player P = state.getTurn();
    const HashKey key = osl::HashKey::calcHash(state);;

    boost::scoped_ptr<osl::ntesuki::NtesukiMoveGenerator>
      nmg(new osl::ntesuki::NtesukiMoveGenerator());

    osl::ntesuki::NtesukiSearcher
      searcher(state, nmg.get(), 500000u, &stop_ntesuki,
	       true, 2,
	       osl::ntesuki::PdNtesukiRecord::pn_iw,
	       osl::ntesuki::PdNtesukiRecord::pn_ps,
	       osl::ntesuki::PdNtesukiRecord::delay_is, 2);

    try
    {
      int ntesuki_num = searcher.searchSlow(P, 10000000);

      if (ntesuki_num >= 0)
      {
	const osl::ntesuki::PdNtesukiTable& table
	  = searcher.getTable();
	const osl::ntesuki::PdNtesukiRecord *record
	  = table.find(key);
	next_move = record->getBestMoveSlow(P, ntesuki_num)->getMove();
	std::cerr << "NTESUKI_MOVE\t" << next_move << "\n";
	return MoveWithComment(next_move, ntesuki_num);
      }
    }
    catch (std::runtime_error& e)
    {
      std::cerr << "ntesuki error: " << e.what() << "\n";
    }  
  }
  Alarm::reset(ntesuki_alarm);

  {
    misc::MeasureTimeLock ntesuki_time(std::cerr, "mtdf");
    MoveWithComment ret = ProgressMtdfPlayer::
      searchWithSecondsForThisMove(gstate, seconds);
    std::cerr << ret.move << "\n";
    return ret;
  }
}

const osl::game_playing::MoveWithComment
osl::game_playing::NonNtesukiPlayer::
searchWithSecondsForThisMove(const GameState& gstate,
			     int seconds)
{
  std::cerr << "thinking for " << seconds << "\n";
  {
    misc::MeasureTimeLock ntesuki_time(std::cerr, "mtdf");
    MoveWithComment ret = ProgressMtdfPlayer::
      searchWithSecondsForThisMove(gstate, seconds);
    std::cerr << ret.move << "\n";
    return ret;
  }
}
