/* dfpnNtesuki.h
 */
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/ntesuki/ntesukiExceptions.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/checkmateRecorder.h"

#include "osl/record/csaString.h"

#include "helper.h"

#include "osl/checkmate/dualCheckmateSearcher.h"
#include "osl/checkmate/dominanceTable.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sstream>

#define NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT 1
//#define GHI
//#define GHI0

namespace osl
{
  namespace ntesuki
  {

#ifndef NDEBUG
#define ntesuki_assert(assertion) \
if (!(assertion))\
 throw DfpnError("assertion failed", __FILE__, __LINE__);
#else
#define ntesuki_assert(assertion)
#endif

    template <typename State,
	      typename GetAttackMoves,
	      typename GetDefenseMoves>
    class
    DfpnNtesukiSearcher
    {
      State& state;
      /** 現在までに何ノード読んだか */
      unsigned int node_count;
      /** 最大何ノードまで読むか */
      unsigned int read_node_limit;

      /** root node の何手すきを調べているのか */
      unsigned int passLimit;
      /** 現在何手すきの探索であるか */
      unsigned int  passCount;

      /** root node で最大何手すきを調べるのか */
      unsigned int maxPass;
      
      /** 経過をどこまで表示するか */
      bool verbose;
      
      PathEncoding path;
      PdNtesukiResult result;
      PdNtesukiTable table;
#if NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT
      //DualCheckmateSearcher<State ,DominanceTable> checkmate_searcher;
#endif
    public:
      static const int NtesukiNotFound = -1;
      static const unsigned int INITIAL_PROOF_LIMIT =
      ProofDisproof::PROOF_LIMIT - 1;
      static const unsigned int INITIAL_DISPROOF_LIMIT =
      ProofDisproof::DISPROOF_LIMIT - 1;

      DfpnNtesukiSearcher(State& state,
			  unsigned int table_limit,
			  bool verbose,
			  int maxPass = PdNtesukiRecord::SIZE)
	: state(state), node_count(0), passCount (0),
	  maxPass(maxPass),  verbose(verbose),
	  path(state.getTurn()), table(table_limit, verbose)
#if NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT
	//,checkmate_searcher(10000, verbose)
#endif
      {
      }

      /**
       * 初めて訪ずれた攻撃側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void
      setUpAttackNode(PdNtesukiRecord *record, int passLeft, Position last_to)
      {
	record->setPath(path);
 	GetAttackMoves gam;
	if (0 == passLeft)
	  gam.template generate<P>(static_cast<const NumEffectState&>(state),
				   record->moves_checkmate, last_to, 0);
	else
	  gam.template generate<P>(static_cast<const NumEffectState&>(state),
				   record->moves_ntesuki, last_to, passLeft);
      }

      /**
       * 攻撃側の処理
       */
      template <Player P>
      void
      attack(unsigned int proofLimit, unsigned int disproofLimit,
	     const unsigned int passLeft, Position last_to, unsigned short distance)
      {

	++node_count;
	if (node_count > read_node_limit)
	{
	  throw ReadNodeLimit();
	}

	ntesuki_assert(P == state.getTurn());
	ntesuki_assert (proofLimit < ProofDisproof::PROOF_LIMIT);
	ntesuki_assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);

	PdNtesukiRecord *record = table.allocate(state.getHash(), last_to, distance);
	ntesuki_assert (!record->isVisited());
	PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
					     __LINE__, state);
	ntesuki_assert (record->isVisited());
	record->distance = distance < record->distance ? distance : record->distance;

	if (((*record)[passLeft].proof() >= proofLimit)
	    || ((*record)[passLeft].disproof() >= disproofLimit))
	{
	  result = (*record)[passLeft];
	  return;
	}

	/* 結果を Hash に格納
	 */
	result = ProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  if (proofLimit >= (*record)[passLeft - 1].proof() ||
	      (disproofLimit >= (*record)[passLeft - 1].disproof()))
	  {
	    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
						     __LINE__, state);
	    attack<P>(proofLimit, disproofLimit, passLeft - 1, last_to, distance);
	  }
	  
