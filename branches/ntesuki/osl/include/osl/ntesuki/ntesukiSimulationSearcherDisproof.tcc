/* ntesukiSimulationDisproof.tcc
 */
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/move_classifier/moveAdaptor.h"
#include "osl/move_classifier/check.h"
#include "osl/move_generator/escape.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "enhancements.h"

#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(result.isFinal());\
  ntesuki_assert(table.isConsistent<attacker>(record, state));\
  CATCH_DFPN; \
  return
#else
#define RETURN return
#endif

using namespace osl;
using namespace osl::ntesuki;

template <class Searcher, Player P>
class
NtesukiSimulationSearcher::
AttackHelperDisproof
{
  Searcher* searcher;
  PdNtesukiRecord* record;
  const PdNtesukiRecord* record_orig;
  unsigned int pass_left;
  unsigned short distance;
  const Move last_move;

public:
  AttackHelperDisproof(Searcher* searcher,
		       PdNtesukiRecord* record,
		       const PdNtesukiRecord* record_orig,
		       unsigned int pass_left,
		       unsigned short distance,
		       const Move last_move)
    : searcher(searcher),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      last_move(last_move)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForDisproof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance, last_move);
  }
};
      
template <class Searcher, Player P>
class NtesukiSimulationSearcher::
DefenseHelperDisproof
{
  Searcher* searcher;
  PdNtesukiRecord* record;
  const PdNtesukiRecord* record_orig;
  unsigned int pass_left;
  unsigned short distance;
  const Move last_move;
public:
  DefenseHelperDisproof(Searcher* searcher,
			PdNtesukiRecord* record,
			const PdNtesukiRecord* record_orig,
			unsigned int pass_left,
			unsigned short distance,
			const Move last_move)
    : searcher(searcher),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance),
      last_move(last_move)
  {}

	
  void operator()(Position p)
  {
    (*searcher).template attackForDisproof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance, last_move);
  }
};

/*======================================================================
 * Disproof
 *======================================================================
 */

template <Player P>
void
NtesukiSimulationSearcher::
attackForDisproof(PdNtesukiRecord* record,
		  const PdNtesukiRecord* record_orig,
		  const unsigned int pass_left,
		  unsigned short distance,
		  const Move last_move)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());
  
  ntesuki_assert(record);
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(record_orig);

  const Position defenseKingPosition 
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalid_defense
    = state.hasEffectBy(P, defenseKingPosition);
  if (invalid_defense)
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }

  ntesuki_assert (!record->isVisited());
  PdNtesukiRecord::VisitLock visitLock(record);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* 攻め手の生成
   */
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpNode<P>(state, mg, true, last_move);
    CATCH_DFPN;
    result = record->getValueWithPath<attacker>(pass_left, path);
    if (result.isFinal())
    {
      /* result by fixed depth searcher */
      RETURN;
    }
  }
  NtesukiMoveList& moves = record->moves;
  const NtesukiMoveList& moves_orig = record_orig->movesForSimulation<attacker>(pass_left);

  /* n が少ないときの結果を確定 */
  if (pass_left > 0)
  {
    result = record->getValueWithPath<attacker>(pass_left - 1, path);
    if (!result.isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      attackForDisproof<P>(record, record_orig, pass_left - 1, distance, last_move);
    }

    if (!result.isCheckmateFail())
    {
      RETURN;
    }
    ntesuki_assert(result.isCheckmateFail());
  }

  /* 攻める手の実行
   */
  bool has_loop = false;
  bool disproof_failed = false;
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    NtesukiMove& move = *move_it;
    if (move.isPass()) continue;
    if (move.isCheckmateFail<attacker>(pass_left)) continue;
    if (!move.isCheck() && 0 == pass_left) continue;

    /* DANGEROUS  this time pawn checkmate might be avoidable */
    if (move.isNoPromote()) continue; 

    const NtesukiMove *move_orig = find_move(move, moves_orig);
    if (!move_orig ||
	(move_orig->isCheck() != move.isCheck()))
    {
      disproof_failed = true;
      continue;
    }

    PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, move);

    if(record_child->isVisited())
    {
      //move.setCheckmateFail<attacker>(pass_left);
      has_loop = true;
      continue;
    }

    PathEncoding path_child(path, move.getMove());
    result = record_child->getValueWithPath<attacker>(pass_left, path_child);

    if(result.isUnknown())
    {
      const PdNtesukiRecord *record_child_orig = move_orig->getRecord();

      if (!record_child_orig ||
	  !record_child_orig->getValue<attacker>(pass_left).isCheckmateFail())
      {
	/* a move that used not to be a check became a check, or
	 * might have been a loop
	 */
	result = ProofDisproof::Checkmate();
	RETURN;
      }
      
      AttackHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								record_child,
								record_child_orig,
								pass_left,
								distance + 1,
								move.getMove());
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
      CATCH_DFPN;
      if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
      {
	result = record->getValueWithPath<attacker>(pass_left, path);
	RETURN;
      }
    }

    if (result.isCheckmateSuccess())
    {
      disproof_failed = true;
      continue;
    }
    else if (result == ProofDisproof::LoopDetection())
    {
      has_loop = true;
    }
    
    ntesuki_assert(result.isCheckmateFail());
    move.setCheckmateFail<attacker>(pass_left);
  }

  if (disproof_failed)
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }


  if (has_loop)
  {
    record->setLoopWithPath<attacker>(pass_left, path);
    result = ProofDisproof::LoopDetection();
    TRY_DFPN;
    record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
    CATCH_DFPN;
  }
  else
  {
    result = ProofDisproof::NoCheckmate();
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, true,
				NULL, &state);
    CATCH_DFPN;
  }
  RETURN;
}

