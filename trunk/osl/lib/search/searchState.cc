/* searchState.cc
 */
#include "osl/search/searchState.h"
#include "osl/search/simpleHashRecord.h"
#include "osl/record/csa.h"
#include <iostream>

osl::search::
SearchState::SearchState(const HashEffectState& s, 
			 checkmate_t& checker, MoveStack& moves)
  : state(s), checkmate_searcher(checker), history(moves), 
    path(state.getTurn(), history.size()),
    root_depth(0), root_limit(0), cur_limit(0)
{
}

osl::search::
SearchState::~SearchState()
{
}

void osl::search::
SearchState::setState(const HashEffectState& s, SimpleHashRecord **parent_record)
{
  state = s;
  path = PathEncoding(s.getTurn(), history.size());
  killer_moves.clear();
  repetition_counter.clear();
  repetition_counter.push(s);
  root_depth = root_limit = cur_limit = 0;
  history.clear();
  record_stack.clear();
  if (parent_record)
    record_stack.push(parent_record);
}


bool osl::search::
SearchState::abort(Move best_move) const
{
  std::cerr << state;
  history.dump();
  const SimpleHashRecord *record = record_stack.lastRecord();
  std::cerr << "best move " << record::csa::show(best_move)
	    << "\n";
  std::cerr << "limit " << cur_limit << " " << record << "\n";
  if (record)
  {
    record->dump(std::cerr);
  }
  return false;
}

void osl::search::
SearchState::checkPointSearchAllMoves()
{
  // debug code can be written here
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
