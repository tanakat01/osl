/* interposeSimulation.h
 */
#ifndef _INTERPOSESIMULATION_TCC
#define _INTERPOSESIMULATION_TCC

#include "osl/checkmate/interposeSimulation.h"
#include "osl/checkmate/checkHashRecord.h"
#include "osl/checkmate/oracleProver.h"
#include "osl/applyMoveWithPath.h"
#ifdef CHECKMATE_DEBUG
#  include "osl/stat/ratio.h"
#endif

namespace osl
{
  namespace checkmate
  {
    template <class Prover, Player P>
    struct CallProver
    {
      typedef typename Prover::state_t state_t;
      bool *result;
      Prover *prover;
      state_t *state;
      ProofOracleAttack<P> oracle;
      const PathEncoding& path;
      CallProver(bool *r, Prover *p, state_t *s, 
		 ProofOracleAttack<P> o, const PathEncoding& pa)
	: result(r), prover(p), state(s), oracle(o), path(pa)
      {
      }
      void operator()(Position p)
      {
	Move checkMove; // 本当は不要 interface 増やす?
	*result = (*prover).template proofWin<P>
	  (*state, path, oracle, checkMove);
      }
    };
  } // namespace checkmate
} // namespace osl

template<osl::Player P>
template<typename State,class Table>
inline
bool osl::checkmate::InterposeSimulation<P>::
proof(State& state, PathEncoding& path, Table& table, 
      const CheckMove& target, const CheckHashRecord *guide)
{
  assert(state.getTurn() == alt(P));
  ProofOracleAttack<P> oracle(guide);
  assert(oracle.isValid());
  typedef OracleProver<State,Table> prover_t;
  prover_t prover(table);
  bool result;
  CallProver<prover_t,P> helper(&result, &prover, &state, oracle, path);
  ApplyMoveWithPath<PlayerTraits<P>::opponent>::doUndoMove
    (state, path, target.move, helper);
  return result;
}

template<osl::Player P>
template<typename State,class Table>
bool osl::checkmate::InterposeSimulation<P>::
proof(State& state, PathEncoding& path,
      const CheckHashRecord *record, Table& table, const CheckMove& move)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio oracleFound("interpose proof:oracle found"), 
    proven("interpose proof:sim success");
#endif
  CheckMoveList::const_iterator p=record->moves.begin();
  for (; p!=record->moves.end(); ++p)
  {
    if (p->flags.isSet(MoveFlags::Solved)
	&& (getTo(p->move) == getTo(move.move)))
      break;
  }
#ifdef CHECKMATE_DEBUG
  oracleFound.add(p != record->moves.end());
#endif    
  if (p == record->moves.end())
    return false;
  
  const bool result = proof(state, path, table, move, p->record);
#ifdef CHECKMATE_DEBUG
  proven.add(result);
#endif
  return result;
}

template<osl::Player P>
template<typename State,class Table>
void osl::checkmate::InterposeSimulation<P>::
proofSibling(State& state, PathEncoding& path, CheckHashRecord *record, 
	     Table& table, const CheckMove& guide)
{
#ifdef CHECKMATE_DEBUG
  static stat::Ratio proven("interpose proof:sibling");
#endif
  const Position to = getTo(guide.move);
  for (CheckMoveList::iterator p=record->moves.begin();
       p!=record->moves.end(); ++p)
  {
    if (! record->filter.isTarget(p->flags))
      continue;
    if (getTo(p->move) == to)
    {
      if (! p->record)
      {
	CheckTableUtil::allocateRecord
	  (p->record, table, state.getHash().newHashWithMove(p->move), 
	   PathEncoding(path, p->move), record);
      }
      const bool result =
	proof(state, path, table, *p, guide.record);
      if (result)
	record->addToSolvedInDefense(*p, p->record->proofDisProof);
#ifdef CHECKMATE_DEBUG
      proven.add(result);
#endif
    }
  }
}


#endif /* _INTERPOSESIMULATION_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
