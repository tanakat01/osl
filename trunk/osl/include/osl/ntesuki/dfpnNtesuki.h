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
#include "helper.h"

#include "osl/record/csaString.h"

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>
#include <sstream>

#define HASTE_IGNORE 0

//#define GHI
//#define GHI0

namespace osl
{
  namespace ntesuki
  {
#define ntesuki_assert(assertion) \
if (!(assertion))\
 throw DfpnError("assertion failed", __FILE__, __LINE__);

    template <typename State,
	      typename GetAttackMoves,
	      typename GetDefenseMoves>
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
      static const unsigned int INITIAL_PROOF_LIMIT =
      ProofDisproof::PROOF_LIMIT - 1;
      static const unsigned int INITIAL_DISPROOF_LIMIT =
      ProofDisproof::DISPROOF_LIMIT - 1;

      DfpnNtesukiSearcher(State& state,
			  unsigned int nodeLimit,
			  bool verbose,
			  int maxPass = PdNtesukiRecord::SIZE)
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
	record->setPath(path);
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
	ntesuki_assert(P == state.getTurn());
	ntesuki_assert (proofLimit < ProofDisproof::PROOF_LIMIT);
	ntesuki_assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);
	++nodeCount;
	if (nodeCount > readNodeLimit) throw ReadNodeLimit();

	PdNtesukiRecord *record = table.allocate(state.getHash(), lastTo);
	ntesuki_assert (!record->isVisited());
	PdNtesukiRecord::VisitLock visitLock(record, __FILE__,
					     __LINE__, state);
	ntesuki_assert (record->isVisited());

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

	ntesuki_assert(!moves.empty());

	const HashKey curHashKey = state.getHash();
	ntesuki_assert (record->isVisited());

	for (;;)
	{
	  ntesuki_assert (record->isVisited());
	  unsigned int min_proof = ProofDisproof::BigProofNumber,
	    sum_disproof = 0;
	  unsigned int proofChild = ProofDisproof::BigProofNumber,
	    proofChild2   = ProofDisproof::BigProofNumber,
	    disproofChild = ProofDisproof::BigProofNumber;
	  Move bestMove = Move::PASS();

	  /* min_proof, sum_disproof, selectChild
	   */
	  bool loop = false;
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int curProof = 1;
	    unsigned int curDisproof = 1;

#if 1//DEBUG
	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]), moves[i].to());
#else
	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]), Position::STAND());
