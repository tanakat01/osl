/* idntesuki.h
 */
#include "osl/hashEffectState.h"

#include "osl/ntesuki/pdNtesukiTable.h"
#include "osl/ntesuki/pdNtesukiRecord.h"
#include "osl/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/applyMoveWithPath.h"

//Table 等の使い方に関しては oracle prover が参考になりそう
//ApplyMove 系は quiescenceSearch が参考になりそう

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

namespace osl
{
  namespace ntesuki
  {
    
    template <typename State,
	      typename GetAttackMoves,
	      typename GetDefenseMoves>
    class
    DfpnNtesukiSearcher
    {
      State& state;
      int nodeCount, nodeLimit;
      int depthLimit, passLimit;
      bool verbose;
      
      PathEncoding path;
      PdNtesukiResult result;
      PdNtesukiTable table;

      template <class Search,Player P>
      class AttackHelper
      {
	int proofLeft, disproofLeft, passLeft;
	Search* searcher;
      public:
	AttackHelper(Search* searcher, const int proofLeft, const int disproofLeft, int passLeft)
	  : proofLeft(proofLeft), disproofLeft(disproofLeft), passLeft(passLeft), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template defense<PlayerTraits<P>::opponent>(proofLeft, disproofLeft, passLeft);
	}
      };

      template <class Search,Player P>
      class DefenseHelper
      {
	int proofLeft, disproofLeft, passLeft;
	Search* searcher;
      public:
	DefenseHelper(Search* searcher, const int proofLeft, const int disproofLeft, int passLeft)
	  : proofLeft(proofLeft), disproofLeft(disproofLeft), passLeft(passLeft), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template attack<PlayerTraits<P>::opponent>(proofLeft, disproofLeft, passLeft);
	}
      };
      
    public:
      DfpnNtesukiSearcher(State& state, int nodeLimit, bool verbose)
	: state(state), nodeLimit(nodeLimit), verbose(verbose),
	  path(state.getTurn()), table(20000000, verbose)
      {}

      template <Player P>
      void
      attack(const int proofLeft, const int disproofLeft, const int passLeft)
      {
	assert(P == state.getTurn());
	++nodeCount;

	PdNtesukiRecord *record = table.find(state.getHash());
	if (! record)
	{
	  record = table.allocate(state.getHash());
	}

	//look up table
	if (! isUnknown((*record)[passLeft]))
	{
	  result = (*record)[passLeft];
	  return;
	}

	//cut off
	if (getProof((*record)[passLeft]) > proofLeft)
	{
	  result = (*record)[passLeft];
	  return;
	}

	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  //多重反復深化
	  if (isUnknown((*record)[passLeft - 1]) &&
	      getProof((*record)[passLeft - 1]) > proofLeft)
	  {
	    attack<P>(proofLeft, disproofLeft, passLeft - 1);
	  }

	  if (isCheckmateSuccess((*record)[passLeft - 1]))
	  {
	    result = (*record)[passLeft - 1];
	    (*record)[passLeft] = result;
	    return;
	  }
	}

	MoveVector moves;
	GetAttackMoves::generate(static_cast<NumEffectState>(state), moves);

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = NoCheckMate;
	  (*record)[passLeft] = NoCheckMate;
	  return;
	}

	bool unknown = false;
	for (size_t i=0; i < moves.size(); ++i)
	{
	  AttackHelper<PdNtesukiSearcher, P> helper(this, proofLeft, disproofLeft, passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
	  if (isCheckmateSuccess(result))
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	  else if (!isCheckmateFail(result)) unknown = true;
	}

	/* 全ての攻め手が失敗 */
	if (unknown)
	{
	  result = NoCheckMate;
	  (*record)[passLeft] = NoCheckMate;
	}
	else
	{
	  assert(isCheckmateFail(result));
	  (*record)[passLeft] = result;
	}
      }

      template <Player P>
      void
      defense(const int proofLeft, const int disproofLeft, int passLeft)
      {
	assert(P == state.getTurn());
	++nodeCount;

	PdNtesukiRecord *record = table.find(state.getHash());
	if (! record)
	{
	  record = table.allocate(state.getHash());
	}

	//look up table
	if ((! isUnknown((*record)[passLeft]))
	    || (*record)[passLeft] >= newPdNtesukiUnknown(const int proofLeft, const int disproofLeft))
	{
	  result = (*record)[passLeft];
	  return;
	}
	assert(isUnknown((*record)[passLeft]));

	if (0 > const int proofLeft, const int disproofLeft)
	{
	  result = newPdNtesukiUnknown(0);
	  return;
	}

	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  //多重反復深化
	  if (isUnknown((*record)[passLeft - 1]) &&
	      (*record)[passLeft - 1] < newPdNtesukiUnknown(const int proofLeft, const int disproofLeft))
	  {
	    defense<P>(const int proofLeft, const int disproofLeft, passLeft - 1);
	  }

	  if (isSucceed((*record)[passLeft - 1]))
	  {
	    result = newPdNtesukiSuccess();
	    //result = NTESUKI_YES;
	    (*record)[passLeft] = result;
	    return;
	  }
	}

	MoveVector moves;

	/*
	 * 自玉が詰んでいるか調べる
	 *  - 王手がかかっているか調べる
	 *  - 王手がかかっていた場合には逃げる手を生成する
	 *  - そうでないなら，通常の手生成を行う
	 */
	const Position kingPosition 
	  = state.template getKingPosition<P>();
	const bool underAttack
	  = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);

	if (underAttack)
	{
	  GenerateEscapeKing::generate(static_cast<NumEffectState>(state),moves);

	  if (moves.empty())
	  {
	    result = newPdNtesukiSuccess();
	    //result = NTESUKI_YES;
	    (*record)[passLeft] = result;
	    return;
	  }
	}
	else// !underAttack
	{
	  GetDefenseMoves::generate(static_cast<NumEffectState>(state), moves);
	  if (moves.empty())
	  {
	    //受けの候補手がない場合には，パスをしようとする
	    if (0 == passLeft)
	    {
	      //パスできない! → 攻撃は失敗
	      result = newPdNtesukiFail();
	      //result = NTESUKI_NO;
	      (*record)[passLeft] = result;
	      return;
	    }
	    
	    //パスをする
	    state.changeTurn();
	    path.pushMove(MOVE_INVALPD);
	    attack<PlayerTraits<P>::opponent>(const int proofLeft, const int disproofLeft, passLeft - 1);
	    path.popMove(MOVE_INVALPD);
	    state.changeTurn();
	    (*record)[passLeft] = result;
	    return;
	  }
	}
	
	/*
	 * 受ける手の実行
	 */
	bool unknown = false;
	for (size_t i = 0; i < moves.size(); ++i)
	{
	  DefenseHelper<PdNtesukiSearcher, P> helper(this, const int proofLeft, const int disproofLeft, passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
	  if (isFail(result))
	  {
	    return;
	  }
	  else if (isUnknown(result))
	  {
	    unknown = true;
	    return;
	  }
	  assert(isSucceed(result));
	}
	if (unknown) result = newPdNtesukiUnknown(const int proofLeft, const int disproofLeft);
	else assert(isSucceed(result));
      }
      
      template <Player P>
      int
      search()
      {
	record = table.allocate(state.getHash());
	result = newPdNtesukiUnknown(0);
	for (passLimit = 0; !isSucceed(result); ++passLimit)
	{
	  attack();
	}
	return --passLimit;
      }
      
      int
      searchSlow(Player P)
      {
	if (P == BLACK)
	  return search<BLACK>();
	else
	  return search<WHITE>();
      }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
