/* dfpnNtesuki.h
 */
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/move_action/store.h"
#include "osl/move_action/safeFilter.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/checkmate/checkmateRecorder.h"
#include "helper.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

#define DFPN_NTESUKI_DEBUG 0
//#define GHI
//#define GHI0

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
    template <typename State, typename GetAttackMoves, typename GetDefenseMoves>
    class

    DfpnNtesukiSearcher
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

      DfpnNtesukiSearcher(State& state, unsigned int nodeLimit, bool verbose, int maxPass = PdNtesukiRecord::SIZE)
	: state(state), nodeCount(0), nodeLimit(nodeLimit),
	  verbose(verbose), maxPass(maxPass), passCount (0),
	  path(state.getTurn()), table(nodeLimit, verbose)
      {
      }

      /**
       * 初めて訪ずれた攻撃側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void
      setUpAttackNode(PdNtesukiRecord *record, int passLeft, Position lastTo)
      {
	GetAttackMoves gam;
	if (0 == passLeft)
	  gam.template generate<P>(static_cast<const NumEffectState&>(state),
				   record->moves_checkmate, lastTo, 0);
	else
	  gam.template generate<P>(static_cast<const NumEffectState&>(state),
				   record->moves_ntesuki, lastTo, passLeft);
      }

      /**
       * 攻撃側の処理
       */
      template <Player P>
      void
      attack(unsigned int proofLimit, unsigned int disproofLimit,
	     const unsigned int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	assert (proofLimit < ProofDisproof::PROOF_LIMIT);
	assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);
	++nodeCount;
	if (nodeCount > readNodeLimit) throw ReadNodeLimit();

	PdNtesukiRecord *record = table.allocate(state.getHash());

	assert (!record->isVisited());
#if DFPN_NTESUKI_DEBUG
	std::cerr << " -> " << state.getHash() << "\n";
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
	assert (record->isVisited());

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
#ifdef GHI0
	  if(!table.loopFindPath(path, passLeft - 1))
	  {
#endif
	    if (proofLimit >= (*record)[passLeft - 1].proof() ||
		(disproofLimit >= (*record)[passLeft - 1].disproof()))
	    {
	      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__, __LINE__, state);
#if DFPN_NTESUKI_DEBUG
	      std::cerr << "passLeft\t" << state.getHash();
#endif
	      attack<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	    }
	    
	    if ((*record)[passLeft - 1].isCheckmateSuccess())
	    {
	      result = (*record)[passLeft - 1];
	      (*record)[passLeft] = result;
	      return;
	    }
	  }
#ifdef GHI0
	}
	else
	{
	  //この手順では前ループしていた
	}
