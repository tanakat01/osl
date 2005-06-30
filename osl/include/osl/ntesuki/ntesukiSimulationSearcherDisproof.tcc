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
  ntesuki_assert(getTable<attacker>().isConsistent(key, state));\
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
  HashKey key, key_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  AttackHelperDisproof(Searcher* searcher,
		       HashKey key,
		       HashKey key_orig,
		       unsigned int pass_left,
		       unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForDisproof<PlayerTraits<P>::opponent>
      (key, key_orig, pass_left, distance, p);
  }
};
      
template <class Searcher, Player P>
class NtesukiSimulationSearcher::
DefenseHelperDisproof
{
  Searcher* searcher;
  HashKey key, key_orig;
  unsigned int pass_left;
  unsigned short distance;

public:
  DefenseHelperDisproof(Searcher* searcher,
			HashKey key,
			HashKey key_orig,
			unsigned int pass_left,
			unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      pass_left(pass_left), distance(distance)
  {}

	
  void operator()(Position p)
  {
    (*searcher).template attackForDisproof<PlayerTraits<P>::opponent>
      (key, key_orig, pass_left, distance);
  }
};

/*======================================================================
 * Disproof
 *======================================================================
 */

template <Player P>
void
NtesukiSimulationSearcher::
attackForDisproof(const HashKey& key,
		  const HashKey& key_orig,
		  const unsigned int pass_left,
		  unsigned short distance)
{
  const Player attacker = P;
  ++node_count;
  ntesuki_assert(P == state.getTurn());
  ntesuki_assert(HashKey::calcHash(state) == key);
  
  PdNtesukiRecord *record =
    getTable<attacker>().allocate(key, distance);
  ntesuki_assert(record->getBestMove(pass_left) == NULL);

  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig);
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

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    record->setResult<attacker>(pass_left, result, NULL, true);
    RETURN;
  }

  PdNtesukiRecord::VisitLock visitLock(record);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* 攻め手の生成
   */
  if (record->needMoveGeneration())
  {
    TRY_DFPN;
    record->setUpAttackNode<P>(state, gam, pass_left);
    CATCH_DFPN;
    if (record->getValue<attacker>(0).isCheckmateSuccess())
    {
      /* Immediate Checkmate */
      result = ProofDisproof::Checkmate();  
      RETURN;
    }
  }
  NtesukiMoveList moves = record->moves;
  NtesukiMoveList moves_orig = record_orig->moves;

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
      attackForDisproof<P>(key, key_orig, pass_left - 1, distance);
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

    if ((0 == pass_left) && !move.isCheck())
    {
      continue;
    }

    const NtesukiMove *move_orig = find_move(move, moves_orig);
    if (!move_orig || (move_orig->isCheck() ^ move.isCheck()))
    {
      result = ProofDisproof::Checkmate();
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

    if (record_child)
    {
      if(record_child->getValue<attacker>(pass_left).isCheckmateFail())
      {
	continue;/* we don't have to search this node */
      }
      else if(record_child->isVisited())
      {
	has_loop = true;
	continue;/* we don't have to search this node */
      }
      else if(record_child->getValue<attacker>(pass_left).isCheckmateSuccess())
      {
	result = record_child->getValue<attacker>(pass_left);
	if (debug) std::cerr << moves <<"\n";
	RETURN;
      }
    }

    const HashKey key_child_orig =
      key_orig.newHashWithMove(move.getMove());
    const PdNtesukiRecord *record_child_orig =
      getTable<attacker>().find(key_child_orig);

    if (!record_child_orig)
    {
      /* a move that used not to be a check became a check */
      result = ProofDisproof::Checkmate();
      RETURN;
    }
    else if (!record_child_orig->getValue<attacker>(pass_left).isCheckmateFail())
    {
      /* might have been a loop */
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    result = ProofDisproof();
    ntesuki_assert(!result.isFinal());
    AttackHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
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
      move.setRecord(record_child);
    }
#endif
    if (result.isCheckmateSuccess())
    {
      if (debug) std::cerr << *move_it <<"\n";
      RETURN;
    }
    ntesuki_assert(result.isCheckmateFail());
  }  
  result = has_loop ?
    ProofDisproof::LoopDetection() : ProofDisproof::NoCheckmate();
  record->setResult<attacker>(pass_left, result, NULL, true);
  RETURN;
}

