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

#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(result.isFinal());\
  ntesuki_assert(table.isConsistent<attacker>(record, state));\
  if (record->getValue<attacker>(pass_left).proof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValue<attacker>(pass_left).disproof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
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

public:
  AttackHelperDisproof(Searcher* searcher,
		       PdNtesukiRecord* record,
		       const PdNtesukiRecord* record_orig,
		       unsigned int pass_left,
		       unsigned short distance)
    : searcher(searcher),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForDisproof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance, p);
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

public:
  DefenseHelperDisproof(Searcher* searcher,
			PdNtesukiRecord* record,
			const PdNtesukiRecord* record_orig,
			unsigned int pass_left,
			unsigned short distance)
    : searcher(searcher),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance)
  {}

	
  void operator()(Position p)
  {
    (*searcher).template attackForDisproof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance);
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
		  unsigned short distance)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());
  
  ntesuki_assert(record);
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateFail());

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
    record->setUpAttackNode<P>(state, gam);
    CATCH_DFPN;
    if (record->getValue<attacker>(pass_left).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
  }
  NtesukiMoveList moves = record->moves<attacker>();
  NtesukiMoveList moves_orig = record_orig->movesForSimulation<attacker>(pass_left);

  /* n が少ないときの結果を確定 */
  if (pass_left > 0)
  {
    if (record->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record->getValue<attacker>(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      attackForDisproof<P>(record, record_orig, pass_left - 1, distance);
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
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    NtesukiMove& move = *move_it;
    if (move.isCheckmateFail<attacker>(pass_left)) continue;
    if (!move.isCheck() && 0 == pass_left) continue;

    /* DANGEROUS  this time pawn checkmate might be avoidable */
    if (move.isNoPromote()) continue; 

    const NtesukiMove *move_orig = find_move(move, moves_orig);
    if (!move_orig ||
	(move_orig->isCheck() != move.isCheck()))
    {
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, move);

    if(record_child->isVisited())
    {
      move.setCheckmateFail<attacker>(pass_left);
      
      has_loop = true;
      continue;/* we don't have to search this node */
    }

    result = ProofDisproof();
    ntesuki_assert(!result.isFinal());

    if(record_child->getValue<attacker>(pass_left).isFinal())
    {
      result = record_child->getValue<attacker>(pass_left);
    }
    else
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
								distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
      CATCH_DFPN;
      if (record->getValue<attacker>(pass_left).isFinal())
      {
	result = record->getValue<attacker>(pass_left);
	RETURN;
      }
    }

    if (result.isCheckmateSuccess())
    {
      RETURN;
    }
    ntesuki_assert(result.isCheckmateFail());
    move.setCheckmateFail<attacker>(pass_left);
  }  
  result = has_loop ?
    ProofDisproof::LoopDetection() : ProofDisproof::NoCheckmate();
  record->setResult<attacker>(pass_left, result, NULL, NULL, true);
  RETURN;
}