	  if ((*record)[passLeft - 1].isCheckmateSuccess())
	  {
	    result = (*record)[passLeft - 1];
	    (*record)[passLeft] = result;
	    return;
	  }
	}
	/**
	 * 攻め手の生成
	 * - 与えられた Move Generator で 手生成
	 */
	if (record->needMoveGeneration(passLeft))
	{
	  setUpAttackNode<P>(record, passLeft, last_to);
	}
	MoveVector& moves = (0 == passLeft) ?
	  record->moves_checkmate : record->moves_ntesuki;

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = ProofDisproof::NoCheckmate();
	  (*record)[passLeft] = result;
	  return;
	}

	const HashKey curHashKey = state.getHash();
	ntesuki_assert (record->isVisited());

	ntesuki_assert(!moves.empty());
	/*
	 * 攻める手の実行
	 */
	for (;;)
	{
	  ntesuki_assert (record->isVisited());
	  unsigned int min_proof = ProofDisproof::BigProofNumber,
	    sum_disproof = 0,	//for non-old children
	    max_disproof = 0;	//for old children
	  unsigned int proof_child = ProofDisproof::BigProofNumber,
	    proof_child2   = ProofDisproof::BigProofNumber,
	    disproof_child = ProofDisproof::BigProofNumber;
	  record->bestMove = Move::PASS();

	  /* min_proof, sum_disproof, selectChild
	   */
	  bool loop = false;
	  unsigned short min_old_child_age = SHRT_MAX;

	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int proof = 1;
	    unsigned int disproof = 1;

	    bool is_old = false;

	    PdNtesukiRecord *record_child =
	      table.find(curHashKey.newHashWithMove(moves[i]), moves[i].to());

	    if (record_child)
	    {
	      if (record_child->isVisited())
	      {
		/* ループ発見 */
		loop = true;
		continue;
	      }
	      else if((*record_child)[passLeft].isPawnDropFoul(moves[i]))
	      {
		continue;
	      }

	      proof = (*record_child)[passLeft].proof();
	      disproof = (*record_child)[passLeft].disproof();

	      if (0 == disproof)//不詰み
	      {
		assert(proof >= ProofDisproof::PROOF_LIMIT);
		continue;
	      }
	      else if (0 == proof)//詰み
	      {
		assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
		result = ProofDisproof::Checkmate();
		(*record)[passLeft] = result;
		return;
	      }

	      ntesuki_assert(INITIAL_DISPROOF_LIMIT <= disproof ^ proof != 0);
	      is_old = (record_child->distance <= record->distance);
	    }

	    min_proof = std::min(proof, min_proof);

	    if (!is_old)
	    {
	      sum_disproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					       disproof, sum_disproof);
	    }
	    else
	    {
	      max_disproof = std::max(disproof, max_disproof);

	      ntesuki_assert(disproof != 0);
	      min_old_child_age = std::min(record_child->distance, min_old_child_age);
	    }

	    if (proof < proof_child)
	    {
	      record->bestMove = moves[i];
	      proof_child2 = proof_child;
	      proof_child = proof;
	      disproof_child = disproof;
	    }
	    else if (proof < proof_child2)
	    {
	      proof_child2 = proof;
	    }
	  }//selectChild

	  if (record->bestMove == Move::PASS())
	  {
	    if (loop) /* ループがあった */
	    {
	      result = ProofDisproof::LoopDetection();
	      (*record)[passLeft] = result;
	      return;
	    }
	    else /* 打ち歩詰めしかない */
	    {
	      result = ProofDisproof::NoCheckmate();
	      (*record)[passLeft] = result;
	      return;
	    }
	  }

	  ntesuki_assert((min_proof != 0)  ^
			 (sum_disproof >= ProofDisproof::DISPROOF_LIMIT));

	  if (0 == sum_disproof)/* we only have older children */
	  {
	    sum_disproof = max_disproof;
	    record->distance = min_old_child_age;
	  }


	  if ((proofLimit <= min_proof) ||
	      (disproofLimit <= sum_disproof))
	  {
	    result = ProofDisproof(min_proof, sum_disproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proof_child = std::min(proofLimit, proof_child2 + 1);
	  ntesuki_assert (disproofLimit > sum_disproof);// disproof_child
	  disproof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					     disproofLimit, disproof_child) - sum_disproof;


	  AttackHelper<DfpnNtesukiSearcher, P> helper(this,
						      proof_child,
						      disproof_child,
						      passLeft,
						      distance + 1);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, record->bestMove, helper);
	  if (result.isPawnDropFoul(record->bestMove))
	  {
	    result = ProofDisproof::PawnCheckmate();
	  }
	  else if (result.isCheckmateSuccess())
	  {
	    result = ProofDisproof::Checkmate();
	    (*record)[passLeft] = result;
	    return;
	  }
	  ntesuki_assert (record->isVisited());
	}
      }

      /**
       * 初めて訪ずれた防御側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void
      setUpDefenseNode(PdNtesukiRecord *record, int passLeft, Position last_to)
      {
	record->setPath(path);
	if (0 == passLeft)
	{
	  GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),
				       record->moves_checkmate);
	}
	else
	{
	  GetDefenseMoves gdm;
	  gdm.template generate<P>(static_cast<const NumEffectState&>(state),
				   record->moves_ntesuki, last_to);
	}
      }

      /**
       * 防御に関する計算
       */
      template <Player P>
      void
      defense(unsigned int proofLimit, unsigned int disproofLimit,
	      unsigned int passLeft, Position last_to, unsigned short distance)
      {

	++node_count;
	if (node_count > read_node_limit)
	{
	  throw ReadNodeLimit();
	}

	ntesuki_assert(P == state.getTurn());
	ntesuki_assert (proofLimit    < ProofDisproof::PROOF_LIMIT);
	ntesuki_assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);

	PdNtesukiRecord* record = table.allocate(state.getHash(), last_to, distance);
	ntesuki_assert (!record->isVisited());
	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
	ntesuki_assert (record->isVisited());

	record->distance = distance < record->distance ? distance : record->distance;

	/* 攻撃側に王手がかかっていないか調べる
	 */
	const Position attackKingPosition 
	  = state.template getKingPosition<PlayerTraits<P>::opponent>();
	const bool invalidAttack
	  = state.hasEffectBy(P, attackKingPosition);

	if (invalidAttack)
	{
	  result =  ProofDisproof::NoCheckmate();
	  (*record)[passLeft] = result;
	  return;
	}

	if (((*record)[passLeft].proof() >= proofLimit)
	    || ((*record)[passLeft].disproof() >= disproofLimit))
	{
	  result = (*record)[passLeft];
	  ntesuki_assert (record->isVisited());
	  return;
	}

	result = ProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  if (proofLimit >= ((*record)[passLeft - 1].proof()) ||
	      (disproofLimit >= (*record)[passLeft - 1].disproof()))
	  {
	    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
						     __LINE__, state);
	    defense<P>(proofLimit, disproofLimit, passLeft - 1, last_to, distance);
	  }
	    
	  if ((*record)[passLeft - 1].isCheckmateSuccess())
	  {
#if 0 //NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT
	    DualCheckmateSearcher<State ,DominanceTable> checkmate_searcher(10000, false);
	    /*
	     * ここで、受け方が反撃の即詰がないか調べる
	     */
	    Move attack_back;
	    bool checkmate = checkmate_searcher.
	      //template isWinningState<P>(100000, state, path, attack_back, record->distance);
	      template isWinningStateSlow(100000, state, path, attack_back);
	    if (checkmate)
	    {
	      result = ProofDisproof::AttackBack();
	      (*record)[passLeft] = result;
	      return;
	    }
#endif  /* NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT */
	    result = (*record)[passLeft - 1];
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }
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
	    setUpDefenseNode<P>(record, 0, last_to);
	  }
	  moves = record->moves_checkmate;

	  if (moves.empty())
	  {
	    result = ProofDisproof::NoEscape();
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }
	}
	//王手のかかっていない局面
	else// !underAttack
	{
	  //パスができるか確認
	  //できないのなら、ここは必死 (n), n > 0 ではない
	  if (0 == passLeft)
	  {
	    //パスできない! → 攻撃は失敗
	    result = ProofDisproof::NoCheckmate();
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }
	  else //パスをしてみる
	  {
	    state.changeTurn();
	    /* ループを見つける
	     */
	    PdNtesukiRecord *record_child =
	      table.find(state.getHash(), Position::STAND());

	    if (record_child &&
		record_child->isVisited())
	    {
	      result = ProofDisproof::LoopDetection();
	      (*record)[passLeft] = result;
	      state.changeTurn();
	      ntesuki_assert (record->isVisited());
	      return;
	    }
	    path.pushMove(Move::PASS());
	    passCount++;
	    attack<PlayerTraits<P>::opponent>(proofLimit,
					      disproofLimit,
					      passLeft - 1,
					      Position::STAND(),
					      distance + 1);
	    passCount--;
	    path.popMove(Move::PASS());
	    state.changeTurn();
	  }

	  if (!result.isCheckmateSuccess())
	  {
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }

	  if (record->needMoveGeneration(1))
	  {
	    setUpDefenseNode<P>(record, 1, last_to);
	  }
	  moves = record->moves_ntesuki;

	  if (moves.empty())
	  {
	    /*
	     * 反撃の手がない状態(反撃の手が足りないだけのことが多い)
	     */
#if NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT
	    /*
	     * ここで、受け方が反撃の即詰がないか調べる
	     */
	    DualCheckmateSearcher<State ,DominanceTable> checkmate_searcher(10000, false);
	    Move attack_back;
	    bool checkmate = checkmate_searcher.
	      //template isWinningState<P>(100000, state, path, attack_back, record->distance);
	      template isWinningStateSlow(100000, state, path, attack_back);
	    //DEBUG-------------------->
	    if (0 && (distance == 1 || record->distance == 1))
	    {
	      std::cerr << "\n" << distance << "\t" << record->distance << "\n"
			<< state
			<< "result\t" << checkmate;
	    }
	    //<--------------------DEBUG
	    if (checkmate)
	    {
	      result = ProofDisproof::AttackBack();
	      (*record)[passLeft] = result;
	      return;
	    }
#endif  /* NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT */
	    result = ProofDisproof::Checkmate();
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }
	}

	ntesuki_assert(!moves.empty());
	/*
	 * 受ける手の実行
	 */
	const HashKey curHashKey = state.getHash();
	for (;;)
	{
	  unsigned int min_disproof = ProofDisproof::BigProofNumber,
	    sum_proof = 0,	//for non-old children
	    max_proof = 0;	//for old children
	  unsigned int disproof_child = ProofDisproof::BigProofNumber,
	    disproof_child2 = ProofDisproof::BigProofNumber,
	    proof_child     = ProofDisproof::BigProofNumber;
	  record->bestMove = Move::PASS();

	  /* min_disproof, sum_proof, selectChild を実行
	   */
	  unsigned short min_old_child_age = SHRT_MAX;

	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int proof = 1;
	    unsigned int disproof = 1;

	    bool is_old = false;

	    PdNtesukiRecord *record_child =
	      table.find(curHashKey.newHashWithMove(moves[i]), moves[i].to());

	    if (record_child)
	    {
	      if (record_child->isVisited())
	      {
		/* ループ発見 */
		result = ProofDisproof::LoopDetection();
		(*record)[passLeft] = result;
		ntesuki_assert (record->isVisited());
		return;
	      }

	      proof    = (*record_child)[passLeft].proof();
	      disproof = (*record_child)[passLeft].disproof();
	      if (0 == proof)//詰み
	      {
		assert(disproof >= ProofDisproof::DISPROOF_LIMIT);
		continue;
	      }
	      else if (0 == disproof)//不詰み
	      {
		assert(proof >= ProofDisproof::PROOF_LIMIT);
		result = (*record_child)[passLeft];
		(*record)[passLeft] = result;
		return;
	      }

	      ntesuki_assert(INITIAL_PROOF_LIMIT <= proof ^ disproof != 0);
	      is_old = (record_child->distance <= record->distance);
	    }

	    min_disproof = std::min (disproof, min_disproof);

	    if (!is_old)
	    {
	      sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
					    proof, sum_proof);
	    }
	    else
	    {
	      max_proof = std::max(proof, max_proof);

	      ntesuki_assert(proof != 0);
	      min_old_child_age = std::min(record_child->distance, min_old_child_age);
	    }

	    if (disproof < disproof_child)
	    {
	      record->bestMove = moves[i];
	      disproof_child2 = disproof_child;
	      disproof_child = disproof;
	      proof_child = proof;
	    }
	    else if (disproof < disproof_child2)
	    {
	      disproof_child2 = disproof;
	    }
	  }//selectChild

	  if (record->bestMove == Move::PASS())
	  {
#if NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT
	    /*
	     * ここで、受け方が反撃の即詰がないか調べる
	     */
	    DualCheckmateSearcher<State ,DominanceTable> checkmate_searcher(10000, false);
	    Move attack_back;
	    bool checkmate = checkmate_searcher.
	      template isWinningStateSlow(100000, state, path, attack_back);
	    //template isWinningState<P>(100000, state, path, attack_back, record->distance);
	    //DEBUG-------------------->
	    if (0 &&(distance == 1 || record->distance == 1))
	    {
	      std::cerr << "\n" << distance << "\t" << record->distance << "\n"
			<< state
			<< "result\t" << checkmate;
	    }
	    //<--------------------DEBUG
	    if (checkmate)
	    {
	      result = ProofDisproof::AttackBack();
	      (*record)[passLeft] = result;
	      return;
	    }
#endif  /* NTESUKI_CHECK_FOR_CHECKMATES_BY_OPPONENT */
	    result = ProofDisproof::Checkmate();
	    (*record)[passLeft] = result;
	    return;
	  }

	  ntesuki_assert((min_disproof != 0)  ^
			 (sum_proof >= ProofDisproof::PROOF_LIMIT));

	  if (0 == sum_proof)/* we only have older children */
	  {
	    sum_proof = max_proof;
	    record->distance = min_old_child_age;
	  }

	  if ((disproofLimit <= min_disproof) ||
	      (proofLimit <= sum_proof))
	  {
	    result = ProofDisproof(sum_proof, min_disproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proof_child = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
					  proofLimit, proof_child) - sum_proof;
	  ntesuki_assert (proofLimit > sum_proof);// disproof_child
	  disproof_child = std::min(disproofLimit, disproof_child2 + 1);

	  DefenseHelper<DfpnNtesukiSearcher, P> helper(this,
						       proof_child,
						       disproof_child,
						       passLeft,
						       distance + 1);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, record->bestMove, helper);
	  if (result.isCheckmateFail())
	  {
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }
	}
      }
      
      template <Player P>
      int
      search()
      {
	PdNtesukiRecord* record =
	  table.allocate(state.getHash(), Position::STAND(), 0);//the root node
	result = ProofDisproof::Bottom();

	for (passLimit = 0;
	     !result.isCheckmateSuccess()
	       && passLimit < maxPass;
	     ++passLimit)
	{
	  if (verbose) std::cerr << "passlimit\t" << passLimit << "...";
	  ntesuki_assert (!record->isVisited());
	  if (P == state.getTurn())
	  {
	    attack<P>(INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
		      passLimit, Position::STAND(), 0);
	  }
	  else//P != state.getTurn()
	  {
	    defense<PlayerTraits<P>::opponent >(ProofDisproof::PROOF_LIMIT / 4 - 1,
						ProofDisproof::DISPROOF_LIMIT / 4 - 1,
						passLimit, Position::STAND(), 0);
	  }
	  if (verbose) std::cerr << result << std::endl;
	  if (result.isCheckmateSuccess()) return passLimit;

	  ntesuki_assert(result.isCheckmateFail());
	}//for
	ntesuki_assert(passLimit == maxPass);

	return NtesukiNotFound;
      }
      
      int
      searchSlow(Player P, int rnl = 160000)
      {
	read_node_limit = rnl;
	if (P == BLACK)
	  return search<BLACK>();
	else
	  return search<WHITE>();
      }

      int getNodeCount() const { return node_count; }
      PdNtesukiTable const& getTable() const { return table; }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