#endif
	/**
	 * 攻め手の生成
	 * - 与えられた Move Generator で 手生成
	 */
	if (record->needMoveGeneration(passLeft))
	{
	  setUpAttackNode<P>(record, passLeft, lastTo);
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

	assert(!moves.empty());

	const HashKey curHashKey = state.getHash();
	assert (record->isVisited());

	for (;;)
	{
	  assert (record->isVisited());
	  unsigned int minProof   = ProofDisproof::BigProofNumber, sumDisproof = 0;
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
	      PathEncoding childPath(path, moves[i]);
	      if (childRecord->isVisited())
	      {
		loop = true;
		continue;
	      }
#ifdef GHI0
	      else if(table.loopFindPath(childPath, passLeft))
	      {
		loop = true;
		continue;
	      }
#endif
	      else if((*childRecord)[passLeft].isPawnDropFoul(moves[i]))
	      {
		continue;
	      }


	      curProof = (*childRecord)[passLeft].proof();
	      curDisproof = (*childRecord)[passLeft].disproof();
	    }

	    minProof = std::min (curProof, minProof);
	    sumDisproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
					    curDisproof, sumDisproof);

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

	  if (Move::PASS() == bestMove)
	  {
	    if (loop) /* ループがあった */
	    {
	      result = ProofDisproof::LoopDetection();
#ifdef GHI0
	      table.loopSetPath(path, passLeft);
#else
	      (*record)[passLeft] = result;
#endif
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
	      assert (childRecord != record);
	      
	      unsigned int curProof = (*childRecord)[passLeft].proof();
	      unsigned int curDisproof = (*childRecord)[passLeft].disproof();
	      assert (curProof != 0);
	      assert (curDisproof < ProofDisproof::DISPROOF_LIMIT);
	    }
#endif
	    //sumDisproof = DISPROOF_LIMIT - 1;
	  }

	  if ((proofLimit <= minProof) ||
	      (disproofLimit <= sumDisproof))
	  {
	    result = ProofDisproof(minProof, sumDisproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proofChild = std::min(proofLimit, proofChild2 + 1);
	  assert (disproofLimit > sumDisproof);// disproofChild
	  disproofChild = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					    disproofLimit, disproofChild) - sumDisproof;

    
	  AttackHelper<DfpnNtesukiSearcher, P> helper(this, proofChild, disproofChild, passLeft);
#if DFPN_NTESUKI_DEBUG
	  std::cerr << bestMove << "\t" << state.getHash();
#endif	  
	  ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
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
	}
      }

      /**
       * 初めて訪ずれた防御側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void
      setUpDefenceNode(PdNtesukiRecord *record, int passLeft, Position lastTo)
      {
	if (0 == passLeft)
	{
	  GenerateEscapeKing::generate(static_cast<const NumEffectState&>(state),
				       record->moves_checkmate);
	}
	else
	{
	  GetDefenseMoves gdm;
	  gdm.template generate<P>(static_cast<const NumEffectState&>(state),
				   record->moves_ntesuki, lastTo);
	}
      }

      /**
       * 防御に関する計算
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

	PdNtesukiRecord* record = table.allocate(state.getHash());
	assert (!record->isVisited());

#if DFPN_NTESUKI_DEBUG
	std::cerr << " -> " << state.getHash() << "\n";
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
	  result =  ProofDisproof::NoCheckmate();
	  (*record)[passLeft] = result;
	  return;
	}

	PdNtesukiRecord::VisitLock visitLock(record, __FILE__, __LINE__, state);
	assert (record->isVisited());

	if (((*record)[passLeft].proof() >= proofLimit)
	    || ((*record)[passLeft].disproof() >= disproofLimit))
	{
	  assert (record->isVisited());
	  return;
	}

	result = ProofDisproof(proofLimit, disproofLimit);
	(*record)[passLeft] = result;
	    
	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
#ifdef GHI0
	  if(!table.loopFindPath(path, passLeft - 1))
	  {
#endif
	    if (proofLimit >= ((*record)[passLeft - 1].proof()) ||
		(disproofLimit >= (*record)[passLeft - 1].disproof()))
	    {
	      PdNtesukiRecord::UnVisitLock unVisitLock(record, __FILE__, __LINE__, state);
#if DFPN_NTESUKI_DEBUG
	      std::cerr << "passLeft\t" << state.getHash();
#endif
	      defense<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	    }
	    
	    if ((*record)[passLeft - 1].isCheckmateSuccess())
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
	  if (record->needMoveGeneration(0))
	  {
	    setUpDefenceNode<P>(record, 0, lastTo);
	  }
	  moves = record->moves_checkmate;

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
	  //パスができるか確認
	  //できないのなら、ここは必死 (n), n > 0 ではない
	  if (0 == passLeft)
	  {
	    //パスできない! → 攻撃は失敗
	    result = ProofDisproof::NoCheckmate();
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }
	  else //パスをしてみる
	  {
	    state.changeTurn();
	    /* ループを見つける
	     */
	    PdNtesukiRecord *childRecord =
	      table.allocate(state.getHash());
	    PathEncoding childPath(path, Move::PASS());

#ifdef GHI0
	    if (table.loopFindPath(childPath, passLeft)
		|| childRecord->isVisited())
#else
	      if (childRecord->isVisited())
#endif
	      {
		result = ProofDisproof::LoopDetection();
#ifdef GHI
		table.loopSetPath(path, passLeft);
#else
		(*record)[passLeft] = result;
#endif
		state.changeTurn();
		assert (record->isVisited());
		return;
	      }
	    path.pushMove(Move::PASS());
	    passCount++;
