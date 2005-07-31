/* ntesukiSimulationSearcherProof.tcc
 */
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/checkmate/fixedDepthSearcher.h"
#include "osl/checkmate/fixedDepthSearcher.tcc"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_classifier/safeMove.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/effect_util/effectUtil.h"

using namespace osl;
using namespace osl::ntesuki;

#ifndef RETURN
#ifndef NDEBUG
#define RETURN \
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
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  AttackHelperProof(Searcher* searcher,
		    const PdNtesukiRecord* record_orig,
		    unsigned int pass_left,
		    unsigned short distance)
    : searcher(searcher), record_orig(record_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForProof<PlayerTraits<P>::opponent>
      (record_orig, pass_left, distance, p);
  }
};
      
template <class Searcher, Player P>
class NtesukiSimulationSearcher::
DefenseHelperProof
{
  Searcher* searcher;
  const PdNtesukiRecord *record_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  DefenseHelperProof(Searcher* searcher,
		     const PdNtesukiRecord* record_orig,
		     unsigned int pass_left,
		     unsigned short distance)
    : searcher(searcher), record_orig(record_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template attackForProof<PlayerTraits<P>::opponent>
      (record_orig, pass_left, distance);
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
isSafeMove(const Move& m,
	   int pass_left)
{
  if (!state.template isValidMove(m, false)) return false;
  if (m.isDrop()) return true;
  return move_classifier::SafeMove<P>::isMember(state, m.ptype(), m.from(), m.to());
}

template <Player P>
void
NtesukiSimulationSearcher::
attackForProof(const PdNtesukiRecord* record_orig,
	       const unsigned int pass_left,
	       unsigned short distance)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());
  ntesuki_assert(record_orig->getBestMove<attacker>(pass_left));

  Move check_move;
  FixedDepthSearcher fixed_searcher(state);
  if (!EffectUtil::isKingInCheck(P, state) &&
      fixed_searcher.hasCheckmateMove<P>(2 ,check_move).isCheckmateSuccess())
  {
    /* Immediate Checkmate */
    result = ProofDisproof::Checkmate();  
    RETURN;
  }

  /* Simulation 元が immediate checkmate ならこの先は simulate できない */
  const NtesukiMove* best_move_orig = record_orig->getBestMove<attacker>(pass_left);
  if (best_move_orig->isImmediateCheckmate())
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  /* n が少ないときの結果を参照 */
  if ((pass_left > 0) && 
      record_orig->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    TRY_DFPN;
    attackForProof<P>(record_orig, pass_left - 1, distance);
    CATCH_DFPN;
    RETURN;
  }

  const Move move = adjustMove<P>(best_move_orig->getMove());
  /* invalid move となってしまった */
  if (!isSafeMove<P>(move, pass_left))
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }
  else if(0 == pass_left &&
	  !move_classifier::PlayerMoveAdaptor<move_classifier::Check>::
	  isMember(state, move))
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }
  /*
   * 以前の bestMove を実行
   */
  const PdNtesukiRecord* record_child_orig = best_move_orig->getRecord();
  ntesuki_assert(record_child_orig);

  AttackHelperProof<NtesukiSimulationSearcher, P> helper(this,
							 record_child_orig,
							 pass_left,
							 distance + 1);
  TRY_DFPN;
  ApplyMoveWithPath<P>::doUndoMove(state, path, move, helper);
  CATCH_DFPN;
  if (0 == pass_left &&
      result.isPawnDropFoul(move))
  {
    result = ProofDisproof::PawnCheckmate();
    RETURN;
  }
  else if (result.isCheckmateSuccess())
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }

  ntesuki_assert(result.isCheckmateFail());
  RETURN;
}

template <Player P>
void NtesukiSimulationSearcher::
defenseForProof(const PdNtesukiRecord* record_orig,
		const unsigned int pass_left,
		unsigned short distance,
		Position last_to)
{
  const Player attacker = PlayerTraits<P>::opponent;
  ++node_count;

  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateSuccess());

  /* 攻撃側に王手がかかっていないか調べる */
  if (EffectUtil::isKingInCheck(attacker, state))
  {
    result = ProofDisproof::AttackBack();
    RETURN;
  }

  /* 現在王手になっているかどうか */
  if ((pass_left == 0) &&
      !EffectUtil::isKingInCheck(P, state))
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  //n が少ないときの結果を参照
  if (pass_left > 0 &&
      record_orig->getValue<attacker>(pass_left - 1).isCheckmateSuccess())
  {
    TRY_DFPN;
    defenseForProof<P>(record_orig, pass_left - 1, distance, last_to);
    CATCH_DFPN;
    RETURN;
  }

  /*
   * 受ける手の実行
   */
  NtesukiMoveList moves;
  gdm->generateSlow(P, state, moves, last_to);
  if (!EffectUtil::isKingInCheck(P, state))
  {
    NtesukiMove pass = NtesukiMove(Move::PASS(P));
    moves.push_front(pass);
    NtesukiMove attack_back = NtesukiMove::ATTACK_BACK();
    moves.push_front(attack_back);
  }

  if (moves.empty())
  {
    result = ProofDisproof::NoEscape();
    RETURN;
  }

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

    const PdNtesukiRecord* record_child_orig = move_orig->getRecord();
    ntesuki_assert(record_child_orig);

    /* 通常の手を調べる */
    if (move.isNormal())
    {
      DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							      record_child_orig,
							      pass_left,
							      distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
      CATCH_DFPN;
      if (result.isCheckmateFail())
      {
	RETURN;
      }
      ntesuki_assert(result.isCheckmateSuccess());
    }
    /* パスを調べる */
    else if (move.isPass())
    {
      ntesuki_assert(!EffectUtil::isKingInCheck(P, state));
      ntesuki_assert (pass_left > 0);

      DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							      record_child_orig,
							      pass_left - 1,
							      distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, move.getMove(), helper);
      CATCH_DFPN;
      
      if (result.isCheckmateFail())
      {
	RETURN;
      }
      ntesuki_assert(result.isCheckmateSuccess());
    }//pass
    /* 反撃の手を調べる */
    else if (move.isAttackBack())
    {
      ntesuki_assert(!EffectUtil::isKingInCheck(P, state));
      ntesuki_assert(pass_left > 0);

      PdNtesukiRecord *record = table.allocate(HashKey::calcHash(state), distance + 1);
      TRY_DFPN;
      attackForDisproof<P>(record, record_child_orig, pass_left - 1, distance);
      CATCH_DFPN;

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
  RETURN;
}

/* Publice interface
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromAttackProof(PdNtesukiRecord* record,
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
    return startFromAttackProof<P>(record, record_orig, pass_left - 1, distance);
  }
  ++proof_count;

  attackForProof<P>(record_orig, pass_left, distance);

  if (result.isCheckmateSuccess())
  {
    record->setResult<attacker>(pass_left, result,
				(record_orig->getBestMove<attacker>(pass_left)),
				record_orig, true);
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
		      const Position& last_to)
{
  ++proof_count;
  const Player attacker = PlayerTraits<P>::opponent;
  ntesuki_assert(record);
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateSuccess())
    return false;

  defenseForProof<P>(record_orig, pass_left, distance, last_to);

  if (result.isCheckmateSuccess())
  {
    record->setResult<attacker>(pass_left, result,
				record_orig->getBestMove<attacker>(pass_left),
				record_orig, true);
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
