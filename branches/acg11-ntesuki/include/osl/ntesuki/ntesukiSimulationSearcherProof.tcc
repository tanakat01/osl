/* ntesukiSimulationProof.tcc
 */
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/ntesuki/ntesukiExceptions.h"

#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/immediateCheckmate.h"

using namespace osl;
using namespace osl::ntesuki;

#ifndef RETURN
#ifndef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(getTable<attacker>().isConsistent(key, state));\
  if (record->getPdNtesukiResult(pass_left).proof() == 0)\
    ntesuki_assert(record->getPdNtesukiResult(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getPdNtesukiResult(pass_left).disproof() == 0)\
    ntesuki_assert(record->getPdNtesukiResult(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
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
  HashKey key, key_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  AttackHelperProof(Searcher* searcher,
		    HashKey key,
		    HashKey key_orig,
		    unsigned int pass_left,
		    unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForProof<PlayerTraits<P>::opponent>
      (key, key_orig, pass_left, distance, p);
  }
};
      
template <class Searcher, Player P>
class NtesukiSimulationSearcher::
DefenseHelperProof
{
  Searcher* searcher;
  HashKey key, key_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  DefenseHelperProof(Searcher* searcher,
		     HashKey key,
		     HashKey key_orig,
		     unsigned int pass_left,
		     unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template attackForProof<PlayerTraits<P>::opponent>
      (key, key_orig, pass_left, distance);
  }
};

/*======================================================================
 * Proof
 *======================================================================
 */
template <Player P>
void
NtesukiSimulationSearcher::
attackForProof(const HashKey& key,
	       const HashKey& key_orig,
	       const unsigned int pass_left,
	       unsigned short distance)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  PdNtesukiRecord *record =
    getTable<attacker>().allocate(key, distance);
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());

  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getPdNtesukiResult(pass_left).isCheckmateSuccess());
  /* record_orig->getBestMove(pass_left) != Move::INVALID()
   * might no hold, as we might have been proven for a less ntesuki
   */

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    RETURN;
  }
  ntesuki_assert(!record->getPdNtesukiResult(pass_left).isCheckmateSuccess());

  /* Immediate checkmate まわりのチェック
   */
  Move check_move;
  if (ImmediateCheckmate::hasCheckmateDrop<P>(state, check_move))
  {
    NtesukiMove ntesuki_move(check_move);
    ntesuki_move.setCheck();
    ntesuki_move.setImmediateCheckmate();

    record->moves.push_back(ntesuki_move);

    result = ProofDisproof::Checkmate();
    for (size_t i = 0; i < PdNtesukiRecord::SIZE; ++i)
    {
      record->setBestMove(ntesuki_move, i);
      record->setPdNtesukiResult(i, result);
    }

    RETURN;
  }

  /* Simulation 元が immediate checkmate ならこの先は simulate できない */
  NtesukiMove best_move = record_orig->getBestMove(pass_left);
  if (best_move.isImmediateCheckmate())
  {
    result = ProofDisproof::NoCheckmate();
    RETURN;
  }

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);
  /* n が少ないときの結果を参照 */
  if ((pass_left > 0) && 
      record_orig->getPdNtesukiResult(pass_left - 1).isCheckmateSuccess())
  {
    if (record->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      result = record->getPdNtesukiResult(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);

      TRY_DFPN;
      attackForProof<P>(key, key_orig, pass_left - 1, distance);
      CATCH_DFPN;
    }

    if (result.isCheckmateSuccess())
    {
      record->setPdNtesukiResult(pass_left, result);
    }
    else
    {
      ntesuki_assert(result.isCheckmateFail());
    }
    RETURN;
  }
  ntesuki_assert(record_orig->getBestMove(pass_left) != NtesukiMove::INVALID());

  /* invalid move となってしまった */
  if (!state.template isAlmostValidMove<false>(best_move.getMove()))
  {
    result = ProofDisproof::NoCheckmate();
    if (debug) std::cerr << "\nnow invalid move"
			 << best_move << "\n";
    RETURN;
  }
  else if(0 == pass_left &&
	  !move_classifier::PlayerMoveAdaptor<move_classifier::Check>::
	  isMember(state, best_move.getMove()))
  {
    result = ProofDisproof::NoCheckmate();
    if (debug) std::cerr << "\nnot a check any more"
			 << best_move << "\n";
    RETURN;
  }

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /*
   * 以前の bestMove を実行
   */
  const HashKey key_child =
    key.newHashWithMove(best_move.getMove());
  const HashKey key_child_orig =
    key_orig.newHashWithMove(best_move.getMove());
  PdNtesukiRecord *record_child = getTable<attacker>().find(key_child);

  if (record_child &&
      record_child->getPdNtesukiResult(pass_left).isFinal())
  {
    result = record_child->getPdNtesukiResult(pass_left);
  }
  else
  {
    AttackHelperProof<NtesukiSimulationSearcher, P> helper(this,
							   key_child,
							   key_child_orig,
							   pass_left,
							   distance + 1);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move.getMove(), helper);
    CATCH_DFPN;
