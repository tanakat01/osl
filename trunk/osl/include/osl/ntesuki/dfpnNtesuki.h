/* idntesuki.h
 */
#include "osl/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/applyMoveWithPath.h"
#include "osl/checkmate/checkmateRecorder.h"
#include "helper.h"

//Table 等の使い方に関しては oracle prover が参考になりそう
//ApplyMove 系は quiescenceSearch が参考になりそう

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

#define DFPN_NTESUKI_DEBUG 0

namespace osl
{
  namespace ntesuki
  {
#if 0
    inline
    unsigned int addWithSaturation(unsigned int limit, 
				   unsigned int l, unsigned int r)
    {
      if (limit < l)
	return limit;
      const unsigned int sum = l+r;
      if (limit < sum)
	return limit;
      // guard against overflow
      if (sum < l)
	return limit;
      assert(r <= sum);
      return sum;
    }
#endif
    template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
    class
    DfpnNtesukiSearcher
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
#if 0
    private:
      template <class Search,Player P>
      class AttackHelper
      {
	unsigned int proofLimit, disproofLimit, passLeft;
	Search* searcher;
      public:
	AttackHelper(Search* searcher, unsigned int proofLimit, unsigned int disproofLimit, unsigned int passLeft)
	  : proofLimit(proofLimit), disproofLimit(disproofLimit), passLeft(passLeft), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template defense<PlayerTraits<P>::opponent>(proofLimit, disproofLimit, passLeft, p);
	}
      }; // AttackHelper

      template <class Search,Player P>
      class DefenseHelper
      {
	unsigned int proofLimit, disproofLimit, passLeft;
	Search* searcher;
      public:
	DefenseHelper(Search* searcher, unsigned int proofLimit, unsigned int disproofLimit, unsigned int passLeft)
	  : proofLimit(proofLimit), disproofLimit(disproofLimit), passLeft(passLeft), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template attack<PlayerTraits<P>::opponent>(proofLimit, disproofLimit, passLeft, p);
	}
      };// DefenseHelper

#endif
    public:

      DfpnNtesukiSearcher(State& state, unsigned int nodeLimit, bool verbose, int maxPass = PdNtesukiRecord::SIZE)
	: state(state), nodeLimit(nodeLimit), verbose(verbose), maxPass(maxPass), passCount (0),
	  path(state.getTurn()), table(nodeLimit, verbose)
      {
      }
      
      template <Player P>
      void
      attack(unsigned int proofLimit, unsigned int disproofLimit, const unsigned int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit < PROOF_LIMIT);
	assert (disproofLimit < DISPROOF_LIMIT);
	++nodeCount;

	PdNtesukiRecord *record = table.allocate(state.getHash());
	assert (!record->isVisited());
#if DFPN_NTESUKI_DEBUG
	  std::cerr << "\nattack\n"
		    << lastTo << "\t"
		    << (*record)[passLeft] << "\t"
		    << proofLimit << "\t"
		    << disproofLimit << "\t"
		    << path.getDepth() << "\t"
		    << passLeft << "\n"
		    << state;
