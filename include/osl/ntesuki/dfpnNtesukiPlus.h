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

//Table 等の使い方に関しては oracle prover が参考になりそう
//ApplyMove 系は quiescenceSearch が参考になりそう

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

#define HEAVY_DEBUG 0

namespace osl
{
  namespace ntesuki
  {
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
      
      
    public:
      
      DfpnNtesukiPlusSearcher(State& state, unsigned int nodeLimit, bool verbose, int maxPass = PdNtesukiRecord::SIZE)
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

	const HashKey curHashKey = state.getHash();
	const Position defenseKingPosition 
	  = state.template getKingPosition<P>();

	PdNtesukiRecord *record = table.allocate(curHashKey);
#if HEAVY_DEBUG
	std::cerr << "\nattack\n"
		  << lastTo << "\t"
		  << (*record)[passLeft] << "\t"
		  << proofLimit << "\t"
		  << disproofLimit << "\t"
		  << path.getDepth() << "\t"
		  << passLeft << "\n"
		  << state;
#endif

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

	/* もっと少ないパス数で成功だったら成功
	 */
	for (int i = 0; i < passLeft; ++i)
	{
	  if (isCheckmateSuccess((*record)[i]))
	    isSuccess = true;
	  if (isSuccess)
	    result = (*record)[i - 1];
	  (*record)[passLeft] = result;
	}
	if (isSuccess) return;
	
	/**
	 * 攻め手の生成
	 * - 与えられた Move Generator で 手生成
	 * - 王手は全て生成する Move Generator を使用すること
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

	for (;;)
	{
	  unsigned int minProofPlus = BigProofNumber;
	  unsigned int sumDisproofPlus = 0;
	  unsigned int minProof[PdNtesukiRecord::SIZE];
	  unsigned int sumDisproof[PdNtesukiRecord::SIZE];
	  unsigned int proofChildPlus = BigProofNumber,
	    proofChildPlus2 = BigProofNumber,
	    disproofChildPlus = BigProofNumber;
	  Move bestMove = MOVE_INVALID;

	  for (int j = 0; j < passLeft; ++j)
	  {
	    minProof[j] = BigProofNumber;
	    sumDisproof[j] = 0;
	  }
	  
	  /* minProof, sumDisproof, selectChild
	   */
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    /* 証明数と反証数の初期値は record のないノードのものを利用
	     *  - Pdp- 1,1 が基本
	     *  - ただし、dpfn(n+) をしているので disproof は sum(disproof) なので
	     *    passLeft
	     */
	    unsigned int curProofPlus = BigProofNumber;
	    unsigned int curDisproofPlus = 0;
	    
	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]));

	    if (childRecord)
	    {
	      if (childRecord->isVisited()) continue; /* ループ発見 : この先は読まず */
	      if (isCheckmateFail((*childRecord)[passLimit])) continue;
	      for (int j = 0; j < passLeft; ++j)
	      {
		unsigned int p = getProof    ((*childRecord)[j]);
		unsigned int d = getDisproof ((*childRecord)[j]);

		curProofPlus = std::min (curProofPlus, p);
		curDisproofPlus = addWithSaturation(DISPROOF_LIMIT, curDisproofPlus, d);

		minProof[j] = std::min (minProof[j], p);
		sumDisproof[j] = addWithSaturation(DISPROOF_LIMIT, sumDisproof[j], d);
	      }
	    }
	    else
	    {
	      curProofPlus = 1;
	      curDisproofPlus = passLeft;
	    }

	    /* ここで打ち切りに使う証明数・反証数を求める
	     */
	    minProofPlus = std::min (curProofPlus, minProofPlus);
	    sumDisproofPlus = addWithSaturation(DISPROOF_LIMIT,
						curDisproofPlus,
						sumDisproofPlus);

	    if (curProofPlus < proofChildPlus)
	    {
	      bestMove = moves[i];
	      proofChildPlus2 = proofChildPlus;
	      proofChildPlus = curProofPlus;
	      disproofChildPlus = curDisproofPlus;
	    }
	    else if (curProofPlus < proofChildPlus2)
	    {
	      proofChildPlus2 = curProofPlus;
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
	  if (minProofPlus != 0 && sumDisproofPlus >= DISPROOF_LIMIT)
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

	  /* 終了条件 TERMINATION
	   */
	  if ((proofLimit <= minProofPlus) ||
	      (disproofLimit <= sumDisproofPlus))
	  {
	    for (int j = 0; j < passLeft; ++j)
	    {
	      assert (minProof[j] < PROOF_LIMIT);
	      assert (sumDisproof[j] < DISPROOF_LIMIT);
	      (*record)[j] = makeProofDisproof(minProof[j], sumDisproof[j]);
	    }
	    //result = makeProofDisproof(minProofPlus, sumDisproofPlus);
	    return;
	  }

	  proofChildPlus = std::min(proofLimit, proofChildPlus2 + 1);
	  assert (disproofLimit > sumDisproofPlus);// disproofChild
	  disproofChildPlus = addWithSaturation(DISPROOF_LIMIT, disproofLimit, disproofChildPlus) - sumDisproofPlus;

	  if ()
	  {
	    AttackHelper<DfpnNtesukiPlusSearcher, P> helper(this, proofChildPlus, disproofChildPlus, passLeft);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }
	  else
	  {
	    AttackHelper<DfpnNtesukiPlusSearcher, P> helper(this, proofChildPlus, disproofChildPlus, passLeft - 1);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }

	  if (isCheckmateSuccess(result))//pawn drop foul
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	}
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
#if HEAVY_DEBUG
	std::cerr << "\ndefense\n"
		  << lastTo << "\t"
		  << (*record)[passLeft] << "\t"
		  << proofLimit << "\t"
		  << disproofLimit << "\t"
		  << path.getDepth() << "\t"
		  << passLeft << "\n"
		  << state;
