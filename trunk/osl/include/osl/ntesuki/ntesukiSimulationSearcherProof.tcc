/* dfpnntesukiSimulation.tcc
 */
#include "osl/ntesuki/ntesukiSimulationSearcher.h"
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/apply_move/applyMoveWithPath.h"

using namespace osl;
using namespace osl::ntesuki;

#ifndef RETURN
#ifdef NDEBUG
#define RETURN \
  TRY_DFPN;\
  if ((*record)[passLeft].isFinal())\
    ntesukiCheckmateReason.isInSimulation(key);\
  CATCH_DFPN; \
  return
#else
#define RETURN return
#endif
#endif

/* Constructor/ Destructor
 */
template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
NtesukiSimulationSearcher(State& state,
			  PdNtesukiTable& table,
			  PathEncoding path,
			  check_t& checkmate_searcher,
			  NtesukiCheckmateReason& ntesukiCheckmateReason,
			  bool verbose)
  : node_count(0),
    verbose(verbose),
    debug(false),
    path(path),
    state(state),
    table(table),
    checkmate_searcher(checkmate_searcher),
    ntesukiCheckmateReason(ntesukiCheckmateReason)
{
}

template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
~NtesukiSimulationSearcher()
{
  if (debug)
    std::cerr << "dfpnNtesukiSimulation:\t("
	      << node_count
	      << ")" << std::endl;
}

/* Helper classes
 */
template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <class Searcher, Player P>
class
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
AttackHelperProof
{
  Searcher* searcher;
  HashKey key, key_orig;
  unsigned int passLeft;
  unsigned short distance;

public:
  AttackHelperProof(Searcher* searcher,
		    HashKey key,
		    HashKey key_orig,
		    unsigned int passLeft,
		    unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      passLeft(passLeft), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForProof<PlayerTraits<P>::opponent>
      (key, key_orig, passLeft, distance, p);
  }
};
      
