/* dfpnnteskiSimulation.h
 */
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/apply_move/applyMoveWithPath.h"

#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/dominanceTable.h"

namespace osl
{
  namespace ntesuki
  {
    template <typename State,
	      typename GetAttackMoves,
	      typename GetDefenseMoves>
    class
    NtesukiSimulationSearcher
    {
      /** 現在までに何ノード読んだか */
      unsigned int node_count;
      /** 経過をどこまで表示するか */
      bool verbose;
      bool debug;

      typedef DualCheckmateSearcher<State, DominanceTable> check_t;
      PathEncoding path;
      PdNtesukiResult result;
      State& state;
      PdNtesukiTable& table;
      check_t& checkmate_searcher;

      /*
       * helpers
       */
      template <class Searcher, Player P>
      class AttackHelper
      {
	Searcher* searcher;
	HashKey key, key_orig;
	unsigned int passLeft;
	unsigned short distance;

      public:
	AttackHelper(Searcher* searcher,
		     HashKey key,
		     HashKey key_orig,
		     unsigned int passLeft,
		     unsigned short distance)
	  : searcher(searcher), key(key), key_orig(key_orig),
	    passLeft(passLeft), distance(distance)
	{}

	void operator()(Position p)
	{
	  (*searcher).template defense<PlayerTraits<P>::opponent>
	    (key, key_orig, passLeft, distance, p);
	}
      };
      
      template <class Searcher, Player P>
      class DefenseHelper
      {
	Searcher* searcher;
	HashKey key, key_orig;
	unsigned int passLeft;
	unsigned short distance;

      public:
	DefenseHelper(Searcher* searcher,
		      HashKey key,
		      HashKey key_orig,
		      unsigned int passLeft,
		      unsigned short distance)
	  : searcher(searcher), key(key), key_orig(key_orig),
	    passLeft(passLeft), distance(distance)
	{}

	
	void operator()(Position p)
	{
	  (*searcher).template attack<PlayerTraits<P>::opponent>
	    (key, key_orig, passLeft, distance);
	}
      };

    public:
      NtesukiSimulationSearcher(State& state,
				PdNtesukiTable& table,
				check_t& checkmate_searcher,
				bool verbose = false)
	: verbose(verbose),
	  debug(false),
	  state(state),
	  table(table),
	  checkmate_searcher(checkmate_searcher)
      {
      }

      ~NtesukiSimulationSearcher()
      {
	if (debug)
	  std::cerr << "dfpnNteskiSimulation:\t("
		    << node_count
		    << ")" << std::endl;
      }

      template <Player P>
      void
      attack(const HashKey& key,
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

	/* defense で元のシナリオにない手があった */
	if (!record_orig || record_orig->bestMove == Move::PASS())
	{
	  result = ProofDisproof::NoCheckmate();
	  if (debug) std::cerr << "\nno such move in original scenario\n";
	  return;
	}
	/* 元のシナリオが間違っている */
	if (!(*record_orig)[passLeft].isCheckmateSuccess())
	{
	  if (0 == passLeft)
	  {
	    result = ProofDisproof::NoCheckmate();
	    if (debug) std::cerr << "\n!!BUG!! original scenario corrupt\n";
	    return;
	  }
	  else
	  {
	    attack<P>(key, key_orig, passLeft - 1, distance);
	    if ((*record)[passLeft - 1].isCheckmateSuccess())
	    {
	      (*record)[passLeft] = (*record)[passLeft - 1];
	    }
	    return;
	  }
	}

	Move best_move = record_orig->bestMove;
	/* invalid move となってしまった */
	if (!state.template isAlmostValidMove<false>(best_move))
	{
	  result = ProofDisproof::NoCheckmate();
	  if (debug) std::cerr << "\nnow invalid move"
				 << best_move << "\n";
	  return;
	}
	
	//ntesuki_assert (record_orig);
	//ntesuki_assert (record_orig->bestMove != Move::PASS())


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
	  attack<P>(key, key_orig, passLeft - 1, distance);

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

	AttackHelper<NtesukiSimulationSearcher, P> helper(this,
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
	  record->bestMove = best_move;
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

      /**
       * 防御に関する計算
       */
      template <Player P>
      void
      defense(const HashKey& key,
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
	  defense<P>(key, key_orig,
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

	/**
	 * 守り側の手を生成する
	 *  - 王手がかかっているか調べる(王手がかかっていた場合には逃げる手を生成する)
	 *  - そうでないなら，通常の手生成を行う
	 */
	MoveVector moves;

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
	    //パスをしてみる
	    /*
	     * ここで、受け方が反撃の即詰がないか調べる
	     */
	    Move attack_back;
	    unsigned short oracle_age = 0;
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

	    const HashKey key_pass =
	      key.newHashWithMove(Move::PASS());
	    const HashKey key_pass_orig =
	      key_orig.newHashWithMove(Move::PASS());

#ifndef NDEBUG
	    PdNtesukiRecord *record_child =
	      table.find(key_pass, Position::STAND());
#endif
	    assert ((!record_child) ||
		    (!record_child->isVisited()));

	    state.changeTurn();
	    path.pushMove(Move::PASS());
	    attack<PlayerTraits<P>::opponent>(key_pass,
					      key_pass_orig,
					      passLeft - 1,
					      distance + 1);
	    path.popMove(Move::PASS());
	    state.changeTurn();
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
	  const HashKey key_child =
	    key.newHashWithMove(moves[i]);
	  const HashKey key_child_orig =
	    key_orig.newHashWithMove(moves[i]);
	  
	  DefenseHelper<NtesukiSimulationSearcher, P> helper(this,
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

      /**
       * 
       */
      template <Player P>
      bool
      startFromAttack(const HashKey& key,
		      const HashKey& key_orig,
		      const unsigned int passLeft,
		      unsigned short distance)
      {
	attack<P>(key, key_orig, passLeft, distance);
	return result.isCheckmateSuccess();
      }

      /**
       * Start simulation, P as Attacker.
       * @return true, if the simulation succeeds
       */
      template <Player P>
      bool
      startFromDefense(const HashKey& key,
		       const HashKey& key_orig,
		       const unsigned int passLeft,
		       unsigned short distance)
      {
	defense<PlayerTraits<P>::opponent>(key, key_orig, passLeft, distance);
	return result.isCheckmateSuccess();
      }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
