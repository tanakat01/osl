/* dfpnNtesukiNopass.h
 */
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/move_classifier/check.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/checkmateRecorder.h"
#include "helper.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

#define DFPN_NTESUKI_NOPASS_DEBUG 0

namespace osl
{
  namespace ntesuki
  {
#ifndef READ_NODE_LIMIT
#define READ_NODE_LIMIT
    struct ReadNodeLimit : std::runtime_error
    {
      ReadNodeLimit() : std::runtime_error("read node limit")
      {
      }
    };
#endif
    /**
     * パスを考えるかわりに「王手ではない手はパスと同じ」と考えて探索する.
     *
     * パスに対する受けの手が、全然受けになっていない手しか生成されなかった場合、
     * 現在の状態を良い方に過って評価する可能性があるため.
     */
    template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
    class
    DfpnNtesukiNopassSearcher
    {
      State& state;
      unsigned int nodeCount, nodeLimit;
      unsigned int depthLimit, passLimit;
      unsigned int readNodeLimit;
      bool verbose;
      unsigned int maxPass, passCount;
      
      PathEncoding path;
      PdNtesukiResult result;
      PdNtesukiTable table;
    public:
      static const int NtesukiNotFound = -1;

      /**
       * コンストラクタ
       */
      DfpnNtesukiNopassSearcher(State& state,
				unsigned int nodeLimit,
				bool verbose,
				int maxPass = PdNtesukiRecord::SIZE)
	: state(state), nodeCount(0), nodeLimit(nodeLimit),
	  verbose(verbose), maxPass(maxPass), passCount (0),
	  path(state.getTurn()), table(nodeLimit, verbose)
      {
      }

      /**
       * 攻撃ノードで呼ばれる関数.
       */
      template <Player P>
      void
      attack(unsigned int proofLimit,
	     unsigned int disproofLimit,
	     const unsigned int passLeft,
	     Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit    < ProofDisproof::PROOF_LIMIT);
	assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);
	++nodeCount;
	if (nodeCount > readNodeLimit) throw ReadNodeLimit();

	PdNtesukiRecord *record = table.allocate(state.getHash());
	assert (!record->isVisited());
#if DFPN_NTESUKI_NOPASS_DEBUG
	std::cerr << "\nattack\n"
		  << lastTo << "\t"
		  << (*record)[passLeft] << "\t"
		  << proofLimit << "\t"
		  << disproofLimit << "\t"
		  << path.getDepth() << "\t"
		  << passLeft << "\n"
		  << state;
#endif
	PdNtesukiRecord::VisitLock visitLock(record,
					     __FILE__, __LINE__,
					     state);
	if (((*record)[passLeft].proof() >= proofLimit)
	    || ((*record)[passLeft].disproof() >= disproofLimit))
	{
	  return;
	}

	/* 結果を Hash に格納
	 */
	result = ProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  if (proofLimit >= ((*record)[passLeft - 1].proof()) ||
	      (disproofLimit >= (*record)[passLeft - 1].disproof()))
	  {
	    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__, __LINE__, state);
	    attack<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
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
	MoveVector moves;

	GetAttackMoves gam;
	gam.template generate<P>(static_cast<const NumEffectState&>(state),
				 moves, lastTo, passLeft);

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = ProofDisproof::NoCheckmate();
	  (*record)[passLeft] = result;
	  return;
	}
	const HashKey curHashKey = state.getHash();

