/* defenseSimulation.h
 */
#ifndef _DEFENSE_SIMULATION_TCC
#define _DEFENSE_SIMULATION_TCC

#include "osl/checkmate/defenseSimulation.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/apply_move/applyMoveWithPath.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif

namespace osl
{
  namespace checkmate
  {
    template <class Disprover, Player P>
    struct CallDisprover
    {
      typedef typename Disprover::state_t state_t;
      bool *result;
      Disprover *prover;
      state_t *state;
      DisproofOracleDefense<P> oracle;
      const PathEncoding& path;
      Move lastMove;
      CallDisprover(bool *r, Disprover *p, state_t *s, 
		    DisproofOracleDefense<P> o, const PathEncoding& pa,
		    Move last)
	: result(r), prover(p), state(s), oracle(o), path(pa), lastMove(last)
      {
      }
      void operator()(Position)
      {
	Move escapeMove; // 本当は不要 interface 増やす?
	*result = (*prover).template proofEscape<P>
	  (*state, path, oracle, escapeMove, lastMove);
      }
    };
  } // namespace checkmate
} // namespace osl

template<osl::Player P>
template<typename State,class Table>
inline
bool osl::checkmate::DefenseSimulation<P>::
disproof(State& state, PathEncoding& path, Table& table, 
	 const CheckMove& target, CheckHashRecord *guide, size_t& node_count)
{
  check_assert(target.record);
  check_assert(state.getTurn() == P);
  DisproofOracleDefense<P> oracle(guide);
  check_assert(oracle.isValid());
  typedef OracleDisprover<State,Table> disprover_t;
  disprover_t disprover(table);
  bool result;
  CallDisprover<disprover_t,P> 
    helper(&result, &disprover, &state, oracle, path, target.move);
  ApplyMoveWithPath<P>::doUndoMove
    (state, path, target.move, helper);
  node_count += disprover.nodeCount();
  return result;
}

template<osl::Player P>
template<class State, class Table>
bool osl::checkmate::DefenseSimulation<P>::
disproofNoPromote(State& state, PathEncoding& path, 
		  CheckHashRecord *record, Table& table, 
		  CheckMove& target, const CheckMove& guide,
		  size_t& node_count)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio disproven("defense disproof:nopromote");
#endif
  check_assert(guide.move.noPromote() == target.move);
  const bool result = disproof(state, path, table, target, guide.record,
			       node_count);
  if (result)
  {
    if (target.record->proofDisproof().isCheckmateFail())
      record->addToSolvedInAttack(target, target.record->proofDisproof());
    else
      check_assert(target.findLoop(path, table.getTwinTable()));
  }
#ifdef CHECKMATE_DEBUG
  disproven.add(result);
#endif
  return result;
}

template<osl::Player P>
template<typename State,class Table>
void osl::checkmate::DefenseSimulation<P>::
disproofDropSibling(State& state, PathEncoding& path, CheckHashRecord *record, 
		    Table& table, const CheckMove& guide, size_t& node_count)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio disproven("defense disproof:drop sibling");
#endif
  check_assert(guide.move.isDrop());
  const Ptype ptype = guide.move.ptype();
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    if (! record->filter.isTarget(p->flags))
      continue;
    if (! p->move.isDrop())
      continue;
    if (p->move.ptype() == ptype)
    {
      if (! p->record)
      {
	CheckTableUtil::allocateNext
	  (p->move, p->record, table, state.getHash(), path, record);
      }
      const bool result =
	disproof(state, path, table, *p, guide.record, node_count);
      if (result)
      {
	if (p->record->proofDisproof().isCheckmateFail())
	  record->addToSolvedInAttack(*p, p->record->proofDisproof());
	else
	  check_assert(p->findLoop(path, table.getTwinTable()));
      }
#ifdef CHECKMATE_DEBUG
      disproven.add(result);
#endif
    }
  }
}


#endif /* _DEFENSE_SIMULATION_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
