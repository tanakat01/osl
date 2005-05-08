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
  if (record->getPdNtesukiResult(pass_left).proof() == 0)\
    ntesuki_assert(record->getPdNtesukiResult(pass_left).disproof() > ProofDisproof::DISPROOF_LIMIT);\
  if (record->getPdNtesukiResult(pass_left).disproof() == 0)\
    ntesuki_assert(record->getPdNtesukiResult(pass_left).proof() > ProofDisproof::PROOF_LIMIT);\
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
    getTable<attacker>().allocate(key, Position::STAND(), distance);
  PdNtesukiRecord *record_orig =
    getTable<attacker>().find(key_orig, Position::STAND());
  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getPdNtesukiResult(pass_left).isCheckmateFail());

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
    record->setPdNtesukiResult(pass_left, result);
    RETURN;
  }

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* n が少ないときの結果を確定 */
  if (pass_left > 0)
  {
    if (record->getPdNtesukiResult(pass_left - 1).isFinal())
    {
      result = record->getPdNtesukiResult(pass_left - 1);
    }
    else
    {
      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					       __LINE__, state);
      attackForDisproof<P>(key, key_orig, pass_left - 1, distance);
    }
    if (!result.isCheckmateFail())
    {
      RETURN;
    }
    ntesuki_assert(result.isCheckmateFail());
  }

  NtesukiMoveList moves;
  NtesukiMoveList moves_orig;

  if (record->needMoveGeneration())
    gam->generateSlow(P, state, record->moves);
  /* TODO should call HEstimator? */
  moves = record->moves;
  moves_orig = record_orig->moves;

  /* 攻める手の実行
   */
  for (size_t i = 0; i < moves.size(); ++i)
  {
    const NtesukiMove move = moves[i];
    if ((0 == pass_left) && !move.isCheck())
      continue;

    if (!find_move(move, moves_orig))
    {
      result = ProofDisproof::Checkmate();
      RETURN;
    }
    const HashKey key_child =
      key.newHashWithMove(move.getMove());
    const PdNtesukiRecord *record_child =
      getTable<attacker>().find(key_child, move.to());
    if (record_child)
    {
      if(record_child->getPdNtesukiResult(pass_left).isCheckmateFail())
	continue;/* we don't have to search this node */
      if(record_child->getPdNtesukiResult(pass_left).isCheckmateSuccess())
      {
	result = record_child->getPdNtesukiResult(pass_left);
	if (debug) std::cerr << moves <<"\n";
	RETURN;
      }
    }

    const HashKey key_child_orig =
      key_orig.newHashWithMove(move.getMove());
    const PdNtesukiRecord *record_child_orig =
      getTable<attacker>().find(key_child_orig, move.to());
    if (!record_child_orig)
    {
      /* a move that used not to be a check became a check */
      result = ProofDisproof::Checkmate();
      RETURN;
    }
    else if (!record_child_orig->getPdNtesukiResult(pass_left).isCheckmateFail())
    {
      /* might have been a loop */
      result = ProofDisproof::Checkmate();
      RETURN;
    }

    AttackHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
							      key_child,
							      key_child_orig,
							      pass_left,
							      distance + 1);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, move.getMove(), helper);
    CATCH_DFPN;
    if (result.isCheckmateSuccess())
    {
      if (debug) std::cerr << moves[i] <<"\n";
      RETURN;
    }
  }
  result = ProofDisproof::NoCheckmate();
  record->setPdNtesukiResult(pass_left, result);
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
  ++node_count;
  ntesuki_assert(HashKey::calcHash(state) == key);
  ntesuki_assert(P == state.getTurn());

  PdNtesukiRecord* record =
    getTable<attacker>().allocate(key, last_to, distance);
  if(record->getPdNtesukiResult(pass_left).isFinal())
  {
    std::cerr << pass_left << "\t"
	      << record->getPdNtesukiResult(pass_left) << "\n"
	      << key << "\n";
  }
  ntesuki_assert(!record->getPdNtesukiResult(pass_left).isFinal());
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());
  ntesuki_assert(getTable<attacker>().isConsistent(key, state));
  PdNtesukiRecord* record_orig =
    getTable<attacker>().find(key_orig, last_to);
  ntesuki_assert(record_orig);

  /* defense で元のシナリオにない手があった */
  if (!record_orig)
  {
    result = ProofDisproof::Checkmate();
    if (debug) std::cerr << "\nno such move in original scenario\n";
    RETURN;
  }

  /* 元のシナリオが間違っている */
  if (!record_orig->getPdNtesukiResult(pass_left).isCheckmateFail())
  {
    result = ProofDisproof::Checkmate();
    if (debug) std::cerr << "\n!!BUG!! original scenario corrupt\n";
    RETURN;
  }

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    record->setPdNtesukiResult(pass_left, result);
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
    result =  ProofDisproof::NoCheckmate();
    record->setPdNtesukiResult(pass_left, result);
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    RETURN;
  }

  ntesuki_assert(record->getBestMove(pass_left).isInvalid());

  /* n が少ないときの結果を確定 */
  if (pass_left > 0)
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
  ntesuki_assert(record->getBestMove(pass_left).isInvalid());

  /* 以前の bestMove を実行
   */	
  NtesukiMove best_move = record_orig->getBestMove(pass_left);

  if (record_orig->getPdNtesukiResult(pass_left) == ProofDisproof::AttackBack())
  {
    /* ここで、受け方が反撃の即詰がないか調べる
     */
    Move attack_back;
    AttackOracleAges oracle_age;
    bool checkmate = checkmate_searcher.
      template isWinningState<P>(10000, state, key, path,
				 attack_back, oracle_age);
    if (checkmate)
    {
      result = ProofDisproof::AttackBack();
      record->setPdNtesukiResult(pass_left, result);
      RETURN;
    }
    result = ProofDisproof::Checkmate();
    RETURN;
  }
  else if (best_move.isPass())
  {
    /* パスを試してみる
     */
    if (0 > pass_left)
    {
      const NtesukiMove pass = Move::PASS(key.turn());
      const HashKey key_pass =
	key.newHashWithMove(pass.getMove());
      const HashKey key_pass_orig =
	key_orig.newHashWithMove(pass.getMove());
      
#ifndef NDEBUG
      PdNtesukiRecord *record_child =
	getTable<attacker>().find(key_pass, Position::STAND());
#endif
      ntesuki_assert ((!record_child) ||
		      (!record_child->isVisited()));
      
      const PdNtesukiRecord *record_pass_orig =
	getTable<attacker>().find(key_pass_orig, pass.to());
      if (!record_pass_orig->getPdNtesukiResult(pass_left).isCheckmateFail())
      {
	result = ProofDisproof::Checkmate();
	RETURN;
      }
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 key_pass,
								 key_pass_orig,
								 pass_left - 1,
								 distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, pass.getMove(), helper);
      CATCH_DFPN;
      
      //成功
      if (result.isCheckmateFail())
      {
	result = ProofDisproof::NoCheckmate();
	record->setPdNtesukiResult(pass_left, result);
	TRY_DFPN;
	record->setBestMove(pass, pass_left);
	CATCH_DFPN;
	RETURN;
      }
    }

    result = ProofDisproof::Checkmate();
    RETURN;
  }
  else if (!best_move.isNormal())
  {
    std::cerr << "at " << pass_left << " corruput state\n"
	      << key_orig << "\n";
  }
  else 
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
    const PdNtesukiRecord *record_child =
      getTable<attacker>().find(key_child, best_move.to());
    if (record_child && record_child->getPdNtesukiResult(pass_left).isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      record->setBestMove(best_move, pass_left);
      CATCH_DFPN;
      RETURN;
    }

    const HashKey key_child_orig =
      key_orig.newHashWithMove(best_move.getMove());

    const PdNtesukiRecord *record_child_orig =
      getTable<attacker>().find(key_child_orig, best_move.to());
    if (!record_child_orig)
    {
      std::cerr << "at " << pass_left << " no child for\n"
		<< key_orig << "\n"
		<< best_move << "\n"
		<< record_orig->getPdNtesukiResult(0) << "\t"
		<< record_orig->getPdNtesukiResult(1) << "\t"
		<< record_orig->getPdNtesukiResult(2) << "\n"
	;
      abort();
    }
    if (!record_child_orig->getPdNtesukiResult(pass_left).isCheckmateFail())
    {
      if (record_orig->getPdNtesukiResult(pass_left) != ProofDisproof::LoopDetection())
      {
	std::cerr << "at " << pass_left << " corruput state\n"
		  << key_orig << "\n -- "
		  << best_move << " -->\n"
		  << key_child_orig << "\n parent:\t"
		  << record_orig->getPdNtesukiResult(0) << "\t"
		  << record_orig->getPdNtesukiResult(1) << "\t"
		  << record_orig->getPdNtesukiResult(2) << "\n child:\t"
		  << record_orig->getPdNtesukiResult(0) << "\t"
		  << record_orig->getPdNtesukiResult(1) << "\t"
		  << record_orig->getPdNtesukiResult(2) << "\n"
	  ;
	abort();
      }
      ntesuki_assert(record_orig->getPdNtesukiResult(pass_left)
		     == ProofDisproof::LoopDetection());
      
      result = ProofDisproof::Checkmate();
      RETURN;
    }
    DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
							       key_child,
							       key_child_orig,
							       pass_left,
							       distance + 1);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move.getMove(), helper);
    CATCH_DFPN;

    if (result.isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();
      record->setPdNtesukiResult(pass_left, result);
      TRY_DFPN;
      record->setBestMove(best_move, pass_left);
      CATCH_DFPN;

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
}

#undef RETURN

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