	assert(!moves.empty());
	for (;;)
	{
	  assert (record->isVisited());
	  unsigned int minProof = ProofDisproof::BigProofNumber, sumDisproof = 0;
	  unsigned int proofChild = ProofDisproof::BigProofNumber,
	    proofChild2   = ProofDisproof::BigProofNumber,
	    disproofChild = ProofDisproof::BigProofNumber;
	  Move bestMove = Move::PASS();

	  /* minProof, sumDisproof, selectChild
	   */
	  bool loop = false;
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int curProof = 1;
	    unsigned int curDisproof = 1;

	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]));
	    if (childRecord)
	    {
	      if (childRecord->isVisited())
	      {
		loop = true;
		continue; /* ループ発見 : この先は読まず */
	      }
	      else if((*childRecord)[passLeft].isPawnDropFoul(moves[i]))
	      {
		continue;
	      }

	      const Move m = moves[i];
	      if (move_classifier::Check<P>::isMember(state,
						      m.ptype(),
						      m.from(),
						      m.to()))
	      {
		curProof    = (*childRecord)[passLeft].proof();
		curDisproof = (*childRecord)[passLeft].disproof();
	      }
	      else
	      {
		assert(passLeft);
		curProof    = (*childRecord)[passLeft - 1].proof();
		curDisproof = (*childRecord)[passLeft - 1].disproof();
	      }
	    }

	    minProof = std::min (curProof, minProof);
	    sumDisproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					    curDisproof,
					    sumDisproof);

	    if (curProof < proofChild)
	    {
	      bestMove = moves[i];
	      proofChild2 = proofChild;
	      proofChild = curProof;
	      disproofChild = curDisproof;
	    }
	    else if (curProof < proofChild2)
	    {
	      proofChild2 = curProof;
	    }
	  }//minProof, sumDisproof, selectChild

	  /* 全ての手がループであった... GHI
	   */
	  if (Move::PASS() == bestMove)
	  {
	    if (loop) /* ループがあった */
	    {
	      result = ProofDisproof::LoopDetection();
	      (*record)[passLeft] = result;
	      return;
	    }
	    else /* 打ち歩詰めしかない */
	    {
	      result = ProofDisproof::PawnCheckmate();
	      (*record)[passLeft] = result;
	      return;
	    }
	  }
	  /* Quick Hack : sum が (普通の手で)saturate したときには
	   * PROOF_LIMIT だと問題
	   */
	  if (minProof != 0 && sumDisproof >= ProofDisproof::DISPROOF_LIMIT)
	  {
#ifndef NDEBUG
	    for (size_t i = 0; i < moves.size(); ++i)
	    {
	      PdNtesukiRecord *childRecord =
		table.allocate(curHashKey.newHashWithMove(moves[i]));
		
	      unsigned int curProof    = (*childRecord)[passLeft].proof();
	      unsigned int curDisproof = (*childRecord)[passLeft].disproof();
	      assert (curProof != 0);
	      assert (curDisproof < ProofDisproof::DISPROOF_LIMIT);
	    }
#endif
	    //	    sumProof = PROOF_LIMIT - 1;
	  }
	    

	  if ((proofLimit <= minProof) ||
	      (disproofLimit <= sumDisproof))
	  {
	    assert ((minProof == 0) ^ (sumDisproof < ProofDisproof::DISPROOF_LIMIT));
	    result = ProofDisproof(minProof, sumDisproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proofChild = std::min(proofLimit, proofChild2 + 1);
	  assert (disproofLimit > sumDisproof);// disproofChild
	  disproofChild = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
					    disproofLimit, disproofChild) - sumDisproof;


	  if (move_classifier::Check<P>::isMember(state,
						  bestMove.ptype(),
						  bestMove.from(),
						  bestMove.to()))
	  {
	    AttackHelper<DfpnNtesukiNopassSearcher, P> helper(this, proofChild, disproofChild, passLeft);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }
	  else
	  {
	    assert(passLeft);
	    AttackHelper<DfpnNtesukiNopassSearcher, P> helper(this, proofChild, disproofChild, passLeft - 1);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }
	  if (result.isPawnDropFoul(bestMove))
	  {
	    result = ProofDisproof::PawnCheckmate();
	  }
	  else if (result.isCheckmateSuccess())
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	  assert (record->isVisited());
	}//foreach moves
      }

      /**
       * 防御ノードで呼ばれる関数.
       */
      template <Player P>
      void
      defense(unsigned int proofLimit, unsigned int disproofLimit, unsigned int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit    < ProofDisproof::PROOF_LIMIT);
	assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);
	++nodeCount;
	if (nodeCount > readNodeLimit) throw ReadNodeLimit();

	const HashKey curHashKey = state.getHash();
	PdNtesukiRecord *record = table.allocate(curHashKey);
	assert (!record->isVisited());

	if (DFPN_NTESUKI_NOPASS_DEBUG)
	  std::cerr << "\ndefense\n"
		    << lastTo << "\t"
		    << (*record)[passLeft] << "\t"
		    << proofLimit << "\t"
		    << disproofLimit << "\t"
		    << path.getDepth() << "\t"
		    << passLeft << "\n"
		    << state;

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

	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);

#if 1
	if (((*record)[passLeft].proof() >= proofLimit)
	    || ((*record)[passLeft].disproof() >= disproofLimit))
	{
	  return;
	}
#else
	assert(getProof((*record)[passLeft]) < proofLimit);
	assert(getDisproof((*record)[passLeft]) < disproofLimit);