template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <class Searcher, Player P>
class NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
DefenseHelperProof
{
  Searcher* searcher;
  HashKey key, key_orig;
  unsigned int passLeft;
  unsigned short distance;

public:
  DefenseHelperProof(Searcher* searcher,
		     HashKey key,
		     HashKey key_orig,
		     unsigned int passLeft,
		     unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      passLeft(passLeft), distance(distance)
  {}

	
  void operator()(Position p)
  {
    (*searcher).template attackForProof<PlayerTraits<P>::opponent>
      (key, key_orig, passLeft, distance);
  }
};

/*======================================================================
 * Proof
 *======================================================================
 */
template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <Player P>
void
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
attackForProof(const HashKey& key,
	       const HashKey& key_orig,
	       const unsigned int passLeft,
	       unsigned short distance)
{
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  PdNtesukiRecord *record =
    table.allocate(key, Position::STAND(), distance);
  PdNtesukiRecord *record_orig =
    table.find(key_orig, Position::STAND());

  ntesuki_assert(record_orig);
  ntesuki_assert(record_orig->getBestMove() != Move::INVALID());
  ntesuki_assert((*record_orig)[passLeft].isCheckmateSuccess());

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    RETURN;
  }
  else if ((*record)[passLeft].isCheckmateSuccess())
  {
    result = ProofDisproof::Checkmate();
    RETURN;
  }

  Move best_move = record_orig->getBestMove();
  /* invalid move となってしまった */
  if (!state.template isAlmostValidMove<false>(best_move))
  {
    result = ProofDisproof::NoCheckmate();
    if (debug) std::cerr << "\nnow invalid move"
			 << best_move << "\n";
    RETURN;
  }
	

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);
  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* n が少ないときの結果を参照 */
  if ((passLeft > 0) && 
      (*record_orig)[passLeft - 1].isCheckmateSuccess())
  {
    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					     __LINE__, state);

    attackForProof<P>(key, key_orig, passLeft - 1, distance);
    result = (*record)[passLeft - 1];
    if (result.isCheckmateSuccess())
    {
      TRY_DFPN;
      ntesuki_assert(ntesukiCheckmateReason.isInSimulation (key));
      CATCH_DFPN;
      (*record)[passLeft] = result;
    }
    else
    {
      if (debug) std::cerr << "not a checkmate for less passLeft\n"
			   << result << "\n";
    }
    RETURN;
  }

  /*
   * 以前の bestMove を実行
   */
  const HashKey key_child =
    key.newHashWithMove(best_move);
  const HashKey key_child_orig =
    key_orig.newHashWithMove(best_move);

  AttackHelperProof<NtesukiSimulationSearcher, P> helper(this,
							 key_child,
							 key_child_orig,
							 passLeft,
							 distance + 1);
  ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);

  if (0 == passLeft &&
      result.isPawnDropFoul(best_move))
  {
    result = ProofDisproof::PawnCheckmate();
  }
  else if (result.isCheckmateSuccess())
  {
    result = ProofDisproof::Checkmate();
    (*record)[passLeft] = result;
    record->setBestMove(best_move);
    ntesukiCheckmateReason.proofByDoUndo (key, passLeft, true);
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

template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <Player P>
void
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
defenseForProof(const HashKey& key,
		const HashKey& key_orig,
		const unsigned int passLeft,
		unsigned short distance,
		Position last_to)
{
  ++node_count;
  ntesuki_assert(P == state.getTurn());

  PdNtesukiRecord* record =
    table.allocate(key, last_to, distance);
  PdNtesukiRecord* record_orig =
    table.find(key_orig, last_to);
  ntesuki_assert(record_orig);
  /* 元のシナリオが間違っている */
  if (!(*record_orig)[passLeft].isCheckmateSuccess())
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
    result =  ProofDisproof::NoCheckmate();
    (*record)[passLeft] = result;
    ntesukiCheckmateReason.disproofByDoUndo(key, passLeft, true);
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    RETURN;
  }

  //n が少ないときの結果を参照
  if (passLeft > 0 &&
      (*record_orig)[passLeft - 1].isCheckmateSuccess())
  {
    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					     __LINE__, state);
    defenseForProof<P>(key, key_orig,
		       passLeft - 1, distance, last_to);
	    
    result = (*record)[passLeft - 1];
    if (result.isCheckmateSuccess())
    {
      (*record)[passLeft] = result;
    }
    else
    {
      result = ProofDisproof::NoCheckmate();
    }
    RETURN;
  }

  /*
   * 守り側の手を生成する
   *  - 王手がかかっているか調べる(王手がかかっていた場合には逃げる手を生成する)
   *  - そうでないなら，通常の手生成を行う
   */
  MoveVector moves;
  MoveVector moves_orig;

  const Position kingPosition 
    = state.template getKingPosition<P>();
  const bool underAttack
    = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);

  //王手のかかっている局面
  if (underAttack)
  {
    if (record->needMoveGeneration(0))
    {
      GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),
				   record->moves_checkmate);
    }
    moves = record->moves_checkmate;
    moves_orig = record_orig->moves_checkmate;

    if (moves.empty())
    {
      result = ProofDisproof::NoEscape();
      (*record)[passLeft] = result;
      RETURN;
    }
  }
  //王手のかかっていない局面
  else// !underAttack
  {
    if (0 == passLeft)
    {
      //パスできない! → 攻撃は失敗
      result = ProofDisproof::NoCheckmate();
      (*record)[passLeft] = result;
      if (debug) std::cerr << "\nno attack in checkmate sequence\n";
      RETURN;
    }
    else
    {
      /*
       * ここで、受け方が反撃の即詰がないか調べる
       */
      Move attack_back;
      AttackOracleAges oracle_age;
      bool checkmate = checkmate_searcher.
	template isWinningState<P>(1000000, state, state.getHash(), path,
				   attack_back, oracle_age);
      if (checkmate)
      {
	result = ProofDisproof::AttackBack();
	(*record)[passLeft] = result;
	if (debug) std::cerr << "\nattack back\n";
	ntesukiCheckmateReason.disproofByAttackBack(key, passLeft, true);
	RETURN;
      }

      /*
       * パスを確かめる
       */
      const Move pass = Move::PASS(P);
      const HashKey key_pass =
	key.newHashWithMove(pass);
      const HashKey key_pass_orig =
	key_orig.newHashWithMove(pass);

#ifndef NDEBUG
      PdNtesukiRecord *record_pass_orig =
	table.find(key_pass_orig, Position::STAND());
      if (!record_pass_orig)
      {
	std::cerr << state;
	std::cerr << (*record_orig)[passLeft] << "\n";
	std::cerr << "passLeft\t" << passLeft << "\n";
      }
      ntesuki_assert (record_pass_orig);
#endif

      DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							      key_pass,
							      key_pass_orig,
							      passLeft - 1,
							      distance + 1);
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, pass, helper);
    }

    if (result.isCheckmateFail())
    {
      if (debug) std::cerr << "(pass now blocks this attack)\n";
      RETURN;
    }
    ntesuki_assert(result.isCheckmateSuccess());

    if (record->needMoveGeneration(1))
    {
      GetDefenseMoves gdm;
      gdm.template generate<P>(static_cast<const NumEffectState&>(state),
			       record->moves_ntesuki, last_to);
    }
    moves = record->moves_ntesuki;
    moves_orig = record_orig->moves_ntesuki;

    if (moves.empty())
    {
      /*
       * 反撃の手がない状態(反撃の手が足りないだけのことが多い)
       */
      result = ProofDisproof::Checkmate();
      (*record)[passLeft] = result;
      RETURN;
    }
  }

  ntesuki_assert(!moves.empty());
  /*
   * 受ける手の実行
   */
  for (size_t i = 0; i < moves.size(); ++i)
  {
    if (!find_move(moves[i], moves_orig))
    {
      result = ProofDisproof::NoCheckmate();
      RETURN;
    }

    const HashKey key_child =
      key.newHashWithMove(moves[i]);
    const HashKey key_child_orig =
      key_orig.newHashWithMove(moves[i]);
    
    DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							    key_child,
							    key_child_orig,
							    passLeft,
							    distance + 1);
    ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
    if (result.isCheckmateFail())
    {
      if (debug) std::cerr << moves[i] <<"\n";
      RETURN;
    }
  }
  (*record)[passLeft] = result;
  assert(result.isCheckmateSuccess());
  RETURN;
}

/* Publice interface
 */
template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <Player P>
bool
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
startFromAttackProof(const HashKey& key,
		     const HashKey& key_orig,
		     const unsigned int passLeft,
		     unsigned short distance)
{
  PdNtesukiRecord *record_orig =
    table.find(key_orig, Position::STAND());
  ntesuki_assert(record_orig);
  if (!(*record_orig)[passLeft].isCheckmateSuccess())
    return false;

  attackForProof<P>(key, key_orig, passLeft, distance);

#ifndef NDEBUG
  PdNtesukiRecord *record =
    table.find(key, Position::STAND());
  ntesuki_assert(record);

  if (result.isCheckmateSuccess())
  {
    ntesuki_assert((*record)[passLeft].isCheckmateSuccess());
  }
#endif

  return result.isCheckmateSuccess();
}

template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
      template <Player P>
bool
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
startFromDefenseProof(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance)
{
  PdNtesukiRecord *record_orig =
    table.find(key_orig, Position::STAND());
  ntesuki_assert(record_orig);
  if (!(*record_orig)[passLeft].isCheckmateSuccess())
    return false;

  defenseForProof<P>(key, key_orig, passLeft, distance);

  return result.isCheckmateSuccess();
}

#undef RETURN

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
