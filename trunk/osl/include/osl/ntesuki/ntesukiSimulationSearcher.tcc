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

/* An utility
 */
static bool
find_move(const Move& move, const MoveVector &moves)
{
  for (size_t i = 0; i < moves.size(); ++i)
  {
    if (move == moves[i]) return true;
  }
  return false;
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

template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <class Searcher, Player P>
class
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
AttackHelperDisproof
{
  Searcher* searcher;
  HashKey key, key_orig;
  unsigned int passLeft;
  unsigned short distance;

public:
  AttackHelperDisproof(Searcher* searcher,
		       HashKey key,
		       HashKey key_orig,
		       unsigned int passLeft,
		       unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      passLeft(passLeft), distance(distance)
  {}

  void operator()(Position p)
  {
    (*searcher).template defenseForDisproof<PlayerTraits<P>::opponent>
      (key, key_orig, passLeft, distance, p);
  }
};
      
template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <class Searcher, Player P>
class NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
DefenseHelperDisproof
{
  Searcher* searcher;
  HashKey key, key_orig;
  unsigned int passLeft;
  unsigned short distance;

public:
  DefenseHelperDisproof(Searcher* searcher,
			HashKey key,
			HashKey key_orig,
			unsigned int passLeft,
			unsigned short distance)
    : searcher(searcher), key(key), key_orig(key_orig),
      passLeft(passLeft), distance(distance)
  {}

	
  void operator()(Position p)
  {
    (*searcher).template attackForDisproof<PlayerTraits<P>::opponent>
      (key, key_orig, passLeft, distance);
  }
};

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
			  bool verbose)
  : node_count(0),
    verbose(verbose),
    debug(false),
    path(path),
    state(state),
    table(table),
    checkmate_searcher(checkmate_searcher)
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

  Move best_move = record_orig->getBestMove();
  /* invalid move となってしまった */
  if (!state.template isAlmostValidMove<false>(best_move))
  {
    result = ProofDisproof::NoCheckmate();
    if (debug) std::cerr << "\nnow invalid move"
			 << best_move << "\n";
    return;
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
      (*record)[passLeft] = result;
    }
    else
    {
      if (debug) std::cerr << "not a checkmate for less passLeft\n"
			   << result << "\n";
      result = ProofDisproof::NoCheckmate();
    }
    return;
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
  }
  else
  {
    if (debug) std::cerr << best_move
			 <<"\n";
    /* 少なくとも simulation は失敗した */
    ntesuki_assert(result.isCheckmateFail());
  }
  return;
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
    return;
  }

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    return;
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
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    return;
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
    return;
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
      return;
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
      return;
    }
    else
    {
      /*
       * ここで、受け方が反撃の即詰がないか調べる
       */
      Move attack_back;
      AttackOracleAges oracle_age;
      bool checkmate = checkmate_searcher.
	template isWinningState<P>(1000000, state, path,
				   attack_back, oracle_age);
      if (checkmate)
      {
	result = ProofDisproof::AttackBack();
	(*record)[passLeft] = result;
	if (debug) std::cerr << "\nattack back\n";
	return;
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
      PdNtesukiRecord *record_child =
	table.find(key_pass, Position::STAND());
      assert ((!record_child) ||
	      (!record_child->isVisited()));
      PdNtesukiRecord *record_child_orig =
	table.find(key_pass_orig, Position::STAND());
      ntesuki_assert (record_child_orig);
#endif

      {
	PdNtesukiRecord *record_orig =
	  table.find(key_pass_orig, Position::STAND());
	
	ntesuki_assert(record_orig);
	ntesuki_assert(record_orig->getBestMove() != Move::INVALID());
	ntesuki_assert((*record_orig)[passLeft - 1].isCheckmateSuccess());
      }

      DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							      key_pass,
							      key_pass_orig,
							      passLeft - 1,
							      distance + 1);
      ApplyMoveWithPath<P>::doUndoMoveOrPass(state, path, pass, helper);
    }

    if (result.isCheckmateFail())
    {
      if (debug) std::cerr << "(no valid pass any more)\n";
      return;
    }
    assert(result.isCheckmateSuccess());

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
      return;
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
      return;
    }

    const HashKey key_child =
      key.newHashWithMove(moves[i]);
    const HashKey key_child_orig =
      key_orig.newHashWithMove(moves[i]);
	  
    {
      PdNtesukiRecord *record_orig =
	table.find(key_child_orig, Position::STAND());
	
      ntesuki_assert(record_orig);
      ntesuki_assert(record_orig->getBestMove() != Move::INVALID());
      ntesuki_assert((*record_orig)[passLeft].isCheckmateSuccess());
    }
    DefenseHelperProof<NtesukiSimulationSearcher, P> helper(this,
							    key_child,
							    key_child_orig,
							    passLeft,
							    distance + 1);
    ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
    if (result.isCheckmateFail())
    {
      if (debug) std::cerr << moves[i] <<"\n";
      return;
    }
  }
  (*record)[passLeft] = result;
  assert(result.isCheckmateSuccess());
  return;
}
/*======================================================================
 * Disproof
 *======================================================================
 */