template <Player P>
void
NtesukiSimulationSearcher::
defenseForDisproof(PdNtesukiRecord* record,
		   const PdNtesukiRecord* record_orig,
		   const unsigned int pass_left,
		   unsigned short distance,
		   const Move last_move)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  const Position defense_king_position
    = state.template getKingPosition<P>();
#ifndef NDEBUG
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);
#else
# ifdef ITERATIVE_WIDENING
#  ifndef PN_BASED_WIDENING
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);
#  endif
# endif
#endif

  ntesuki_assert(under_attack || (pass_left > 0));

  ntesuki_assert(record);
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(record_orig);
  ntesuki_assert (!record->isVisited());
  PdNtesukiRecord::VisitLock visitLock(record);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

#ifndef NDEBUG
  /* 攻撃側に王手がかかっていないか調べる */
  const Position attackKingPosition 
    = state.template getKingPosition<attacker>();
  const bool invalidAttack
    = state.hasEffectBy(P, attackKingPosition);
  ntesuki_assert(!invalidAttack);
#endif

  /* n が少ないときの結果を確定 */
#ifdef ITERATIVE_WIDENING
#ifndef PN_BASED_WIDENING
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    result = record->getValueWithPath<attacker>(pass_left - 1, path);
    if (!result.isFinal())
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      defenseForDisproof<P>(record, record_orig,
			    pass_left - 1, distance, last_to);
      CATCH_DFPN;
    }
	    
    if (result.isCheckmateSuccess())
    {
      RETURN;
    }
    ntesuki_assert(result.isCheckmateFail());
  }
# endif
#endif

  /* 以前の bestMove を実行
   */
  const NtesukiMove* best_move = record_orig->getBestMove<attacker>(pass_left);
  const PdNtesukiRecord *record_child_orig = best_move->getRecord();
  if (!record_child_orig)
  {
    /* fixed depth searcher 等での disproof */
    result = ProofDisproof::Checkmate();
    RETURN;
  }
  ntesuki_assert(record_child_orig);

  if (!best_move->isPass() &&
      !state.template isAlmostValidMove<false>(best_move->getMove()))
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }
  
  PdNtesukiRecord *record_child = table.allocateWithConstMove(record, distance + 1, *best_move);
  
  if (record_child->isVisited())
  {
    TRY_DFPN;
    result = ProofDisproof::LoopDetection();
    NtesukiMove* move = record->moves.add(*best_move);
    move->setRecord(record_child);
    record->setLoopWithPath<attacker>(pass_left, path);
    record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
    CATCH_DFPN;
    RETURN;
  }
  else if (!record_child_orig->getValue<attacker>(pass_left).isCheckmateFail())
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }

  int pass_left_child = pass_left;
  if (best_move->isPass()) --pass_left_child;
  const PathEncoding path_child(path, best_move->getMove());
  result = record_child->getValueWithPath<attacker>(pass_left_child, path_child);

  if (result.isUnknown())
  {
    DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
							       record_child,
							       record_child_orig,
							       pass_left_child,
							       distance + 1,
							       best_move->getMove());
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
    CATCH_DFPN;
    if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
    {
      result = record->getValueWithPath<attacker>(pass_left, path);
      RETURN;
    }
  }

  if (result == ProofDisproof::LoopDetection())
  {
    TRY_DFPN;
    NtesukiMove* move = record->moves.add(*best_move);
    move->setRecord(record_child);
    record->setLoopWithPath<attacker>(pass_left, path);
    record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
    CATCH_DFPN;
    RETURN;
  }
  else if (result.isCheckmateFail())
  {
    TRY_DFPN;
    NtesukiMove* move = record->moves.add(*best_move);
    move->setRecord(record_child);
    move->setCheckmateFail<attacker>(pass_left);
    record->setResult<attacker>(pass_left, result, move, NULL, true);
    CATCH_DFPN;
    RETURN;
  }
  else
  {
    /* best_move is invalid : some rare casese, including
     * - the original state was invalid(attacker was under check)
     */
    //    ntesuki_assert(record_orig->getValue<attacker>(pass_left)
    //		   == ProofDisproof::AttackBack());
    result = ProofDisproof::Checkmate();
    RETURN;
  }
}

/* Start simulation to disproof, P as Attacker.
 * @return true, if nocheckmate is proven
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromAttackDisproof(PdNtesukiRecord *record,
			const PdNtesukiRecord *record_orig,
			const unsigned int pass_left,
			unsigned short distance,
			const Move last_move)
{
  ++disproof_count;
  const Player attacker = P;
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateFail())
    return false;

  TRY_DFPN;
  attackForDisproof<P>(record, record_orig, pass_left, distance, last_move);
  CATCH_DFPN;
  if (result.isCheckmateFail())
  {
    ++disproof_success_count;
    return true;
  }
  return false;
}

/* Start simulation to disproof, P as Defender.
 * @return true, if nocheckmate is proven
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromDefenseDisproof(PdNtesukiRecord *record,
			 const PdNtesukiRecord *record_orig,
			 const unsigned int pass_left,
			 unsigned short distance,
			 const Move last_move)
{
  ++disproof_count;
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateFail())
    return false;

  TRY_DFPN;
  defenseForDisproof<P>(record, record_orig, pass_left,
			distance, last_move);
  CATCH_DFPN;
  if (result.isCheckmateFail())
  {
    ++disproof_success_count;
    return true;
  }
  return false;
}

#undef RETURN

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
