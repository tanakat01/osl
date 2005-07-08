/* ntesukiSimulationProof.tcc
 */
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/ntesukiExceptions.h"

#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/immediateCheckmate.h"

using namespace osl;
using namespace osl::ntesuki;

#ifndef RETURN
#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(result.isCheckmateSuccess() ==\
   record->getValue<attacker>(pass_left).isCheckmateSuccess());\
  ntesuki_assert(table.isConsistent<attacker>(key, state));\
  if (record->getValue<attacker>(pass_left).proof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getValue<attacker>(pass_left).disproof() == 0)\
    ntesuki_assert(record->getValue<attacker>(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
  CATCH_DFPN; \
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
  HashKey key;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  AttackHelperProof(Searcher* searcher,
		    HashKey key,
		    PdNtesukiRecord* record,
		    const PdNtesukiRecord* record_orig,
		    unsigned int pass_left,
		    unsigned short distance)
    : searcher(searcher), key(key),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForProof<PlayerTraits<P>::opponent>
      (key, record, record_orig, pass_left, distance, p);
  }
};
      
template <class Searcher, Player P>
class NtesukiSimulationSearcher::
DefenseHelperProof
{
  Searcher* searcher;
  HashKey key;
  PdNtesukiRecord *record;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  DefenseHelperProof(Searcher* searcher,
		     HashKey key,
		     PdNtesukiRecord* record,
		     const PdNtesukiRecord* record_orig,
		     unsigned int pass_left,
		     unsigned short distance)
    : searcher(searcher), key(key),
      record(record), record_orig(record_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template attackForProof<PlayerTraits<P>::opponent>
      (key, record, record_orig, pass_left, distance);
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
isSafeMove(const NtesukiMove& move,
	   bool under_attack,
	   PdNtesukiRecord* record,
	   int pass_left)
{
  if (!state.template isValidMove(move.getMove(), false)) return false;
#if 0
  if (under_attack)
  {
    if (record->needMoveGeneration<P>())
    {
      TRY_DFPN;
      record->setUpAttackNode<P>(state, gam, pass_left);
      CATCH_DFPN;
    }
    NtesukiMoveList& moves = record->moves<P>();
    return find_move(move, moves);
  }
#endif
  const Move m = move.getMove();
  if (m.isDrop()) return true;
  return move_classifier::SafeMove<P>::isMember(state, m.ptype(), m.from(), m.to());
}

template <Player P>
void
NtesukiSimulationSearcher::
attackForProof(const HashKey& key,
	       PdNtesukiRecord* record,
	       const PdNtesukiRecord* record_orig,
	       const unsigned int pass_left,
	       unsigned short distance)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  ntesuki_assert(record);
  ntesuki_assert(!record->getValue<attacker>(pass_left).isCheckmateSuccess());
  ntesuki_assert(record->getBestMove<attacker>(pass_left) == NULL);

  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());
  ntesuki_assert(record_orig->getBestMove<attacker>(pass_left));

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    RETURN;
  }
  if (record->needMoveGeneration<attacker>())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, gam, pass_left, false);
    CATCH_DFPN;
    if (record->getValue<attacker>(pass_left).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
  }

  /* Simulation 元が immediate checkmate ならこの先は simulate できない */
  const NtesukiMove* best_move = record_orig->getBestMove<attacker>(pass_left);
  if (best_move->isImmediateCheckmate())
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  PdNtesukiRecord::VisitLock visitLock(record);
  /* n が少ないときの結果を参照 */
  if ((pass_left > 0) && 
      record_orig->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    if (record->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record->getValue<attacker>(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);

      TRY_DFPN;
      attackForProof<P>(key, record, record_orig, pass_left - 1, distance);
      CATCH_DFPN;
    }

    if (result.isCheckmateSuccess())
    {
      record->setResult<attacker>(pass_left, result,
				  record->getBestMove<attacker>(pass_left - 1),
				  record->getDominator<attacker>(pass_left - 1), true);
    }
    else
    {
      ntesuki_assert(result.isCheckmateFail());
    }
    RETURN;
  }

  /* 現在王手になっているかどうか */
  const Position kingPosition 
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);

  /* invalid move となってしまった */
  if (!isSafeMove<P>(*best_move, under_attack, record, pass_left))
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }
  else if(0 == pass_left &&
	  !move_classifier::PlayerMoveAdaptor<move_classifier::Check>::
	  isMember(state, best_move->getMove()))
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /*
   * 以前の bestMove を実行
   */
  const HashKey key_child =
    key.newHashWithMove(best_move->getMove());
  PdNtesukiRecord *record_child = table.allocate(key_child, distance + 1);
  const PdNtesukiRecord* record_child_orig = best_move->getRecord();
  ntesuki_assert(record_child_orig);

  if (record_child->getValue<attacker>(pass_left).isFinal())
  {
    result = record_child->getValue<attacker>(pass_left);
  }
  else
  {
    AttackHelperProof<NtesukiSimulationSearcher, P> helper(this,
							   key_child,
							   record_child,
							   record_child_orig,
							   pass_left,
							   distance + 1);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move->getMove(), helper);
    CATCH_DFPN;
  }

  if (0 == pass_left &&
      result.isPawnDropFoul(best_move->getMove()))
  {
    result = ProofDisproof::PawnCheckmate();
  }
  else if (result.isCheckmateSuccess())
  {
    result = ProofDisproof::Checkmate();
    NtesukiMove& move = record->moves<attacker>().addMove(*best_move);
    move.setRecord(record_child);
    move.setCheckmateSuccess<attacker>(pass_left);
    record->setResult<attacker>(pass_left, result, &move, NULL, true);
  }
  else
  {
    ntesuki_assert(result.isCheckmateFail());
  }
  RETURN;
}

