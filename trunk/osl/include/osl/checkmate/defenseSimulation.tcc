/* defenseSimulation.h
 */
#ifndef _DEFENSE_SIMULATION_TCC
#define _DEFENSE_SIMULATION_TCC

#include "osl/checkmate/defenseSimulation.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/oracleDisprover.h"
#include "osl/checkmate/checkTableUtil.h"
#include "osl/applyMoveWithPath.h"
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
      void operator()(Position p)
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
	 const CheckMove& target, CheckHashRecord *guide)
{
  check_assert(target.record);
  check_assert(state.getTurn() == P);
  DisproofOracleDefense<P> oracle(guide);
  check_assert(oracle.isValid());
  typedef OracleDisprover<State,Table> disprover_t;
  disprover_t prover(table);
  bool result;
  CallDisprover<disprover_t,P> 
    helper(&result, &prover, &state, oracle, path, target.move);
  ApplyMoveWithPath<P>::doUndoMove
    (state, path, target.move, helper);
  return result;
}

template<osl::Player P>
template<class State, class Table>
bool osl::checkmate::DefenseSimulation<P>::
disproofNoPromote(State& state, PathEncoding& path, 
		  CheckHashRecord *record, Table& table, 
		  CheckMove& target, 
		  const CheckMove& guide)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio disproven("defense disproof:nopromote");
#endif
  check_assert(noPromote(guide.move) == target.move);
  const bool result = disproof(state, path, table, target, guide.record);
  if (result)
  {
    if (isCheckmateFail(target.record->proofDisproof()))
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
		    Table& table, const CheckMove& guide)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio disproven("defense disproof:drop sibling");
#endif
  check_assert(isOffBoard(getFrom(guide.move)));
  const Ptype ptype = getPtype(guide.move);
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    if (! record->filter.isTarget(p->flags))
      continue;
    if (! isOffBoard(getFrom(p->move)))
      continue;
    if (getPtype(p->move) == ptype)
    {
      if (! p->record)
      {
	CheckTableUtil::allocateNext
	  (p->move, p->record, table, state.getHash(), path, record);
      }
      const bool result =
	disproof(state, path, table, *p, guide.record);
      if (result)
      {
	if (isCheckmateFail(p->record->proofDisproof()))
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
