/* dfpnNtesukiPlus.h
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

static int DFPN_NTESUKI_DEBUG = 0;

namespace osl
{
  namespace ntesuki
  {

    /**
     * パスを考えるかわりに「王手ではない手はパスと同じ」と考えて探索する.
     *
     * パスに対する受けの手が、全然受けになっていない手しか生成されなかった場合、
     * 現在の状態を良い方に過って評価する可能性があるため.
     */
    template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
    class
    DfpnNtesukiPlusSearcher
    {
      State& state;
      unsigned int nodeCount, nodeLimit;
      unsigned int depthLimit, passLimit;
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
      DfpnNtesukiPlusSearcher(State& state, unsigned int nodeLimit,
			      bool verbose, int maxPass = PdNtesukiRecord::SIZE)
	: state(state), nodeLimit(nodeLimit), verbose(verbose), maxPass(maxPass),
      passCount (0), path(state.getTurn()), table(nodeLimit, verbose)
      {	
      }
      
      /**
       * 攻撃ノードで呼ばれる関数.
       */
      template <Player P>
      void
      attack(unsigned int proofLimit, unsigned int disproofLimit,
	     const unsigned int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit < PROOF_LIMIT);
	assert (disproofLimit < DISPROOF_LIMIT);
	++nodeCount;

	PdNtesukiRecord *record = table.allocate(state.getHash());
	assert (!record->isVisited());
	if (DFPN_NTESUKI_DEBUG)
	  std::cerr << "\nattack\n"
		    << lastTo << "\t"
		    << (*record)[passLeft] << "\t"
		    << proofLimit << "\t"
		    << disproofLimit << "\t"
		    << path.getDepth() << "\t"
		    << passLeft << "\n"
		    << state;

	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
	if ((getProof((*record)[passLeft]) >= proofLimit)
	    || (getDisproof((*record)[passLeft]) >= disproofLimit))
	{
	  return;
	}

	/* 結果を Hash に格納
	 */
	result = makeProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  if (proofLimit >= (getProof((*record)[passLeft - 1])) ||
	      (disproofLimit >= getDisproof((*record)[passLeft - 1])))
	  {
	    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__, __LINE__, state);
	    attack<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	  }

	  if (isCheckmateSuccess((*record)[passLeft - 1]))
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
	GetAttackMoves::generate(static_cast<const NumEffectState&>(state),
				 moves, lastTo, passLeft);

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = NoCheckmate;
	  (*record)[passLeft] = result;
	  return;
	}
	const HashKey curHashKey = state.getHash();

	assert(!moves.empty());
	for (;;)
	{
	  assert (record->isVisited());
	  unsigned int minProof = BigProofNumber, sumDisproof = 0;
	  unsigned int proofChild = BigProofNumber,
	    proofChild2 = BigProofNumber,
	    disproofChild = BigProofNumber;
	  Move bestMove = Move::PASS(state.getTurn());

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
#ifdef GHI0
	      else if(table.loopFindPath(childPath, passLeft))
	      {
		loop = true;
		continue;
	      }
#endif
	      else if(isPawnDropFoul((*childRecord)[passLeft], 
				     moves[i]))
	      {
		continue;
	      }

	      const Move m = moves[i];
	      if (move_classifier::Check<P>::isMember(state,
						      m.ptype(),
						      m.from(),
						      m.to()))
	      {
		curProof = getProof ((*childRecord)[passLeft]);
		curDisproof = getDisproof ((*childRecord)[passLeft]);
	      }
	      else
	      {
		assert(passLeft);
		curProof = getProof ((*childRecord)[passLeft - 1]);
		curDisproof = getDisproof ((*childRecord)[passLeft - 1]);
	      }
	    }

	    minProof = std::min (curProof, minProof);
	    sumDisproof = addWithSaturation(DISPROOF_LIMIT, curDisproof, sumDisproof);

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

	  if (bestMove.isPass())
	  {
	    if (loop) /* ループがあった */
	    {
	      result = LoopDetection;
#ifdef GHI0
	      table.loopSetPath(path, passLeft);
#else
	      (*record)[passLeft] = result;
#endif
	      return;
	    }
	    else /* 打ち歩詰めしかない */
	    {
	      result = PawnCheckmate;
	      (*record)[passLeft] = result;
	      return;
	    }
	  }
	  /* Quick Hack : sum が (普通の手で)saturate したときには
	   * PROOF_LIMIT だと問題
	   */
	  if (minProof != 0 && sumDisproof >= DISPROOF_LIMIT)
	  {
#ifndef NDEBUG
	    for (size_t i = 0; i < moves.size(); ++i)
	    {
	      PdNtesukiRecord *childRecord =
		table.allocate(curHashKey.newHashWithMove(moves[i]));
		
	      unsigned int curProof = getProof ((*childRecord)[passLeft]);
	      unsigned int curDisproof = getDisproof ((*childRecord)[passLeft]);
	      assert (curProof != 0);
	      assert (curDisproof < DISPROOF_LIMIT);
	    }
#endif
	  }
	    

	  if ((proofLimit <= minProof) ||
	      (disproofLimit <= sumDisproof))
	  {
	    //assert ((minProof == 0) ^ (sumDisproof < DISPROOF_LIMIT));
	    if (!((minProof == 0) ^ (sumDisproof < DISPROOF_LIMIT)))
	    {
	      assert (minProof == 0);
	      assert (sumDisproof < DISPROOF_LIMIT);
	    }
	    result = makeProofDisproof(minProof, sumDisproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proofChild = std::min(proofLimit, proofChild2 + 1);
	  assert (disproofLimit > sumDisproof);// disproofChild
	  disproofChild = addWithSaturation(DISPROOF_LIMIT, disproofLimit, disproofChild)
	    - sumDisproof;


	  if (move_classifier::Check<P>::isMember(state,
						  bestMove.ptype(),
						  bestMove.from(),
						  bestMove.to()))
	  {
	    AttackHelper<DfpnNtesukiPlusSearcher, P> helper(this, proofChild,
							    disproofChild, passLeft);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }
	  else
	  {
	    assert(passLeft);
	    AttackHelper<DfpnNtesukiPlusSearcher, P> helper(this, proofChild,
							    disproofChild, passLeft - 1);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }
	  if (isPawnDropFoul(result, bestMove))
	  {
	    result = PawnCheckmate;
	  }
	  else if (isCheckmateSuccess(result))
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
      defense(unsigned int proofLimit, unsigned int disproofLimit,
	      unsigned int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit < PROOF_LIMIT);
	assert (disproofLimit < DISPROOF_LIMIT);
	++nodeCount;

	const HashKey curHashKey = state.getHash();
	PdNtesukiRecord *record = table.allocate(curHashKey);
	assert (!record->isVisited());

	if (DFPN_NTESUKI_DEBUG)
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
	  result =  NoCheckmate;
	  (*record)[passLeft] = result;
	  return;
	}

	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);

	if ((getProof((*record)[passLeft]) >= proofLimit)
	    || (getDisproof((*record)[passLeft]) >= disproofLimit))
	{
	  return;
	}

	result = makeProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