#endif

	    if (childRecord)
	    {
	      if (childRecord->isVisited())
	      {
		loop = true;
		continue;
	      }
	      else if((*childRecord)[passLeft].isPawnDropFoul(moves[i]))
	      {
		continue;
	      }

	      curProof = (*childRecord)[passLeft].proof();
	      curDisproof = (*childRecord)[passLeft].disproof();

#if HASTE_IGNORE
	      if (0 == curDisproof)//不詰み
	      {
		continue;
	      }
#endif
	      if (INITIAL_DISPROOF_LIMIT <= curDisproof && curProof != 0)
	      {
		std::cerr << "disproof limit corrupted?\n"
			  << INITIAL_DISPROOF_LIMIT << "\t"
			  << curDisproof << "\n"
			  << state
			  << moves[i] << "\n";
		
	      }
	    }


	    min_proof = std::min (curProof, min_proof);
	    sum_disproof = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					     curDisproof, sum_disproof);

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
	  }//min_proof, sum_disproof, selectChild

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
	      result = ProofDisproof::NoCheckmate();
	      (*record)[passLeft] = result;
	      return;
	    }
	  }

	  /* Quick Hack : sum が (普通の手で)saturate したときには
	   * PROOF_LIMIT だと問題
	   */
	  if (min_proof != 0 && sum_disproof >= ProofDisproof::DISPROOF_LIMIT)
	  {
	    std::cerr << "sum disproof saturated\n";
	    //sum_disproof = DISPROOF_LIMIT - 1;
	  }

	  if ((proofLimit <= min_proof) ||
	      (disproofLimit <= sum_disproof))
	  {
	    result = ProofDisproof(min_proof, sum_disproof);
	    (*record)[passLeft] = result;
	    return;
	  }

	  proofChild = std::min(proofLimit, proofChild2 + 1);
	  ntesuki_assert (disproofLimit > sum_disproof);// disproofChild
	  disproofChild = addWithSaturation(ProofDisproof::DISPROOF_LIMIT,
					    disproofLimit, disproofChild) - sum_disproof;


	  AttackHelper<DfpnNtesukiSearcher, P> helper(this,
						      proofChild,
						      disproofChild,
						      passLeft);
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
	  ntesuki_assert (record->isVisited());
	}
      }

      /**
       * 初めて訪ずれた防御側のノードの設定
       * @param record 設定をすべきノード
       */
      template <Player P>
      void
      setUpDefenseNode(PdNtesukiRecord *record, int passLeft, Position lastTo)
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
	//lastTo = Position::STAND();//DEBUG
	ntesuki_assert(P == state.getTurn());
	ntesuki_assert (proofLimit    < ProofDisproof::PROOF_LIMIT);
	ntesuki_assert (disproofLimit < ProofDisproof::DISPROOF_LIMIT);
	++nodeCount;
	if (nodeCount > readNodeLimit) throw ReadNodeLimit();

	PdNtesukiRecord* record = table.allocate(state.getHash(), lastTo);
	ntesuki_assert (!record->isVisited());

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
	ntesuki_assert (record->isVisited());

	if (((*record)[passLeft].proof() >= proofLimit)
	    || ((*record)[passLeft].disproof() >= disproofLimit))
	{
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
	    //lastTo = Position::STAND();//DEBUG
	    defense<P>(proofLimit, disproofLimit, passLeft - 1, lastTo);
	  }
	    
	  if ((*record)[passLeft - 1].isCheckmateSuccess())
	  {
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

	if (underAttack)
	{
	  if (record->needMoveGeneration(0))
	  {
	    setUpDefenseNode<P>(record, 0, lastTo);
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
	else// !underAttack
	{
	  //パスができるか確認
	  //できないのなら、ここは必死 (n), n > 0 ではない
#if 0
	  //DEBUG
	  bool debug_flag = false;

	  {
	    SimpleState test_state=CsaString(
					     "P1-KY-KE-GI-KI-OU-KI-GI-KE-KY\n"
					     "P2 * -HI *  *  *  *  * -KA * \n"
					     "P3-FU-FU-FU-FU-FU-FU * -FU-FU\n"
					     "P4 *  *  *  *  *  * -FU *  * \n"
					     "P5 *  * +FU *  *  *  *  *  * \n"
					     "P6+FU *  *  *  *  *  *  *  * \n"
					     "P7 * +FU * +FU+FU+FU+FU+FU+FU\n"
					     "P8 * +KA *  *  *  *  * +HI * \n"
					     "P9+KY+KE+GI+KI+OU+KI+GI+KE+KY\n"
					     "-\n").getInitialState();
	    HashEffectState hState(test_state);
	    debug_flag = (hState.getHash() == state.getHash());
	  }//DEBUG
#endif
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
#if 0 //DEBUG
	    if (debug_flag)
	    {
	      std::cerr << passLeft << " b " << result << "\t";
	    }
#endif
	    state.changeTurn();
	    /* ループを見つける
	     */
	    PdNtesukiRecord *childRecord =
	      table.find(state.getHash(), Position::STAND());

	    if (childRecord &&
		childRecord->isVisited())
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
					      Position::STAND());
	    passCount--;
	    path.popMove(Move::PASS());
	    state.changeTurn();
#if 0 //DEBUG
	    if (debug_flag)
	    {
	      std::cerr << "a " << result << "\n";
	    }
#endif
	  }//パス成功

	  if (!result.isCheckmateSuccess())
	  {
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }
	  
	  if (record->needMoveGeneration(1))
	  {
	    setUpDefenseNode<P>(record, 1, lastTo);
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
	    sum_proof = 0;
	  unsigned int disproofChild = ProofDisproof::BigProofNumber,
	    disproofChild2 = ProofDisproof::BigProofNumber,
	    proofChild     = ProofDisproof::BigProofNumber;
	  Move bestMove = Move::PASS();

	  /* min_disproof と sum_proof を求めつつ、
	   * selectChild を実行
	   */
	  for (size_t i = 0; i < moves.size(); ++i)
	  {
	    unsigned int curProof = 1;
	    unsigned int curDisproof = 1;

	    PdNtesukiRecord *childRecord =
	      table.find(curHashKey.newHashWithMove(moves[i]), moves[i].to());

	    if (childRecord)
	    {
	      if (childRecord->isVisited())
	      {
		/* ループ発見
		 */
		result = ProofDisproof::LoopDetection();
		(*record)[passLeft] = result;
		ntesuki_assert (record->isVisited());
		return;
	      }

	      curProof    = (*childRecord)[passLeft].proof();
	      curDisproof = (*childRecord)[passLeft].disproof();
#if HASTE_IGNORE
	      if (0 == curProof)//詰み
	      {
		continue;
	      }
#endif
	      if (INITIAL_PROOF_LIMIT <= curProof && curDisproof != 0)
	      {
		std::cerr << "proof limit corrupted?\n"
			  << INITIAL_PROOF_LIMIT << "\t"
			  << curProof << "\n"
			  << state
			  << moves[i] << "\n";
		
	      }
	    }

	    min_disproof = std::min (curDisproof, min_disproof);
	    sum_proof = addWithSaturation(ProofDisproof::PROOF_LIMIT, 
					  curProof, sum_proof);

	    /* Quick Hack : sum が (普通の手で)saturate したときには
	     * PROOF_LIMIT だと問題
	     */
	    if (min_disproof != 0 && sum_proof >= ProofDisproof::PROOF_LIMIT)
	    {
	      std::cerr << "sum proof saturated\n";
	      //sum_proof = PROOF_LIMIT - 1;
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

	  if (bestMove == Move::PASS())
	  {
	    result = ProofDisproof::Checkmate();
	    (*record)[passLeft] = result;
	    return;
	  }

	  if ((disproofLimit <= min_disproof) ||
	      (proofLimit <= sum_proof))
	  {
	    ntesuki_assert ((min_disproof == 0) ^ (sum_proof < ((0xffffffffu / 16) - 4)));
	    result = ProofDisproof(sum_proof, min_disproof);
	    (*record)[passLeft] = result;
	    ntesuki_assert (record->isVisited());
	    return;
	  }

	  proofChild = addWithSaturation(ProofDisproof::DISPROOF_LIMIT, 
					 proofLimit, proofChild) - sum_proof;
	  disproofChild = std::min(disproofLimit, disproofChild2 + 1);

	  DefenseHelper<DfpnNtesukiSearcher, P> helper(this,
						       proofChild,
						       disproofChild,
						       passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, bestMove, helper);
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
	  table.allocate(state.getHash(), Position::STAND());
	result = ProofDisproof::Bottom();

	for (passLimit = 0;
	     !result.isCheckmateSuccess()
	       && passLimit < maxPass;
	     ++passLimit)
	{
	  if (verbose) std::cerr << "passlimit\t" << passLimit << std::endl;
	  ntesuki_assert (!record->isVisited());
	  if (P == state.getTurn())
	  {
	    attack<P>(INITIAL_PROOF_LIMIT, INITIAL_DISPROOF_LIMIT,
		      passLimit, Position::STAND());
	  }
	  else//P != state.getTurn()
	  {
	    defense<PlayerTraits<P>::opponent >(ProofDisproof::PROOF_LIMIT / 4 - 1,
						ProofDisproof::DISPROOF_LIMIT / 4 - 1,
						passLimit, Position::STAND());
	  }
	  if (result.isCheckmateSuccess()) return passLimit;

	  ntesuki_assert(result.isCheckmateFail());
	}
	ntesuki_assert(passLimit == maxPass);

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