template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <Player P>
void
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
attackForDisproof(const HashKey& key,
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

  /* 攻撃側に王手がかかっていないか調べる */
  const Position defenseKingPosition 
    = state.template getKingPosition<PlayerTraits<P>::opponent>();
  const bool invalidDefense
    = state.hasEffectBy(P, defenseKingPosition);

  if (invalidDefense)
  {
    result = ProofDisproof::Checkmate();
    (*record)[passLeft] = result;
    return;
  }


  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    (*record)[passLeft] = result;
    return;
  }
#if 0
  std::cerr << "in attack\t" << passLeft << "\n"
	    << key << "\n--> "
	    << key_orig << " <--\n";
#endif
  ntesuki_assert(record_orig);

  if (!(*record_orig)[passLeft].isCheckmateFail())
  {
    /* ここに来るのはたいていバグ．
     * 正常なシミュレーションで来るケース：
     *  - 前回 loop で disproof されたのが，今回は loop にならない
     *
     * TODO きちんと検証できるようにする
     */
    result = ProofDisproof::Checkmate();
    return;
  }
  //ntesuki_assert((*record_orig)[passLeft].isCheckmateFail());

  PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
				       __LINE__, state);

  record->distance =
    (distance < record->distance) ? distance : record->distance;

  /* n が少ないときの結果を確定 */
  if (passLeft > 0)
  {
    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					     __LINE__, state);
    attackForDisproof<P>(key, key_orig, passLeft - 1, distance);

    result = (*record)[passLeft - 1];
    if (!result.isCheckmateFail())
    {
      (*record)[passLeft] = result;
      return;
    }
  }

  MoveVector moves;
  MoveVector moves_orig;
  GetAttackMoves gam;

  if (0 == passLeft)
  {
    if (record->moves_checkmate.empty())
      gam.template generate<P>(static_cast<const NumEffectState&>(state),
			       record->moves_checkmate, Position::STAND(), 0);
    moves = record->moves_checkmate;
    moves_orig = record_orig->moves_checkmate;
  }
  else
  {
    if (record->moves_ntesuki.empty())
      gam.template generate<P>(static_cast<const NumEffectState&>(state),
			       record->moves_ntesuki, Position::STAND(), passLeft);
    moves = record->moves_ntesuki;
    moves_orig = record_orig->moves_ntesuki;
  }

  /* 攻める手の実行
   */
  for (size_t i = 0; i < moves.size(); ++i)
  {
    if (!find_move(moves[i], moves_orig))
    {
      result = ProofDisproof::Checkmate();
      return;
    }
    const HashKey key_child =
      key.newHashWithMove(moves[i]);
    const HashKey key_child_orig =
      key_orig.newHashWithMove(moves[i]);
	  
    AttackHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
							      key_child,
							      key_child_orig,
							      passLeft,
							      distance + 1);
    ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
    if (result.isCheckmateSuccess())
    {
      if (debug) std::cerr << moves[i] <<"\n";
      return;
    }
  }
  result = ProofDisproof::NoCheckmate();
  (*record)[passLeft] = result;
  return;
}