#ifdef GHI0
	  if(!table.loopFindPath(path, passLeft - 1))
	  {
#endif
	    if (proofLimit >= (getProof((*record)[passLeft - 1])) ||
		(disproofLimit >= getDisproof((*record)[passLeft - 1])))
	    {
	      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__,
						       __LINE__, state);
#if DFPN_NTESUKI_DEBUG
	      std::cerr << "passLeft\t" << state.getHash();
#endif
	      defense<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	    }
	    
	    if (isCheckmateSuccess((*record)[passLeft - 1]))
	    {
	      result = (*record)[passLeft - 1];
	      (*record)[passLeft] = result;
	      assert (record->isVisited());
	      return;
	    }
#ifdef GHI0
	  }
#endif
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
	  GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),moves);

	  if (moves.empty())
	  {
	    result = NoEscape;
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	}
	else// !underAttack
	{
	  /* パス */
	  const Move pass = Move::PASS(curHashKey.turn());
	  PdNtesukiRecord *childRecord =
	    table.find(curHashKey.newHashWithMove(pass));
	  if (childRecord && childRecord->isVisited())//ループを見つける
	  {
	    result = LoopDetection;
#ifdef GHI
	    table.loopSetPath(path, passLeft);
#else
	    (*record)[passLeft] = result;
#endif
	    return;
	  }
	  moves.push_back (pass);
	  /* 通常の返し手 */
	  GetDefenseMoves::generate(static_cast<const NumEffectState&>(state), moves, lastTo);
	  assert (!moves.empty());
	}

	/*
	 * 受ける手の実行
	 */
	for (;;)
	{
	  unsigned int minDisproof = BigProofNumber, sumProof = 0;
	  unsigned int disproofChild = BigProofNumber,
	    disproofChild2 = BigProofNumber,
	    proofChild = BigProofNumber;
	  Move bestMove = Move::PASS(state.getTurn());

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
		result = LoopDetection;
#ifdef GHI0
		table.loopSetPath(path, passLeft);
#else
		(*record)[passLeft] = result;
#endif
		assert (record->isVisited());
		return;
	      }