template <Player P>
void NtesukiSimulationSearcher::
defenseForProof(const HashKey& key,
		PdNtesukiRecord* record,
		const PdNtesukiRecord* record_orig,
		const unsigned int pass_left,
		unsigned short distance,
		Position last_to)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  ntesuki_assert(record);
  ntesuki_assert(record_orig);

  /* 元のシナリオが間違っている */
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());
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
    NtesukiMove& move = record->moves<attacker>().addMove(NtesukiMove::ATTACK_BACK());
    move.setRecord(record);
    move.setCheckmateFail<attacker>(pass_left);
    record->setResult<attacker>(pass_left, result, &move, NULL, true);
  }

  /* 現在王手になっているかどうか */
  const Position kingPosition 
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);
  ntesuki_assert (under_attack || (pass_left > 0));

  //n が少ないときの結果を参照
  if (pass_left > 0 &&
      record_orig->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    if (record->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record->getValue<attacker>(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      defenseForProof<P>(key, record, record_orig,
			 pass_left - 1, distance, last_to);
    }

    if (result.isCheckmateSuccess())
    {
      record->setResult<attacker>(pass_left, result, NULL,
				  record->getDominator<attacker>(pass_left - 1), true);
    }
    else
    {
      ntesuki_assert(result.isCheckmateFail());
    }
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
    record->setUpDefenseNode<P>(state, gdm, under_attack, last_to);
    if (record->moves<attacker>().empty())
    {
      result = ProofDisproof::NoEscape();
      TRY_DFPN;
      record->setResult<attacker>(pass_left, result, NULL, NULL, false);
      CATCH_DFPN;
      RETURN;
    }
  }

  NtesukiMoveList& moves = record->moves<attacker>();
  const NtesukiMoveList& moves_orig = record_orig->movesForSimulation<attacker>(pass_left);

  result = ProofDisproof::Checkmate();
  for (NtesukiMoveList::iterator move_it = moves.begin();
       move_it != moves.end(); move_it++)
  {
    NtesukiMove& move = *move_it;
    if (move.isCheckmateSuccess<attacker>(pass_left)) continue;

    const NtesukiMove *move_orig = find_move(move, moves_orig);
    if (!move_orig ||
	move_orig->isCheck() != move.isCheck())
    {
      result = ProofDisproof::NoCheckmate();
      RETURN;
    }

    const HashKey key_child = move.isAttackBack() ?
      key : key.newHashWithMove(move.getMove());
    PdNtesukiRecord *record_child = move.getRecord();
    if (!record_child)
    {
      if (move.isAttackBack())
      {
	record_child = record;
      }
      else
      {
	record_child = table.allocate(key_child, distance + 1);
      }
      move.setRecord(record_child);
    }

    if(record_child->isVisited())
    {
      result = ProofDisproof::LoopDetection();
      record->setResult<attacker>(pass_left, result, &move, NULL, true);
      RETURN;
    }

    const PdNtesukiRecord* record_child_orig = move_orig->getRecord();
    ntesuki_assert(record_child_orig);
    /* 通常の手を調べる */
    if (move.isNormal())
    {
      if (record_child->getValue<attacker>(pass_left).isFinal())
      {
	result = record_child->getValue<attacker>(pass_left);
      }
      else
      {
	DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
								key_child,
								record_child,
								record_child_orig,
								pass_left,
								distance + 1);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
	CATCH_DFPN;
      }

      if (result.isCheckmateFail())
      {
	RETURN;
      }
      ntesuki_assert(result.isCheckmateSuccess());
    }
    /* パスを調べる */
    else if (move.isPass())
    {
      ntesuki_assert(!under_attack);
      ntesuki_assert (pass_left > 0);

      if (record_child->getValue<attacker>(pass_left - 1).isFinal())
      {
	result = record_child->getValue<attacker>(pass_left - 1);
      }
      else
      {
	DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
								key_child,
								record_child,
								record_child_orig,
								pass_left - 1,
								distance + 1);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, move.getMove(), helper);
	CATCH_DFPN;
      }
      
      if (result.isCheckmateFail())
      {
	RETURN;
      }
      ntesuki_assert(result.isCheckmateSuccess());
    }//pass
    /* 反撃の手を調べる */
    else if (move.isAttackBack())
    {
      ntesuki_assert(!under_attack);
      ntesuki_assert(pass_left > 0);

      if (record_child->getValue<defender>(pass_left - 1).isFinal())
      {
	result = record_child->getValue<defender>(pass_left - 1);
      }
      else
      {
	TRY_DFPN;
	PdNtesukiRecord::UnVisitLock unVisitLock(record);
	attackForDisproof<P>(key, record_child, record_child_orig, pass_left - 1, distance);
	CATCH_DFPN;
      }

      if (result.isCheckmateSuccess())
      {
	//attack back success
	result = ProofDisproof::AttackBack();
	RETURN;
      }
      else
      {
	//the attack back has failed
	result = ProofDisproof::Checkmate();
      }
    }//attack back
  }

  ntesuki_assert(result.isCheckmateSuccess());
  record->setResult<attacker>(pass_left, result, NULL, NULL, true);
  RETURN;
}

/* Publice interface
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromAttackProof(const HashKey& key,
		     PdNtesukiRecord* record,
		     const PdNtesukiRecord* record_orig,
		     const unsigned int pass_left,
		     unsigned short distance)
{
  const Player attacker = P;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);

  if (!record_orig->getValue<attacker>(pass_left).isCheckmateSuccess())
  {
    ntesuki_assert(pass_left != 0);
    if (record->getValue<attacker>(pass_left - 1).isFinal())
    {
      return record->getValue<attacker>(pass_left - 1).isCheckmateSuccess();
    }
    return startFromAttackProof<P>(key, record, record_orig, pass_left - 1, distance);
  }
  ++proof_count;

  attackForProof<P>(key, record, record_orig, pass_left, distance);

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
startFromDefenseProof(const HashKey& key,
		      PdNtesukiRecord* record,
		      const PdNtesukiRecord* record_orig,
		      const unsigned int pass_left,
		      unsigned short distance,
		      const Position& last_to)
{
  ++proof_count;
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateSuccess())
    return false;

  defenseForProof<P>(key, record, record_orig, pass_left, distance, last_to);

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