template <Player P>
void
NtesukiSimulationSearcher::
defenseForDisproof(PdNtesukiRecord* record,
		   const PdNtesukiRecord* record_orig,
		   const unsigned int pass_left,
		   unsigned short distance,
		   Position last_to)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  const Position defense_king_position
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);
  ntesuki_assert(under_attack || (pass_left > 0));

  ntesuki_assert(record);
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateFail());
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
  if (pass_left > 1 ||
      (pass_left == 1 && under_attack))
  {
    if (record->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record->getValue<attacker>(pass_left - 1);
    }
    else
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

  /* 以前の bestMove を実行
   */
  const NtesukiMove* best_move = record_orig->getBestMove<attacker>(pass_left);
  ntesuki_assert (best_move);

  const PdNtesukiRecord *record_child_orig = best_move->getRecord();
  ntesuki_assert(record_child_orig);
  /* 反撃の即詰があるか調べる
   */
  if (best_move->isAttackBack())
  {
    //ntesuki_assert(pass_left > 0);
    ntesuki_assert(record_orig->getValue<attacker>(pass_left)
		   == ProofDisproof::AttackBack());
    //ntesuki_assert(record_child_orig->getValue<defender>(pass_left - 1).
    //		   isCheckmateSuccess());
    ntesuki_assert(record_child_orig->getValue<defender>(pass_left).
		   isCheckmateSuccess());

    PdNtesukiRecord *record_child = record;
    //result = record_child->getValue<defender>(pass_left - 1);
    result = record_child->getValue<defender>(pass_left);

    if (!result.isFinal())
    {
      TRY_DFPN;
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      //attackForProof<P>(record_child, record_child_orig, pass_left - 1, distance);
      startFromAttackProof<P>(record_child, record_child_orig, pass_left, distance);
      CATCH_DFPN;
    }

    if (result.isCheckmateSuccess())
    {
      //attack back success
      ntesuki_assert(record->getValue<attacker>(pass_left) == ProofDisproof::AttackBack());
      result = ProofDisproof::AttackBack();
      RETURN;
    }
    else
    {
      ntesuki_assert(result.isCheckmateFail());
      result = ProofDisproof::Checkmate();
    }
  }//attack back

  /* パス後の攻撃が不成立かどうか調べる
   */
  else if (best_move->isPass())
  {
    ntesuki_assert(pass_left > 0);
    PdNtesukiRecord *record_child = table.allocateWithConstMove(record, distance + 1, *best_move);
      
    if (record_child->isVisited())
    {
      TRY_DFPN;
      result = ProofDisproof::LoopDetection();
      NtesukiMove& move = record->moves<attacker>().add(*best_move);
      move.setRecord(record_child);
      move.setCheckmateFail<attacker>(pass_left);
      record->setResult<attacker>(pass_left, result, &move, NULL, true);
      CATCH_DFPN;
      RETURN;
    }
    else if (!record_child_orig->getValue<attacker>(pass_left - 1).isCheckmateFail())
    {
      ntesuki_assert(record_orig->getValue<attacker>(pass_left)
		     == ProofDisproof::LoopDetection());
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    if (record_child->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record_child->getValue<attacker>(pass_left - 1);
    }
    else
    {
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 record_child,
								 record_child_orig,
								 pass_left - 1,
								 distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      if (record->getValue<attacker>(pass_left).isFinal())
      {
	result = record->getValue<attacker>(pass_left);
	RETURN;
      }
    }
      
    //成功
    if (result.isCheckmateFail())
    {
      TRY_DFPN;
      ntesuki_assert(record_child);
      result = ProofDisproof::NoCheckmate();
      NtesukiMove& move = record->moves<attacker>().add(*best_move);
      move.setRecord(record_child);
      move.setCheckmateFail<attacker>(pass_left);
      record->setResult<attacker>(pass_left, result, &move, NULL, true);
      CATCH_DFPN;
      RETURN;
    }
  }//pass

  /* 通常の受けを調べる
   */
  else if(best_move->isNormal())
  {
    if (!state.template isAlmostValidMove<false>(best_move->getMove()))
    {
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    PdNtesukiRecord *record_child = table.allocateWithConstMove(record, distance + 1, *best_move);

    if (record_child->isVisited())
    {
      TRY_DFPN;
      result = ProofDisproof::LoopDetection();
      NtesukiMove& move = record->moves<attacker>().add(*best_move);
      move.setRecord(record_child);
      move.setCheckmateFail<attacker>(pass_left);
      record->setResult<attacker>(pass_left, result, &move, NULL, true);
      CATCH_DFPN;
      RETURN;
    }
    else if (!record_child_orig->getValue<attacker>(pass_left).isCheckmateFail())
    {
      ntesuki_assert(record_orig->getValue<attacker>(pass_left)
		     == ProofDisproof::LoopDetection());
      
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    if (record_child->getValue<attacker>(pass_left).isFinal())
    {
      result = record_child->getValue<attacker>(pass_left);
    }
    else
    {
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 record_child,
								 record_child_orig,
								 pass_left,
								 distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
      CATCH_DFPN;
      if (record->getValue<attacker>(pass_left).isFinal())
      {
	result = record->getValue<attacker>(pass_left);
	RETURN;
      }
    }

    if (result.isCheckmateFail())
    {
      TRY_DFPN;
      result = ProofDisproof::NoCheckmate();
      NtesukiMove& move = record->moves<attacker>().add(*best_move);
      move.setRecord(record_child);
      move.setCheckmateFail<attacker>(pass_left);
      record->setResult<attacker>(pass_left, result, &move, NULL, true);
      CATCH_DFPN;
      RETURN;
    }
  }
  else
  {
    /* best_move is invalid : some rare casese, including
     * - the original state was invalid(attacker was under check)
     */
    ntesuki_assert(record_orig->getValue<attacker>(pass_left)
		   == ProofDisproof::AttackBack());
    result = ProofDisproof::Checkmate();
    RETURN;
  }
  ntesuki_assert(result.isCheckmateSuccess());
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
			unsigned short distance)
{
  ++disproof_count;
  const Player attacker = P;
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateFail())
    return false;

  TRY_DFPN;
  attackForDisproof<P>(record, record_orig, pass_left, distance);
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
			 const Position& last_to)
{
  ++disproof_count;
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateFail())
    return false;

  TRY_DFPN;
  defenseForDisproof<P>(record, record_orig, pass_left,
			distance, last_to);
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