template <Player P>
void
NtesukiSimulationSearcher::
defenseForDisproof(const HashKey& key,
		   const HashKey& key_orig,
		   const unsigned int pass_left,
		   unsigned short distance,
		   Position last_to)
{
  const Player attacker = PlayerTraits<P>::opponent;
  const Player defender = P;
  ++node_count;
  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());

  const Position defense_king_position
    = state.template getKingPosition<P>();
  const bool under_attack
    = state.hasEffectBy(PlayerTraits<P>::opponent, defense_king_position);
  ntesuki_assert(under_attack || (pass_left > 0));

  PdNtesukiRecord* record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getValue<attacker>(pass_left).isCheckmateFail());

  PdNtesukiRecord* record =
    getTable<attacker>().allocate(key, distance);

  ntesuki_assert(!record->getValue<attacker>(pass_left).isFinal());
  ntesuki_assert(record->getBestMove(pass_left) == NULL);

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    record->setResult<attacker>(pass_left, result, NULL, true);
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
    result =  ProofDisproof::AttackBack();/* as in ntesuki_num = -1 */
    record->setResult<attacker>(pass_left, result, NULL, true);
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    RETURN;
  }

  ntesuki_assert(record->getBestMove(pass_left) == NULL);

  /* n が少ないときの結果を確定 */
  if (pass_left > 1
      || (pass_left == 1 && under_attack))
  {
    if (record->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record->getValue<attacker>(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record);
      TRY_DFPN;
      defenseForDisproof<P>(key, key_orig,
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
  NtesukiMove best_move = *record_orig->getBestMove(pass_left);

  /* 反撃の即詰があるか調べる
   */
  if (best_move.isAttackBack())
  {
    ntesuki_assert(record_orig->getValue<attacker>(pass_left)
		   == ProofDisproof::AttackBack());
    ntesuki_assert(pass_left > 0);

    result = ProofDisproof();
    ntesuki_assert(!result.isFinal());
    PdNtesukiRecord *record_child = getTable<defender>().find(key);
    if (record_child)
    {
      if (record_child->isVisited())
      {
	result = ProofDisproof::LoopDetection();
	best_move.setRecord(record_child);
	record->moves.push_front(best_move);
	record->setResult<attacker>(pass_left, result, &(record->moves.front()), true);
	RETURN;
      }
      result = record_child->getValue<defender>(pass_left - 1);
    }//has record

    if (!result.isFinal())
    {
      TRY_DFPN;
      attackForProof<P>(key, key_orig, pass_left - 1, distance);
      CATCH_DFPN;
      if (!record_child) record_child = getTable<defender>().find(key);
    }

    if (result.isCheckmateSuccess())
    {
      //attack back success
      result = ProofDisproof::AttackBack();
      best_move.setRecord(record_child);
      record->moves.push_front(best_move);
      record->setResult<attacker>(pass_left, result, &(record->moves.front()), pass_left);
    }
    else
    {
      if (debug) std::cerr << best_move
			   <<"\n";
      ntesuki_assert(result.isCheckmateFail());
    }
  }//attack back

  /* パス後の攻撃が不成立かどうか調べる
   */
  else if (best_move.isPass())
  {
    ntesuki_assert(pass_left > 0);

    NtesukiMove pass = Move::PASS(key.turn());
    const HashKey key_pass =
      key.newHashWithMove(pass.getMove());
    const HashKey key_pass_orig =
      key_orig.newHashWithMove(pass.getMove());
      
#ifndef NDEBUG
    const PdNtesukiRecord *record_pass_orig =
      getTable<attacker>().find(key_pass_orig);
    ntesuki_assert(record_pass_orig->getValue<attacker>(pass_left - 1).
		   isCheckmateFail());
#endif

    PdNtesukiRecord *record_child =
      getTable<attacker>().find(key_pass);
    if (record_child && record_child->isVisited())
    {
      /* PASS を含むループ
       *  本来，どう扱うべきか悩ましいところだが，
       *  ここでは LoopDetection と扱う．
       */
      result = ProofDisproof::LoopDetection();
      pass.setRecord(record_child);
      record->moves.push_front(pass);      
      record->setResult<attacker>(pass_left, result, &(record->moves.front()), true);
      RETURN;
    }

    if (record_child && record_child->getValue<attacker>(pass_left - 1).isFinal())
    {
      result = record_child->getValue<attacker>(pass_left - 1);
    }
    else
    {
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 key_pass,
								 key_pass_orig,
								 pass_left - 1,
								 distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, pass.getMove(), helper);
      CATCH_DFPN;
      record_child = getTable<attacker>().find(key_pass);
    }
      
    //成功
    if (result.isCheckmateFail())
    {
      ntesuki_assert(record_child);
      pass.setRecord(record_child);
      record->moves.push_front(pass);
      result = ProofDisproof::NoCheckmate();
      record->setResult<attacker>(pass_left, result, &(record->moves.front()), true);
      RETURN;
    }

    result = ProofDisproof::Checkmate();
    RETURN;
  }//pass

  /* 通常の受けを調べる
   */
  else if(best_move.isNormal())
  {
    if (!state.template isAlmostValidMove<false>(best_move.getMove()))
    {
      result = ProofDisproof::Checkmate();
      if (debug) std::cerr << "\nnow invalid move"
			   << best_move << "\n";
      RETURN;
    }

    const HashKey key_child =
      key.newHashWithMove(best_move.getMove());
    PdNtesukiRecord *record_child =
      getTable<attacker>().find(key_child);

    if (record_child &&
	record_child->isVisited())
    {
      result = ProofDisproof::LoopDetection();
      best_move.setRecord(record_child);
      record->moves.push_front(best_move);
      record->setResult<attacker>(pass_left, result, &(record->moves.front()), true);
      RETURN;
    }
    
    const HashKey key_child_orig =
      key_orig.newHashWithMove(best_move.getMove());
    const PdNtesukiRecord *record_child_orig =
      getTable<attacker>().find(key_child_orig);
    ntesuki_assert (record_child_orig);

    if (!record_child_orig->getValue<attacker>(pass_left).isCheckmateFail())
    {
      ntesuki_assert(record_orig->getValue<attacker>(pass_left)
		     == ProofDisproof::LoopDetection());
      
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    if (record_child &&
	record_child->getValue<attacker>(pass_left).isFinal())
    {
      result = record_child->getValue<attacker>(pass_left);
    }
    else
    {
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 key_child,
								 key_child_orig,
								 pass_left,
								 distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, best_move.getMove(), helper);
      CATCH_DFPN;
      record_child = getTable<attacker>().find(key_child);
      ntesuki_assert(record_child);
    }

    if (result.isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();
      best_move.setRecord(record_child);
      record->moves.push_front(best_move);
      record->setResult<attacker>(pass_left, result, &(record->moves.front()), true);
      RETURN;
    }
    else
    {
      if (debug) std::cerr << best_move
 			   <<"\n";
      /* 少なくとも simulation は失敗した */
      ntesuki_assert(result.isCheckmateSuccess());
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

  RETURN;
}

/* Start simulation to disproof, P as Attacker.
 * @return true, if nocheckmate is proven
 */
template <Player P>
bool
NtesukiSimulationSearcher::
startFromAttackDisproof(const HashKey& key,
			const HashKey& key_orig,
			const unsigned int pass_left,
			unsigned short distance)
{
  ++disproof_count;
  const Player attacker = P;
  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateFail())
    return false;

  TRY_DFPN;
  attackForDisproof<P>(key, key_orig, pass_left, distance);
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
startFromDefenseDisproof(const HashKey& key,
			 const HashKey& key_orig,
			 const unsigned int pass_left,
			 unsigned short distance,
			 const Position& last_to)
{
  ++disproof_count;
  const Player attacker = PlayerTraits<P>::opponent;
  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig);
  ntesuki_assert(record_orig);
  if (!record_orig->getValue<attacker>(pass_left).isCheckmateFail())
    return false;

  TRY_DFPN;
  defenseForDisproof<P>(key, key_orig, pass_left,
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