#endif

	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);

	if ((getProof((*record)[passLeft]) >= proofLimit)
	    || (getDisproof((*record)[passLeft]) >= disproofLimit))
	{
	  return;
	}

	result = makeProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	bool isFail = false;
	for (int i = 0; i < passLeft; ++i)
	{
	  if (isCheckmateFail((*record)[i]))
	    isFail = true;
	  if (isFail)
	    result = (*record)[i - 1];
	  (*record)[passLeft] = result;
	}
	if (isFail) return;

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
	    return;
	  }
	}
	else// !underAttack
	{
	  if (passLeft > 0)
	    moves.push_back (MOVE_INVALID);

	  GetDefenseMoves::generate(static_cast<const NumEffectState&>(state), moves, lastTo);
	}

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
	  return;
	}
	
	assert(!moves.empty());
	/*
	 * 受ける手の実行
	 */

	const HashKey curHashKey = state.getHash();

	for (;;)
	{
	  unsigned int disproofChildPlus = BigProofNumber,
	    disproofChildPlus2 = BigProofNumber,
	    proofChildPlus = BigProofNumber;
	  unsigned int minDisproof[PdNtesukiRecord::SIZE];
	  unsigned int sumProof[PdNtesukiRecord::SIZE];
	  Move bestMove = MOVE_INVALID;

	  for (int j = 0; j < passLeft; ++j)
	  {
	    minDisproof[j] = BigProofNumber;
	    sumProof[j] = 0;
	  }

	  /* minProof, sumDisproof, selectChild
	   */
	  assert(!moves.empty());
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int curProofPlus = 1;
	    unsigned int curDisproofPlus = 1;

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
		return;
	      }

	      if (isCheckmateSuccess((*childRecord)[passLimit])) continue;

	      curProofPlus = getProof ((*childRecord)[passLeft]);
	      curDisproofPlus = getDisproof ((*childRecord)[passLeft]);

	      for (int j = 0; j < passLeft; ++j)
	      {
		unsigned int p = getProof    ((*childRecord)[j]);
		unsigned int d = getDisproof ((*childRecord)[j]);

		minDisproof[j] = std::min (minDisproof[j], p);
		assert (minDisproof[0] < DISPROOF_LIMIT);
		sumProof[j] = addWithSaturation(PROOF_LIMIT, sumProof[j], d);
	      }
	    }
	    else
	    {
	      for (int j = 0; j < passLeft; ++j)
	      {
		minDisproof[j] = std::min (minDisproof[j], 1u);
		sumProof[j] = addWithSaturation(PROOF_LIMIT, sumProof[j], 1);
	      
	      }
	    }
	    minDisproofPlus = std::min (curDisproofPlus, minDisproofPlus);
	    sumProofPlus = addWithSaturation(PROOF_LIMIT, curProofPlus, sumProofPlus);
	    assert ((minDisproofPlus != 0) ^ (sumProofPlus >= PROOF_LIMIT));

	    if (curDisproofPlus < disproofChildPlus)
	    {
	      bestMove = moves[i];
	      disproofChildPlus2 = disproofChildPlus;
	      disproofChildPlus = curDisproofPlus;
	      proofChildPlus = curProofPlus;
	    }
	    else if (curDisproofPlus < disproofChildPlus2)
	    {
	      disproofChildPlus2 = curDisproofPlus;
	    }
	  }

	  /* 終了条件 TERMINATION
	   */
	  if ((disproofLimit <= minDisproofPlus) ||
	      (proofLimit <= sumProofPlus))
	  {
	    for (int j = 0; j < passLeft; ++j)
	    {
	      (*record)[j] = makeProofDisproof(sumProof[j], minDisproof[j]);
	    }

	    result = makeProofDisproof(sumProofPlus, minDisproofPlus);
	    //(*record)[passLeft] = result;
	    return;
	  }

	  proofChildPlus = addWithSaturation(DISPROOF_LIMIT, proofLimit, proofChildPlus) - sumProofPlus;
	  disproofChildPlus = std::min(disproofLimit, disproofChildPlus2 + 1);

	  if (MOVE_INVALID == bestMove)
	  {
	    assert (passLeft);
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
	      return;
	    }
	    path.pushMove(MOVE_INVALID);
	    passCount++;
	    attack<PlayerTraits<P>::opponent>(proofChildPlus,
					      disproofChildPlus,
					      passLeft - 1,
					      OFFBOARD);
	    passCount--;
	    path.popMove(MOVE_INVALID);
	    state.changeTurn();
	  }
	  else
	  {
	    DefenseHelper<DfpnNtesukiPlusSearcher, P> helper(this, proofChildPlus, disproofChildPlus, passLeft);
	    ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
	  }

	  if (isCheckmateFail(result))//GHI unsafe
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	}
      }
      
      template <Player P>
      int
      search()
      {
	PdNtesukiRecord *record = table.allocate(state.getHash());
	result = BottomPdp;
	passLimit = maxPass - 1;
	if (verbose) std::cerr << "passlimit\t" << maxPass << std::endl;

	//!!!POSSIBLE BUG?
	attack<P>(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, OFFBOARD);

	for (int i = 0; i < maxPass; ++i)
	{
	  std::cerr << (*record)[i] << std::endl;
	  if (isCheckmateSuccess((*record)[i]))
	  {
	    return i;
	  }
	}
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
