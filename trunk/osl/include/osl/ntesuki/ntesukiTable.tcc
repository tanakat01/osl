/* ntesukiTable.tcc
 */
#include "osl/ntesuki/ntesukiTable.h"
#include "osl/ntesuki/ntesukiMoveGenerator.h"
#include "osl/apply_move/doUndoMoveLock.h"
#include <iterator>

using namespace osl;
using namespace osl::ntesuki;

template <class F>
void
osl::ntesuki::NtesukiTable::Table::
forEachRecord()
{
  for (iterator it = begin(); it != end(); ++it)
  {
    for (NtesukiRecord::RecordList::iterator p = it->second.begin();
	 p != it->second.end(); ++p)
    {
      F func;
      NtesukiRecord *r = &(*p);
      func(r);
    }
  }
}

template <class F>
void
osl::ntesuki::NtesukiTable::Table::
forEachRecordFrom(F& func,
		  NumEffectState& state,
		  NtesukiRecord *record)
{
  NtesukiMoveGenerator mg;
  NtesukiMoveList all_moves;
  mg.generateSlow(state.getTurn(), state, all_moves);

  func.enter(record);

  std::vector<NtesukiMove> moves;
  std::copy(all_moves.begin(), all_moves.end(),
	    std::back_insert_iterator<std::vector<NtesukiMove> >(moves));
  typename F::Compare c;
  std::sort(moves.begin(), moves.end(), c);
  for (std::vector<NtesukiMove>::const_iterator it = moves.begin();
       it != moves.end(); ++it)
  {
    const NtesukiMove& m = *it;
    NtesukiRecord *child = find(record->key.newHashWithMove(m.getMove()));
    if (child)
    {
      if (func.withChildMove(m, child))
      {
	if (m.isPass())
	{
	  state.changeTurn();
	  forEachRecordFrom<F>(func, state, child);
	  state.changeTurn();
	}
	else
	{
	  DoUndoMoveLock lock(state, m.getMove());
	  forEachRecordFrom<F>(func, state, child);
	}
      }
    }
    else
    {
      func.noChildMove(m);
    }
  }
  func.exit();
}

template <class F>
void
osl::ntesuki::NtesukiTable::Table::
forEachRecordFromRoot()
{
  if (rootState.get() == NULL)
  {
    throw RootStateNotSet();
  }

  NumEffectState state(*rootState);
  F func(state, *this, root);
  forEachRecordFrom<F>(func, state, root);
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