#if DFPN_NTESUKI_DEBUG
	    std::cerr << "PASS" << "\t" << state.getHash();
#endif
	    attack<PlayerTraits<P>::opponent>(proofLimit,
					      disproofLimit,
					      passLeft - 1,
					      Position::STAND());
	    passCount--;
	    path.popMove(Move::PASS());
	    state.changeTurn();
	  }//パス成功

#ifdef GHI0
	  if (LoopDetection == result)
	  {
	    table.loopSetPath(path, passLeft);
	    return;
	  }
	  else
#endif
	    if (!result.isCheckmateSuccess())
	    {
	      (*record)[passLeft] = result;
	      assert (record->isVisited());
	      return;
	    }

	  if (record->needMoveGeneration(1))
	  {
	    setUpDefenceNode<P>(record, 1, lastTo);
	  }
	  moves = record->moves_ntesuki;

	  if (moves.empty())
	  {
	    /**
	     * ここは
	     * - Checkmate にするべきか(もう逃げる手がなくなった).
	     * - NoCheckmate にするべきか(このラインで読んだのは失敗).
	     * 迷うところ.
	     */
	    result = ProofDisproof::Checkmate();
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
	  unsigned int minDisproof   = ProofDisproof::BigProofNumber, sumProof = 0;
	  unsigned int disproofChild = ProofDisproof::BigProofNumber,
	    disproofChild2 = ProofDisproof::BigProofNumber,
	    proofChild     = ProofDisproof::BigProofNumber;
	  Move bestMove = Move::PASS();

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
	      PathEncoding childPath(path, moves[i]);
	      if (childRecord->isVisited())
	      {
		/* ループ発見
		 */
		result = ProofDisproof::LoopDetection();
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
		assert (childRecord != record);
		
		unsigned int curDisproof = (*childRecord)[passLeft].disproof();
		unsigned int curProof =  (*childRecord)[passLeft].proof();
		assert (curProof < ProofDisproof::PROOF_LIMIT);
		assert (curDisproof != 0);
	      }
#endif
	      //sumProof = PROOF_LIMIT - 1;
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
	  assert (bestMove != Move::PASS());

	  if ((disproofLimit <= minDisproof) ||
	      (proofLimit <= sumProof))
	  {
	    if (minDisproof == 0)
	    {
	      assert(sumProof >= ((0xffffffffu / 16) - 4));
	    }
	    else
	    {
	      assert(sumProof < ((0xffffffffu / 16) - 4));
	    }
	    assert ((minDisproof == 0) ^ (sumProof < ((0xffffffffu / 16) - 4)));
	    result = ProofDisproof(sumProof, minDisproof);
	    (*record)[passLeft] = result;
	    assert (record->isVisited());
	    return;
	  }

	  proofChild = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
					 proofLimit, proofChild) - sumProof;
	  disproofChild = std::min(disproofLimit, disproofChild2 + 1);

	  DefenseHelper<DfpnNtesukiSearcher, P> helper(this, proofChild, disproofChild, passLeft);
#if DFPN_NTESUKI_DEBUG
	  std::cerr << bestMove << "\t" << state.getHash();
#endif	  
	  ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
#ifdef GHI0
	  if (LoopDetection == result)
	  {
	    table.loopSetPath(path, passLeft);
	    return;
	  }
	  else
#endif
	    if (result.isCheckmateFail())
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
	    //	    attack<P>(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, Position::STAND());
	    attack<P>(table.capacity(), table.capacity(), passLimit, Position::STAND());
	  }
	  else//P != state.getTurn()
	  {
	    //!!!POSSIBLE BUG?
	    //defense<PlayerTraits<P>::opponent >(PROOF_LIMIT / 2 - 1, DISPROOF_LIMIT / 2 - 1, passLimit, Position::STAND());
	    defense<PlayerTraits<P>::opponent >(table.capacity(), table.capacity(), passLimit, Position::STAND());
	  }
	  if (result.isCheckmateSuccess()) return passLimit;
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
