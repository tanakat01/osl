/* ntesukiSimulationProof.tcc
 */
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/oracleProverLight.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/effect_util/effectUtil.h"

using namespace osl;
using namespace osl::ntesuki;

#define USE_LIGHT

#ifndef RETURN
#ifndef NDEBUG
#define RETURN \
  ntesuki_assert(result.isCheckmateSuccess() ==\
   record->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());\
  ntesuki_assert(table.isConsistent<attacker>(record, state));\
  if (record->getValueWithPath<attacker>(pass_left, path).proof() == 0)\
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValueWithPath<attacker>(pass_left, path).disproof() == 0)\
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).proof() > ProofDisproof::PROOF_LIMIT);\
  return
#else
#define RETURN return
#endif
#endif


/* Helper classes
 */
template <class Searcher, Player P>
class
NtesukiSimulationSearcher::
AttackHelperProof
{
  Searcher* searcher;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  unsigned short distance;
  const Move last_move;
public:
  AttackHelperProof(Searcher* searcher,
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
    (*searcher).template defenseForProof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance, last_move);
  }
};
      
template <class Searcher, Player P>
class NtesukiSimulationSearcher::
DefenseHelperProof
{
  Searcher* searcher;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  unsigned short distance;
  const Move last_move;
public:
  DefenseHelperProof(Searcher* searcher,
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
    (*searcher).template attackForProof<PlayerTraits<P>::opponent>
      (record, record_orig, pass_left, distance, last_move);
  }
};

/*======================================================================
 * Proof
 *======================================================================
 */

/**
 * Still cannot see if is safe move
 */
template <Player P>
bool
NtesukiSimulationSearcher::
isSafeMove(const Move move,
	   int pass_left)
{
  if (!state.template isValidMove(move, false)) return false;

  if (move.isDrop()) return true;

  return move_classifier::SafeMove<P>::isMember(state, move.ptype(), move.from(), move.to());
}

template <Player P>
void
NtesukiSimulationSearcher::
attackForProof(PdNtesukiRecord* record,
	       const PdNtesukiRecord* record_orig,
	       const unsigned int pass_left,
	       unsigned short distance,
	       const Move last_move)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  ntesuki_assert(record);
  ntesuki_assert(!record->getValueWithPath<attacker>(pass_left, path).isFinal());
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);

  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());
  ntesuki_assert(record_orig->getBestMove<attacker>(pass_left));

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    RETURN;
  }
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpNode<P>(state, mg, false, last_move);
    CATCH_DFPN;
    if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
    else if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
    {
      result = record->getValueWithPath<attacker>(pass_left, path);
      return;
    }
  }

  /* Simulation 元が immediate checkmate ならこの先は simulate できない */
  const NtesukiMove* best_move_orig = record_orig->getBestMove<attacker>(pass_left);
  if (best_move_orig->isImmediateCheckmate())
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  PdNtesukiRecord::VisitLock visitLock(record);
  /* n が少ないときの結果を参照 */
  if ((pass_left > 0) && 
      record_orig->getValueWithPath<attacker>(pass_left - 1, path)
      .isCheckmateSuccess())
  {
    if (record->getValueWithPath<attacker>(pass_left - 1, path)
	.isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();
      RETURN;
    }
    
    ntesuki_assert(!record->getValueWithPath<attacker>(pass_left - 1, path)
		   .isFinal());
    PdNtesukiRecord::UnVisitLock unVisitLock(record);

    TRY_DFPN;
    attackForProof<P>(record, record_orig, pass_left - 1, distance, last_move);
    CATCH_DFPN;
    RETURN;
  }

  const Move move = adjustMove<P>(best_move_orig->getMove());

  /* invalid move となってしまった */
  if (!move.isValid() ||
      !isSafeMove<P>(move, pass_left))
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  const bool move_is_check = (move_classifier::PlayerMoveAdaptor<move_classifier::Check>::
			      isMember(state, move));
  if (0 == pass_left && !move_is_check)
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }
  if (move_is_check != best_move_orig->isCheck())
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /*
   * 以前の bestMove を実行
   */
  PdNtesukiRecord *record_child = table.allocateWithConstMove(record, distance + 1, move);
  const PdNtesukiRecord* record_child_orig = best_move_orig->getRecord();
  ntesuki_assert(record_child_orig);

  result = record_child->getValueWithPath<attacker>(pass_left, path);
  if (result.isUnknown())
  {
    AttackHelperProof<NtesukiSimulationSearcher, P> helper(this,
							   record_child,
							   record_child_orig,
							   pass_left,
							   distance + 1,
							   move);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
    if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
    {
      result = record->getValueWithPath<attacker>(pass_left, path);
      RETURN;
    }
    CATCH_DFPN;
  }

  if (result.isPawnDropFoul(move))
  {
    result = ProofDisproof::PawnCheckmate();
    RETURN;
  }
  else if (result.isCheckmateSuccess())
  {
    result = ProofDisproof::Checkmate();
    NtesukiMove* best_move = record->moves.add(move);

    TRY_DFPN;
    best_move->setRecord(record_child);
    best_move->setCheckmateSuccess<attacker>(pass_left);
    record->setResult<attacker>(pass_left, result, best_move, NULL, true);
    CATCH_DFPN;
    RETURN;
  }
  else if (result == ProofDisproof::LoopDetection())
  {
    result = ProofDisproof::NoCheckmate();
  }

  ntesuki_assert(result.isCheckmateFail());
  RETURN;
}