#ifdef GHI0
	      else if(table.loopFindPath(childPath, passLeft))
	      {
		table.loopSetPath(path, passLeft);
		result = LoopDetection;
		assert (record->isVisited());
		return;
	      }
#endif

	      curProof = getProof ((*childRecord)[passLeft]);
	      curDisproof = getDisproof ((*childRecord)[passLeft]);
	    }

	    minDisproof = std::min (curDisproof, minDisproof);
	    sumProof = addWithSaturation(PROOF_LIMIT, curProof, sumProof);
	    /* Quick Hack : sum が (普通の手で)saturate したときには
	     * PROOF_LIMIT だと問題
	     */
	    if (minDisproof != 0 && sumProof >= PROOF_LIMIT)
	    {
#ifndef NDEBUG
	      for (size_t i = 0; i < moves.size(); ++i)
	      {
		PdNtesukiRecord *childRecord =
		  table.allocate(curHashKey.newHashWithMove(moves[i]));
		
		unsigned int curDisproof = getDisproof ((*childRecord)[passLeft]);
		unsigned int curProof = getProof ((*childRecord)[passLeft]);
		assert (curProof < PROOF_LIMIT);
		assert (curDisproof != 0);
	      }
#endif
	    }

	    if (curDisproof < disproofChild)
	    {
	      bestMove = moves[i];
	      disproofChild2 = disproofChild;
	      disproofChild = curDisproof;
	      proofChild = curProof;

	      bestMoveIsPass = bestMove.isPass();
	    }
	    else if (curDisproof < disproofChild2)
	    {
	      disproofChild2 = curDisproof;
	    }
	  }//selectChild
	  assert (bestMove.isNormal() || bestMoveIsPass);

	  /* 終了条件 TERMINAL
	   */
	  if ((disproofLimit <= minDisproof) ||
	      (proofLimit <= sumProof))
	  {
	    result = makeProofDisproof(sumProof, minDisproof);
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }

	  /* 子供を呼ぶ CALL_CHILD
	   */
	  proofChild = addWithSaturation(DISPROOF_LIMIT, proofLimit, proofChild) - sumProof;
	  disproofChild = std::min(disproofLimit, disproofChild2 + 1);

	  if (bestMove.isPass())//PASS
	  {
	    passCount++;
	    state.changeTurn();
	    path.pushMove(bestMove);
#if DFPN_NTESUKI_DEBUG
	  std::cerr << "PASS\t\t" << state.getHash();
#endif	  
	    attack<PlayerTraits<P>::opponent>(proofLimit, disproofLimit,
					      passLeft, OFFBOARD);
	    path.popMove(bestMove);
	    state.changeTurn();
	    passCount--;
	  }
	  else
	  {
	    DefenseHelper<DfpnNtesukiPlusSearcher, P> helper(this, proofChild,
							     disproofChild, passLeft);
#if DFPN_NTESUKI_DEBUG
	  std::cerr << bestMove << "\t" << state.getHash();
#endif	  
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }

#ifdef GHI0
	  if (LoopDetection == result)
	  {
	    table.loopSetPath(path, passLeft);
	    return;
	  }
	  else
#endif
	    if (isCheckmateFail(result))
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
	result = BottomPdp;
	for (passLimit = 0;
	     !isCheckmateSuccess(result)
	       && passLimit < maxPass;
	     ++passLimit)
	{
	  if (verbose) std::cerr << "passlimit\t" << passLimit << std::endl;
	  assert (!record->isVisited());
	  if (P == state.getTurn())
	  {
	    //!!!POSSIBLE BUG?
	    attack<P>(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, OFFBOARD);
	  }
	  else
	  {
	    //!!!POSSIBLE BUG?
	    defense<P>(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, OFFBOARD);
	  }

	  if (isCheckmateSuccess(result)) return passLimit;
	}
	assert (passLimit == maxPass);

	return NtesukiNotFound;
      }
      
      int
      searchSlow(Player P)
      {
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