#endif

	result = ProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  if (proofLimit >= ((*record)[passLeft - 1].proof()) ||
	      (disproofLimit >= (*record)[passLeft - 1].disproof()))
	  {
	    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__, __LINE__, state);
	    defense<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	  }

	  if ((*record)[passLeft - 1].isCheckmateSuccess())
	  {
	    result = (*record)[passLeft - 1];
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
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

	if (underAttack)
	{
	  GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),
				       moves);

	  if (moves.empty())
	  {
	    result = ProofDisproof::NoEscape();
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	}
	else// !underAttack
	{
	  /* パス */
	  PdNtesukiRecord *childRecord =
	    table.find(curHashKey.newHashWithMove(Move::PASS()));
	  if (childRecord && childRecord->isVisited())//ループを見つける
	  {
	    //GHI 未対策
	    result = ProofDisproof::LoopDetection();
	    (*record)[passLeft] = result;
	    return;
	  }
	  moves.push_back (Move::PASS());
	  /* 通常の返し手 */
	  GetDefenseMoves gdm;
	  gdm.template generate<P>(static_cast<const NumEffectState&>(state), moves, lastTo);
	  assert (!moves.empty());
	}

	/*
	 * 受ける手の実行
	 */
	for (;;)
	{
	  unsigned int minDisproof   = ProofDisproof::BigProofNumber, sumProof = 0;
	  unsigned int disproofChild = ProofDisproof::BigProofNumber,
	    disproofChild2 = ProofDisproof::BigProofNumber,
	    proofChild     = ProofDisproof::BigProofNumber;
	  Move bestMove = Move::PASS();

	  /* minDisproof と sumProof を求めつつ、
	   * selectChild を実行
	   */
	  bool bestMoveIsPass = false;
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int curProof = 1;
	    unsigned int curDisproof = 1;

	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]));

	    if (childRecord)
	    {
	      if (childRecord->isVisited())
	      {
		/* ループ発見 : ふづみ(!!!GHI 問題アリ!!!)
		 */
		result = ProofDisproof::LoopDetection();
		(*record)[passLeft] = result;
		assert (record->isVisited());
		return;
	      }

	      curProof    = (*childRecord)[passLeft].proof();
	      curDisproof = (*childRecord)[passLeft].disproof();
	    }

	    minDisproof = std::min (curDisproof, minDisproof);
	    sumProof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
					 curProof, sumProof);
	    /* Quick Hack : sum が (普通の手で)saturate したときには
	     * PROOF_LIMIT だと問題
	     */
	    if (minDisproof != 0 && sumProof >= ProofDisproof::PROOF_LIMIT)
	    {
#ifndef NDEBUG
	      for (size_t i = 0; i < moves.size(); ++i)
	      {
		PdNtesukiRecord *childRecord =
		  table.allocate(curHashKey.newHashWithMove(moves[i]));
		
		unsigned int curDisproof = (*childRecord)[passLeft].disproof();
		unsigned int curProof = (*childRecord)[passLeft].proof();
		assert (curProof < ProofDisproof::PROOF_LIMIT);
		assert (curDisproof != 0);
	      }
#endif
	      //	      sumDisproof = DISPROOF_LIMIT - 1;
	    }

	    if (curDisproof < disproofChild)
	    {
	      bestMove = moves[i];
	      disproofChild2 = disproofChild;
	      disproofChild = curDisproof;
	      proofChild = curProof;

	      bestMoveIsPass = (bestMove == Move::PASS());
	    }
	    else if (curDisproof < disproofChild2)
	    {
	      disproofChild2 = curDisproof;
	    }
	  }//selectChild
	  assert (bestMove != Move::PASS() || bestMoveIsPass);

	  /* 終了条件 TERMINAL
	   */
	  if ((disproofLimit <= minDisproof) ||
	      (proofLimit <= sumProof))
	  {
	    result = ProofDisproof(sumProof, minDisproof);
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }

	  /* 子供を呼ぶ CALL_CHILD
	   */
	  proofChild = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					 proofLimit, proofChild) - sumProof;
	  disproofChild = std::min(disproofLimit, disproofChild2 + 1);

	  if (Move::PASS() == bestMove)//PASS
	  {
	    passCount++;
	    state.changeTurn();
	    path.pushMove(Move::PASS());
	    attack<PlayerTraits<P>::opponent>(proofLimit, disproofLimit, passLeft, Position::STAND());
	    path.popMove(Move::PASS());
	    state.changeTurn();
	    passCount--;
	  }
	  else
	  {
	    DefenseHelper<DfpnNtesukiNopassSearcher, P> helper(this, proofChild, disproofChild, passLeft);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }
	  if (result.isCheckmateFail())//GHI unsafe
	  {
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	}
      }
      
      template <Player P>
      int
      search()
      {
	PdNtesukiRecord* record = table.allocate(state.getHash());
	result = ProofDisproof::Bottom();
	for (passLimit = 0;
	     !result.isCheckmateSuccess()
	       && passLimit < maxPass;
	     ++passLimit)
	{
	  if (verbose) std::cerr << "passlimit\t" << passLimit << std::endl;
	  assert (!record->isVisited());
	  if (P == state.getTurn())
	  {
	    //!!!POSSIBLE BUG?
	    //attack<P>(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, Position::STAND());
	    attack<P>(table.capacity(), table.capacity(), passLimit, Position::STAND());
	  }
	  else//P != state.getTurn()
	  {
	    //!!!POSSIBLE BUG?
	    //defense<PlayerTraits<P>::opponent >(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, Position::STAND());
	    defense<PlayerTraits<P>::opponent >(table.capacity(), table.capacity(), passLimit, Position::STAND());
	  }
	  if (result.isCheckmateSuccess()) 
	    return passLimit;
	}
	assert (passLimit == maxPass);

	return NtesukiNotFound;
      }
      
      int
      searchSlow(Player P, int rnl = 160000)
      {
	readNodeLimit = rnl;
	if (P == BLACK)
	  return search<BLACK>();
	else
	  return search<WHITE>();
      }

      int getNodeCount() const { return nodeCount; }
      PdNtesukiTable const& getTable() const { return table; }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