template <Player P>
void NtesukiSimulationSearcher::
defenseForProof(PdNtesukiRecord* record,
		const PdNtesukiRecord* record_orig,
		const unsigned int pass_left,
		unsigned short distance,
		const Move last_move)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  ntesuki_assert(record);
  ntesuki_assert(record_orig);

  /* 元のシナリオが間違っている */
  ntesuki_assert(record_orig->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());
  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    RETURN;
  }
  PdNtesukiRecord::VisitLock visitLock(record);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* 攻撃側に王手がかかっていないか調べる */
  const Position attackKingPosition 
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalidAttack
    = state.hasEffectBy(P, attackKingPosition);
  if (invalidAttack)
  {
    result = ProofDisproof::AttackBack();
    RETURN;
  }

  /* n が少ないときの結果を参照 */
  if (pass_left > 0 &&
      record_orig->getValueWithPath<attacker>(pass_left - 1, path)
      .isCheckmateSuccess())
  {
    result = (record->getValueWithPath<attacker>(pass_left - 1, path));
    if(result.isCheckmateFail())
    {
      RETURN;
    }
    ntesuki_assert(!record->getValueWithPath<attacker>(pass_left - 1, path)
		   .isFinal());
    PdNtesukiRecord::UnVisitLock unVisitLock(record);

    TRY_DFPN;
    defenseForProof<P>(record, record_orig, pass_left - 1, distance, last_move);
    CATCH_DFPN;
    RETURN;
  }

  /*
   * 受ける手の実行
   */
  /*
   * 守り側の手を生成する
   *  - 王手がかかっているか調べる(王手がかかっていた場合には逃げる手を生成する)
   *  - そうでないなら，通常の手生成を行う
   */
  if (record->needMoveGeneration<attacker>())
  {
    record->setUpNode<P>(state, mg, true, last_move);
    result = record->getValueWithPath<attacker>(pass_left, path);
    if (result.isFinal())
    {
      return;
    }
    else if (record->moves.empty())
    {
      result = ProofDisproof::NoEscape();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false,
				  NULL, &state);
      CATCH_DFPN;
      RETURN;
    }
  }

  NtesukiMoveList& moves = record->moves;
  const NtesukiMoveList& moves_orig = record_orig->movesForSimulation<attacker>(pass_left);

  result = ProofDisproof::Checkmate();
  bool some_moves_not_generated = false;
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    NtesukiMove& move = *move_it;
    if (move.isCheckmateSuccess<attacker>(pass_left)) continue;

    const NtesukiMove *move_orig = find_move(move, moves_orig);
    if (isscheme != PdNtesukiRecord::normal_is &&
	move.isCheck() && pass_left > 0) continue;
    if (!move_orig ||
	move_orig->isCheck() != move.isCheck())
    {
      some_moves_not_generated = true;
      continue;
    }

    PdNtesukiRecord *record_child = table.allocateWithMove(record, distance + 1, move);

    if(record_child->isVisited())
    {
      result = ProofDisproof::LoopDetection();
      record->setLoopWithPath<attacker>(pass_left, path);
      TRY_DFPN;
      record->setResult<attacker>(pass_left, PdNtesukiResult(1, 1), NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }

    const PdNtesukiRecord* record_child_orig = move_orig->getRecord();
    ntesuki_assert(record_child_orig);

    int pass_left_child = pass_left;
    if (move.isPass()) --pass_left_child;
    const PathEncoding path_child(path, move.getMove());
    result = record_child->getValueWithPath<attacker>(pass_left_child, path_child);
    if (result.isUnknown())
    {
      DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							      record_child,
							      record_child_orig,
							      pass_left_child,
							      distance + 1,
							      move.getMove());
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path,
					     move.getMove(),
					     helper);
      CATCH_DFPN;
      if (record->getValueWithPath<attacker>(pass_left, path).isFinal())
      {
	result = record->getValueWithPath<attacker>(pass_left, path);
	RETURN;
      }
    }

    if (result.isCheckmateFail())
    {
      RETURN;
    }
    ntesuki_assert(result.isCheckmateSuccess());
  }

  ntesuki_assert(result.isCheckmateSuccess());

  if (some_moves_not_generated)
  {
    result = ProofDisproof::NoCheckmate();
  }
  else
  {
    TRY_DFPN;
    record->setResult<attacker>(pass_left, result, NULL, NULL, true, NULL, &state);
    CATCH_DFPN;
  }
  RETURN;
}