template <typename State,
	  typename GetAttackMoves,
	  typename GetDefenseMoves>
template <Player P>
void
NtesukiSimulationSearcher<State, GetAttackMoves, GetDefenseMoves>::
defenseForDisproof(const HashKey& key,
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
  /* defense で元のシナリオにない手があった */
  if (!record_orig)
  {
    result = ProofDisproof::Checkmate();
    if (debug) std::cerr << "\nno such move in original scenario\n";
    return;
  }
  /* 元のシナリオが間違っている */
  if (!(*record_orig)[passLeft].isCheckmateFail())
  {
    result = ProofDisproof::Checkmate();
    if (debug) std::cerr << "\n!!BUG!! original scenario corrupt\n";
    return;
  }

  if (record->isVisited())
  {
    result = ProofDisproof::LoopDetection();
    return;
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
    if (debug) std::cerr << "\nnot a safe attack any more\n";
    return;
  }

  /* n が少ないときの結果を確定 */
  if (passLeft > 0)
  {
    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
					     __LINE__, state);
    defenseForDisproof<P>(key, key_orig,
			  passLeft - 1, distance, last_to);
	    
    if (result.isCheckmateSuccess())
    {
      return;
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
      return;
    }

    const HashKey key_child =
      key.newHashWithMove(best_move);
    const HashKey key_child_orig =
      key_orig.newHashWithMove(best_move);

#if 0
    std::cerr << "\nbestMove\t" << best_move << "\n"
	      << (*record_orig)[passLeft] << "\n"
	      << key << "\n--> "
	      << key_orig << " <--\n";
#endif
    DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
							       key_child,
							       key_child_orig,
							       passLeft,
							       distance + 1);
    ApplyMoveWithPath<P>::doUndoMove(state, path, best_move, helper);

    if (result.isCheckmateFail())
    {
      result = ProofDisproof::NoCheckmate();
      (*record)[passLeft] = result;
#if 0
	std::cerr << "\nsimulation(doundo)\t" << state.getHash() << "\n";
#endif
      record->setBestMove(best_move);
      return;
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
#if 0
    std::cerr << "\nNo bestMove\n"
	      << (*record_orig)[passLeft] << "\n"
	      << key << "\n--> "
	      << key_orig << " <--\n";
#endif
    /* ここで、受け方が反撃の即詰がないか調べる
     */
    {
      Move attack_back;
      AttackOracleAges oracle_age;
      bool checkmate = checkmate_searcher.
	template isWinningState<P>(1000000, state, path,
				   attack_back, oracle_age);
      if (checkmate)
      {
	result = ProofDisproof::AttackBack();
	(*record)[passLeft] = result;
#if 0
	std::cerr << "\nsimulation(ab)\t" << state.getHash() << "\n";
#endif
	record->setBestMove(Move::INVALID());
	return;
      }
    }
    /* パスを試してみる
     */
    if (0 > passLeft)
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
      assert ((!record_child) ||
	      (!record_child->isVisited()));
      
      DefenseHelperDisproof<NtesukiSimulationSearcher, P> helper(this,
								 key_pass,
								 key_pass_orig,
								 passLeft - 1,
								 distance + 1);
      ApplyMoveWithPath<P>::doUndoMove(state, path, pass, helper);
      
      //成功
      if (result.isCheckmateFail())
      {
	result = ProofDisproof::NoCheckmate();
	(*record)[passLeft] = result;
#if 0
	std::cerr << "\nsimulation(pass)\t" << state.getHash() << "\n";
#endif
	record->setBestMove(pass);
	return;
      }
    }

    //Pass も AttackBack も失敗
    result = ProofDisproof::Checkmate();
    return;
  }
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