#endif

	assert (!record->isVisited());
	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
	assert (record->isVisited());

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
	GetAttackMoves::generate(static_cast<const NumEffectState&>(state), moves, lastTo, passLeft);

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = NoCheckmate;
	  (*record)[passLeft] = result;
	  return;
	}

	assert(!moves.empty());

	const HashKey curHashKey = state.getHash();
	assert (record->isVisited());

	for (;;)
	{
	  assert (record->isVisited());
	  unsigned int minProof = BigProofNumber, sumDisproof = 0;
	  unsigned int proofChild = BigProofNumber,
	    proofChild2 = BigProofNumber,
	    disproofChild = BigProofNumber;
	  Move bestMove = MOVE_INVALID;

	  /* minProof, sumDisproof, selectChild
	   */
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int curProof = 1;
	    unsigned int curDisproof = 1;

	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]));

	    if (childRecord)
	    {
	      if (childRecord->isVisited()) continue; /* ループ発見 : この先は読まず */

	      curProof = getProof ((*childRecord)[passLeft]);
	      curDisproof = getDisproof ((*childRecord)[passLeft]);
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

	  /* 全ての手がループであった...orz GHI
	   */
	  if (MOVE_INVALID == bestMove)
	  {
	    result = LoopDetection;
	    (*record)[passLeft] = result;
	    return;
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
	      assert (childRecord != record);
	      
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
	    result = makeProofDisproof(minProof, sumDisproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proofChild = std::min(proofLimit, proofChild2 + 1);
	  assert (disproofLimit > sumDisproof);// disproofChild
	  disproofChild = addWithSaturation(DISPROOF_LIMIT, disproofLimit, disproofChild) - sumDisproof;

    
	  AttackHelper<DfpnNtesukiSearcher, P> helper(this, proofChild, disproofChild, passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  if (isCheckmateSuccess(result))//pawn drop foul
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	  assert (record->isVisited());
	}//foreach moves
      }

      template <Player P>
      void
      defense(unsigned int proofLimit, unsigned int disproofLimit, unsigned int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit < PROOF_LIMIT);
	assert (disproofLimit < DISPROOF_LIMIT);
	++nodeCount;

	PdNtesukiRecord *record = table.allocate(state.getHash());
	assert (!record->isVisited());

#if DFPN_NTESUKI_DEBUG
	  std::cerr << "\ndefense\n"
		    << lastTo << "\t"
		    << (*record)[passLeft] << "\t"
		    << proofLimit << "\t"
		    << disproofLimit << "\t"
		    << path.getDepth() << "\t"
		    << passLeft << "\n"
		    << state;
#endif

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
	assert (record->isVisited());

	if ((getProof((*record)[passLeft]) >= proofLimit)
	    || (getDisproof((*record)[passLeft]) >= disproofLimit))
	{
	  assert (record->isVisited());
	  return;
	}

	result = makeProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  if (proofLimit >= (getProof((*record)[passLeft - 1])) ||
	      (disproofLimit >= getDisproof((*record)[passLeft - 1])))
	  {
	    PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__, __LINE__, state);
	    defense<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	  }

	  if (isCheckmateSuccess((*record)[passLeft - 1]))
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
	  GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),moves);

	  if (moves.empty())
	  {
	    result = Checkmate;//NoEscape
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	}
	else// !underAttack
	{
	  //パスができるか確認
	  //できないのなら、ここは必死 (n), n > 0 ではない
	  if (0 == passLeft)
	  {
	    //パスできない! → 攻撃は失敗
	    result = NoCheckmate;
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	  else //パスをしてみる
	  {
	    /* 王手とそれ以外の手(含むパス)を区別することを考えると
	     *  passLeft ではなくて notCheckMovesLeft
	     * を数えるべき？
	     */
	    state.changeTurn();
	    /* ループを見つける
	     */
	    PdNtesukiRecord *childRecord =
	      table.allocate(state.getHash());
	    if (childRecord->isVisited())
	    {
	      //GHI 未対策
	      result = LoopDetection;
	      (*record)[passLeft] = result;
	      state.changeTurn();
	      assert (record->isVisited());
	      return;
	    }
	    path.pushMove(MOVE_INVALID);
	    passCount++;
	    attack<PlayerTraits<P>::opponent>(proofLimit,
					      disproofLimit,
					      passLeft - 1,
					      OFFBOARD);
	    passCount--;
	    path.popMove(MOVE_INVALID);
	    state.changeTurn();
	  }

	  if (!isCheckmateSuccess(result))
	  {
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }

	  GetDefenseMoves::generate(static_cast<const NumEffectState&>(state), moves, lastTo);
	  if (moves.empty())
	  {
	    /**
	     * ここは
	     * - Checkmate にするべきか(もう逃げる手がなくなった).
	     * - NoCheckmate にするべきか(このラインで読んだのは失敗).
	     * 迷うところ.
	     */
	    result = Checkmate;
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	}

	assert(!moves.empty());
	/*
	 * 受ける手の実行
	 */

	const HashKey curHashKey = state.getHash();

	for (;;)
	{
	  unsigned int minDisproof = BigProofNumber, sumProof = 0;
	  unsigned int disproofChild = BigProofNumber,
	    disproofChild2 = BigProofNumber,
	    proofChild = BigProofNumber;
	  Move bestMove = MOVE_INVALID;

	  /* minDisproof と sumProof を求めつつ、
	   * selectChild を実行
	   */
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
		(*record)[passLeft] = result;
		assert (record->isVisited());
		return;
	      }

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
		assert (childRecord != record);
		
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
	    }
	    else if (curDisproof < disproofChild2)
	    {
	      disproofChild2 = curDisproof;
	    }
	  }//selectChild
	  assert (bestMove != MOVE_INVALID);

	  if ((disproofLimit <= minDisproof) ||
	      (proofLimit <= sumProof))
	  {
	    result = makeProofDisproof(sumProof, minDisproof);
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }

	  proofChild = addWithSaturation(DISPROOF_LIMIT, proofLimit, proofChild) - sumProof;
	  disproofChild = std::min(disproofLimit, disproofChild2 + 1);

	  DefenseHelper<DfpnNtesukiSearcher, P> helper(this, proofChild, disproofChild, passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  if (isCheckmateFail(result))//GHI unsafe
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
	  //!!!POSSIBLE BUG?
	  attack<P>(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, OFFBOARD);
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