#if 1
    if (!record_child)
    {
      record_child = getTable<attacker>().find(key_child);
    }
#endif
  }
  best_move.setRecord(record_child);

  if (0 == pass_left &&
      result.isPawnDropFoul(best_move.getMove()))
  {
    result = ProofDisproof::PawnCheckmate();
  }
  else if (result.isCheckmateSuccess())
  {
    result = ProofDisproof::Checkmate();
    record->setPdNtesukiResult(pass_left, result);
    TRY_DFPN;
    record->setBestMove(best_move, pass_left);
    record->moves.push_back(best_move);
    CATCH_DFPN;
  }
  else
  {
    if (debug) std::cerr << best_move
			 <<"\n";
    /* 少なくとも simulation は失敗した */
    ntesuki_assert(result.isCheckmateFail());
  }
  RETURN;
}

template <Player P>
void NtesukiSimulationSearcher::
defenseForProof(const HashKey& key,
		const HashKey& key_orig,
		const unsigned int pass_left,
		unsigned short distance,
		Position last_to)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  PdNtesukiRecord* record =
    getTable<attacker>().allocate(key, distance);
  PdNtesukiRecord* record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);
  /* 元のシナリオが間違っている */
  if (!record_orig->getPdNtesukiResult(pass_left).isCheckmateSuccess())
  {
    result = ProofDisproof::NoCheckmate();
    if (debug) std::cerr << "\n!!BUG!! original scenario corrupt\n";
    RETURN;
  }

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    RETURN;
  }
  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* 攻撃側に王手がかかっていないか調べる */
  const Position attackKingPosition 
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalidAttack
    = state.hasEffectBy(P, attackKingPosition);

  if (invalidAttack)
  {
    /* Ignored a Check and Attacked
     *  TODO detect before comming to this state
     */
    result =  ProofDisproof::AttackBack();/* as in ntesuki_num = -1 */
    record->setPdNtesukiResult(pass_left, result);
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    RETURN;
  }

  /* 現在王手になっているかどうか */
  const Position kingPosition 
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);
  ntesuki_assert (under_attack || (pass_left > 0));

  //n が少ないときの結果を参照
  if (pass_left > 0 &&
      record_orig->getPdNtesukiResult(pass_left - 1).isCheckmateSuccess())
  {
    if (record->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      result = record->getPdNtesukiResult(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      defenseForProof<P>(key, key_orig,
			 pass_left - 1, distance, last_to);
    }

    if (result.isCheckmateSuccess())
    {
      record->setPdNtesukiResult(pass_left, result);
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
  NtesukiMoveList moves;
  NtesukiMoveList moves_orig;

  if (record->needMoveGeneration())
  {
    record->setUpDefenseNode<P>(state, gdm, under_attack, last_to);
  }

  moves = record->moves;
  moves_orig = record_orig->moves;

  result = ProofDisproof::Checkmate();
  for (size_t i = 0; i < moves.size(); ++i)
  {
    NtesukiMove& move = moves[i];
    /* 通常の手を調べる */
    if (move.isNormal())
    {
      if (!find_move(move, moves_orig))
      {
	result = ProofDisproof::NoCheckmate();
	if (debug) std::cerr << "\nmove " << move << " was not in original state\n";
	RETURN;
      }

      const HashKey key_child =
	key.newHashWithMove(move.getMove());
#if 1
      PdNtesukiRecord *record_child = move.getRecord();
      if (!record_child)
      {
	record_child = getTable<attacker>().find(key_child);
	move.setRecord(record_child);
      }
#else
      const PdNtesukiRecord *record_child =
	getTable<attacker>().find(key_child);
#endif
      if (record_child &&
	  record_child->getPdNtesukiResult(pass_left).isCheckmateSuccess())
	continue;
      
      const HashKey key_child_orig =
	key_orig.newHashWithMove(move.getMove());

      DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							      key_child,
							      key_child_orig,
							      pass_left,
							      distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
      CATCH_DFPN;
#if 1
      if (!record_child)
      {
	record_child = getTable<attacker>().find(key_child);
      }
      move.setRecord(record_child);
#endif
      
      if (result.isCheckmateFail())
      {
	if (debug) std::cerr << move <<"\n";
	RETURN;
      }
    }
    /* パスを調べる */
    else if (move.isPass())
    {
      ntesuki_assert(!under_attack);
      ntesuki_assert (pass_left > 0);

      const HashKey key_child =
	key.newHashWithMove(move.getMove());
      const HashKey key_child_orig =
	key_orig.newHashWithMove(move.getMove());

      PdNtesukiRecord *record_child_orig =
	getTable<attacker>().find(key_child_orig);

      if (!record_child_orig)
      {
	/* Original state was "under attack"
	 * TODO check if the original state was "under attack"
	 */
	result = ProofDisproof::NoCheckmate();
	return;
      }
      
#if 1
      PdNtesukiRecord *record_child = move.getRecord();
      if (!record_child)
      {
	record_child = getTable<attacker>().find(key_child);
	move.setRecord(record_child);
      }
#else
      const PdNtesukiRecord *record_child =
	getTable<attacker>().find(key_child);
#endif
      if (record_child &&
	  record_child->getPdNtesukiResult(pass_left - 1).isFinal())
      {
	result = record_child->getPdNtesukiResult(pass_left - 1);
      }
      else
      {
	DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
								key_child,
								key_child_orig,
								pass_left - 1,
								distance + 1);
	TRY_DFPN;
	ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, move.getMove(), helper);
	CATCH_DFPN;
#if 1
	if (!record_child)
	{
	  record_child = getTable<attacker>().find(key_child);
	}
	move.setRecord(record_child);
#endif
      }
      
      if (result.isCheckmateFail())
      {
	if (debug) std::cerr << "(pass now blocks this attack)\n";
	RETURN;
      }
      ntesuki_assert(result.isCheckmateSuccess());
    }//pass
    /* 反撃の手を調べる */
    else if (move.isAttackBack())
    {
      ntesuki_assert(!under_attack);
      ntesuki_assert (pass_left > 0);

      result = ProofDisproof();
      ntesuki_assert(!result.isFinal());
#if 1
      PdNtesukiRecord *record_child = move.getRecord();
      if (!record_child)
      {
	record_child = getTable<defender>().find(key);
	move.setRecord(record_child);
      }
#else
      const PdNtesukiRecord *record_child =
	getTable<defender>().find(key);
#endif
      if (record_child)
      {
	if (record_child->isVisited())
	{
	  result = ProofDisproof::LoopDetection();
	  record->setPdNtesukiResult(pass_left, result);
	  RETURN;
	}
	result = record_child->getPdNtesukiResult(pass_left - 1);
      }//has record

      if (!result.isFinal())
      {
	TRY_DFPN;
	attackForDisproof<P>(key, key_orig, pass_left - 1, distance);
	CATCH_DFPN;
#if 1
	if (!record_child)
	{
	  record_child = getTable<defender>().find(key);
	}
	move.setRecord(record_child);
#endif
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

  record->setPdNtesukiResult(pass_left, result);
  assert(result.isCheckmateSuccess());
  RETURN;
}

/* Publice interface
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromAttackProof(const HashKey& key,
		     const HashKey& key_orig,
		     const unsigned int pass_left,
		     unsigned short distance)
{
  const Player attacker = P;
  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);

  if (!record_orig->getPdNtesukiResult(pass_left).isCheckmateSuccess())
  {
    ntesuki_assert(pass_left != 0);
    PdNtesukiRecord *record = getTable<attacker>().find(key);
    if (record &&
	record->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      return record->getPdNtesukiResult(pass_left - 1).isCheckmateSuccess();
    }
    
    return startFromAttackProof<P>(key, key_orig, pass_left - 1, distance);
  }
  ++proof_count;

  attackForProof<P>(key, key_orig, pass_left, distance);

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
		      const HashKey& key_orig,
		      const unsigned int pass_left,
		      unsigned short distance,
		      const Position& last_to)
{
  ++proof_count;
  const Player attacker = PlayerTraits<P>::opponent;
  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);
  if (!record_orig->getPdNtesukiResult(pass_left).isCheckmateSuccess())
    return false;

  defenseForProof<P>(key, key_orig, pass_left, distance, last_to);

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