/* Public interface
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromAttackProof(PdNtesukiRecord* record,
		     const PdNtesukiRecord* record_orig,
		     const unsigned int pass_left,
		     unsigned short distance,
		     const Move last_move)
{
  assert(P == state.getTurn());

  const Player attacker = P;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);

  ntesuki_assert(record_orig->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());

  if (record->needMoveGeneration<P>())
  {
    record->setUpNode<P>(state, mg, false);
    if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      return true;
    }
    else if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();  
      return false;
    }
  }


  const NtesukiMove *m = (record_orig->getBestMove<attacker>(pass_left));
  if (m->isImmediateCheckmate()) return false;

  ++proof_count;

#ifdef USE_LIGHT
  TRY_DFPN;
  OracleProverLight light(state, mg, path, table);
  if (light.startFromAttack<P>(record, record_orig, pass_left))
  {
    ++proof_success_count;
    ++light_proof_success_count;
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());
    return true;
  }
  else if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateFail())
  {
    result = ProofDisproof::NoCheckmate();  
    return false;
  }
  CATCH_DFPN;
#endif

  TRY_DFPN;
  attackForProof<P>(record, record_orig, pass_left, distance, last_move);
  CATCH_DFPN;

  if (result.isCheckmateSuccess())
  {
    ++proof_success_count;
    return true;
  }
  return false;
}

template <Player P>
bool
NtesukiSimulationSearcher::
startFromDefenseProof(PdNtesukiRecord* record,
		      const PdNtesukiRecord* record_orig,
		      const unsigned int pass_left,
		      unsigned short distance,
		      const Move last_move)
{
  assert(P == state.getTurn());

  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());

  const PdNtesukiRecord *dominator = record_orig->getDominator<attacker>(pass_left);
  if (dominator)
  {
    return startFromDefenseProof<P>(record, dominator,
				    pass_left, distance,
				    last_move);
  }

  if (record->needMoveGeneration<P>())
  {
    record->setUpNode<P>(state, mg, false, last_move);
    if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      return true;
    }
    else if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();  
      return false;
    }
  }

  const NtesukiMove *m = (record_orig->getBestMove<attacker>(pass_left));
  if (m->isImmediateCheckmate()) return false;

  ++proof_count;

#ifdef USE_LIGHT
  OracleProverLight light(state, mg, path, table);
  TRY_DFPN;
  if (light.startFromDefense<P>(record, record_orig, pass_left))
  {
    ++proof_success_count;
    ++light_proof_success_count;
    ntesuki_assert(record->getValueWithPath<attacker>(pass_left, path).isCheckmateSuccess());
    return true;
  }
  else if (record->getValueWithPath<attacker>(pass_left, path).isCheckmateFail())
  {
    result = ProofDisproof::NoCheckmate();  
    return false;
  }
  CATCH_DFPN;
#endif

  TRY_DFPN;
  defenseForProof<P>(record, record_orig, pass_left, distance, last_move);
  CATCH_DFPN;

  if (result.isCheckmateSuccess())
  {
    ++proof_success_count;
    return true;
  }
  return false;
}

#undef RETURN

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
