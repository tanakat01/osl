/* dfpnntesukiSimulation.tcc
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

#ifdef NDEBUG
#define RETURN \
  TRY_DFPN;\
  ntesuki_assert(table.isConsistent(key, state));\
  if ((*record)[pass_left].isFinal())\
    ntesukiCheckmateReason.isInSimulation(key);\
  CATCH_DFPN; \
  return
#else
#define RETURN return
#endif

using namespace osl;
using namespace osl::ntesuki;
using namespace osl::move_classifier;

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
  if (key.getSignature() == 2716921214)
  {
    std::cerr << "simulation_disproof!\n";
  }
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  const Position defenseKingPosition 
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalid_defense
    = state.hasEffectBy(P, defenseKingPosition);
  if (invalid_defense)
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }

  PdNtesukiRecord *record =
    table.allocate(key, Position::STAND(), distance);
  PdNtesukiRecord *record_orig =
    table.find(key_orig, Position::STAND());
  ntesuki_assert(record_orig);
  ntesuki_assert((*record_orig)[pass_left].isCheckmateFail());

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    (*record)[pass_left] = result;
    RETURN;
  }

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* n が少ないときの結果を確定 */
  if (pass_left > 0)
  {
    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					     __LINE__, state);
    attackForDisproof<P>(key, key_orig, pass_left - 1, distance);

    result = (*record)[pass_left - 1];
    if (!result.isCheckmateFail())
    {
      RETURN;
    }
  }

  MoveVector moves;
  MoveVector moves_orig;

  if (record->needMoveGeneration())
    gam->generateSlow(P, state, record->moves);
  moves = record->moves;
  moves_orig = record_orig->moves;

  /* 攻める手の実行
   */
  for (size_t i = 0; i < moves.size(); ++i)
  {
    if ((0 == pass_left) &&
	(!PlayerMoveAdaptor<Check>::
	 isMember(state, moves[i]))) continue;

    if (!find_move(moves[i], moves_orig))
    {
      result = ProofDisproof::Checkmate();
      RETURN;
    }
    const HashKey key_child =
      key.newHashWithMove(moves[i]);
    const HashKey key_child_orig =
      key_orig.newHashWithMove(moves[i]);
    const PdNtesukiRecord *record_child_orig =
      table.find(key_child_orig, moves[i].to());
    if (!record_child_orig)
    {
      /* a move that used not to be a check became a check */
      result = ProofDisproof::Checkmate();
      RETURN;
    }
    else if (!(*record_child_orig)[pass_left].isCheckmateFail())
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
    ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
    CATCH_DFPN;
    if (result.isCheckmateSuccess())
    {
      if (debug) std::cerr << moves[i] <<"\n";
      RETURN;
    }
  }
  result = ProofDisproof::NoCheckmate();
  (*record)[pass_left] = result;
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
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  PdNtesukiRecord* record =
    table.allocate(key, last_to, distance);
  PdNtesukiRecord* record_orig =
    table.find(key_orig, last_to);
  /* defense で元のシナリオにない手があった */
  if (!record_orig)
  {
    result = ProofDisproof::Checkmate();
    if (debug) std::cerr << "\nno such move in original scenario\n";
    RETURN;
  }
  /* 元のシナリオが間違っている */
  if (!(*record_orig)[pass_left].isCheckmateFail())
  {
    result = ProofDisproof::Checkmate();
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
    result =  ProofDisproof::NoCheckmate();
    (*record)[pass_left] = result;
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    RETURN;
  }

  /* n が少ないときの結果を確定 */
  if (pass_left > 0)
  {
    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					     __LINE__, state);
    defenseForDisproof<P>(key, key_orig,
			  pass_left - 1, distance, last_to);
	    
    if (result.isCheckmateSuccess())
    {
      RETURN;
    }
    ntesuki_assert(result.isCheckmateFail())
  }

  /* 以前の bestMove を実行
   */	
  Move best_move = record_orig->getBestMove();

  if (best_move.isNormal())
  {
    if (!state.template isAlmostValidMove<false>(best_move))
    {
      result = ProofDisproof::Checkmate();
      if (debug) std::cerr << "\nnow invalid move"
			   << best_move << "\n";
      RETURN;
    }

    const HashKey key_child =
      key.newHashWithMove(best_move);
    const HashKey key_child_orig =
      key_orig.newHashWithMove(best_move);

    const PdNtesukiRecord *record_child_orig =
      table.find(key_child_orig, best_move.to());
    if (!(*record_child_orig)[pass_left].isCheckmateFail())
    {
      //ntesuki_assert(ntesukiCheckmateReason.isDisproofByLoop(key_orig));
      if (!ntesukiCheckmateReason.isDisproofByLoop(key_orig))
      {
	std::cerr << "\nnot a loop and the next move is not checmate fail"
		  << "\n " << ntesukiCheckmateReason.passLimit(key_orig)
		  << "\n " << ntesukiCheckmateReason.isInSimulation(key_orig)
		  << "\n " << ntesukiCheckmateReason.reason(key_orig);
      }

      result = ProofDisproof::Checkmate();
      RETURN;
    }
    DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
							       key_child,
							       key_child_orig,
							       pass_left,
							       distance + 1);
    TRY_DFPN;
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);
    CATCH_DFPN;

    if (result.isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();
      (*record)[pass_left] = result;
      record->setBestMove(best_move);
      ntesukiCheckmateReason.disproofByDoUndo (key, pass_left, true);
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
    /* ここで、受け方が反撃の即詰がないか調べる
     */
    {
      Move attack_back;
      AttackOracleAges oracle_age;
      bool checkmate = checkmate_searcher.
	template isWinningState<P>(1000000, state, key, path,
				   attack_back, oracle_age);
      if (checkmate)
      {
	result = ProofDisproof::AttackBack();
	(*record)[pass_left] = result;
	record->setBestMove(Move::INVALID());
	ntesukiCheckmateReason.disproofByAttackBack (key, pass_left, true);
	RETURN;
      }
    }
    /* パスを試してみる
     */
    if (0 > pass_left)
    {
      const Move pass = Move::PASS(key.turn());
      const HashKey key_pass =
	key.newHashWithMove(pass);
      const HashKey key_pass_orig =
	key_orig.newHashWithMove(pass);
      
#ifndef NDEBUG
      PdNtesukiRecord *record_child =
	table.find(key_pass, Position::STAND());
#endif
      ntesuki_assert ((!record_child) ||
		      (!record_child->isVisited()));
      
      const PdNtesukiRecord *record_pass_orig =
	table.find(key_pass_orig, pass.to());
      if (!(*record_pass_orig)[pass_left].isCheckmateFail())
      {
	ntesuki_assert(ntesukiCheckmateReason.isDisproofByLoop(key_orig));
	result = ProofDisproof::Checkmate();
	RETURN;
      }
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 key_pass,
								 key_pass_orig,
								 pass_left - 1,
								 distance + 1);
      TRY_DFPN;
      ApplyMoveWithPath<P>::doUndoMove(state, path, pass, helper);
      CATCH_DFPN;
      
      //成功
      if (result.isCheckmateFail())
      {
	result = ProofDisproof::NoCheckmate();
	(*record)[pass_left] = result;
	record->setBestMove(pass);
	ntesukiCheckmateReason.disproofByPass (key, pass_left, true);
	RETURN;
      }
    }

    //Pass も AttackBack も失敗
    result = ProofDisproof::Checkmate();
    RETURN;
  }
}

#undef RETURN

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
