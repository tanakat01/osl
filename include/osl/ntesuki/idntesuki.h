/* ntesuki.h
 */
#include "osl/hashEffectState.h"

#include "osl/ntesuki/ntesukiTable.h"
#include "osl/ntesuki/ntesukiRecord.h"
#include "osl/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/applyMoveWithPath.h"

//Table 等の使い方に関しては oracle prover が参考になりそう
//ApplyMove 系は quiescenceSearch が参考になりそう

#define NTESUKI_DEBUG 0
#define NTESUKI_DEBUG_0 0
#define USE_CHECKMATER 1

#if USE_CHECKMATER
#include "osl/checkmate/dualCheckMateSearcher.h"
using namespace osl::checkmate;
#endif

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
	      typename GetDefenceMoves>
    class
    NtesukiSearcher
    {
      State& state;
      int nodeCount;
      int nodeLimit, depthLimit, passLimit;
      bool verbose;
      
      PathEncoding path;
      NtesukiResult result;
      NtesukiTable table;

#if USE_CHECKMATER
      DualCheckMateSearcher<State> checkmater;
#endif

      template <class Search,Player P>
      class AttackHelper
      {
	int depth, passCount;
	Search* searcher;
      public:
	AttackHelper(Search* searcher, int depth, int passCount)
	  : depth(depth), passCount(passCount), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template defence<PlayerTraits<P>::opponent>(depth + 1, passCount);
	}
      };

      template <class Search,Player P>
      class DefenceHelper
      {
	int depth, passCount;
	Search* searcher;
      public:
	DefenceHelper(Search* searcher, int depth, int passCount)
	  : depth(depth), passCount(passCount), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template attack<PlayerTraits<P>::opponent>(depth + 1, passCount);
	}
      };
      
    public:
      NtesukiSearcher(State& state, int nodeLimit, bool verbose)
	: state(state), nodeLimit(nodeLimit), verbose(verbose),
	  path(state.getTurn()), table(20000000, verbose)
#if USE_CHECKMATER
	,checkmater(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, verbose)
#endif
      {}

      template <Player P>
      void
      attack(int depth, int passCount)
      {
	assert(P == state.getTurn());
	++nodeCount;

	NtesukiRecord *record = table.find(state.getHash());
	if (! record)
	{
	  record = table.allocate(state.getHash());
	}

	//look up table
	const int depthLeft = depthLimit - depth;
	const int passLeft = passLimit - passCount;
	if ((! isUnknown((*record)[passLeft]))
	    || (*record)[passLeft] >= newNtesukiUnknown(depthLeft))
	{
	  result = (*record)[passLeft];
	  return;
	}
	assert(isUnknown((*record)[passLeft]));

	if (depth > depthLimit)
	{
	  result = newNtesukiUnknown(0);
	  return;
	}

	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  //多重反復深化
	  if (isUnknown((*record)[passLeft - 1]) &&
	      (*record)[passLeft - 1] < newNtesukiUnknown(depthLeft))
	  {
	    attack<P>(depth, passCount + 1);
	  }

	  if (isSucceed((*record)[passLeft - 1]))
	  {
	    result = newNtesukiSucceed();
	    (*record)[passLeft] = result;
	    return;
	  }
	}

#if NTESUKI_DEBUG
	std::cerr << "\nattack\t" << depth
		  << "\t" << passCount << "\n"
		  << state;
#endif
#if USE_CHECKMATER
	Move checkmatemove;
	if ((*record)[passLeft] != newNtesukiUnknown(0))
	{
	  if (checkmater.template isWinningState<P>(20, state, path, checkmatemove))
	  {
	    result = newNtesukiSucceed();
	    return;
	  }
	}
#endif

	MoveVector moves;
	GetAttackMoves::generate(static_cast<NumEffectState>(state), moves);

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = newNtesukiFail();
#if NTESUKI_DEBUG
	  std::cerr << "\nattack failed";
#endif
	  (*record)[passLeft] = result;
	  return;
	}

	bool unknown = false;
	for (size_t i=0; i < moves.size(); ++i)
	{
	  AttackHelper<NtesukiSearcher, P> helper(this, depth, passCount);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
	  if (isSucceed(result))
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	  else if (!isFail(result)) unknown = true;
	}

	/* 全ての攻め手が失敗 */
	if (unknown)
	{
	  result = newNtesukiUnknown (depthLeft);
	  (*record)[passLeft] = result;
	}
	else
	{
	  assert(isFail(result));
	  (*record)[passLeft] = result;
	}
      }

      template <Player P>
      void
      defence(int depth, int passCount)
      {
	assert(P == state.getTurn());
	++nodeCount;

	NtesukiRecord *record = table.find(state.getHash());
	if (! record)
	{
	  record = table.allocate(state.getHash());
	}

	//look up table
	const int depthLeft = depthLimit - depth;
	const int passLeft = passLimit - passCount;
	if ((! isUnknown((*record)[passLeft]))
	    || (*record)[passLeft] >= newNtesukiUnknown(depthLeft))
	{
	  result = (*record)[passLeft];
	  return;
	}
	assert(isUnknown((*record)[passLeft]));

	if (depth > depthLimit)
	{
	  result = newNtesukiUnknown(0);
	  return;
	}

	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  //多重反復深化
	  if (isUnknown((*record)[passLeft - 1]) &&
	      (*record)[passLeft - 1] < newNtesukiUnknown(depthLeft))
	  {
	    defence<P>(depth, passCount + 1);
	  }

	  if (isSucceed((*record)[passLeft - 1]))
	  {
	    result = newNtesukiSucceed();
	    (*record)[passLeft] = result;
	    return;
	  }
	}

#if NTESUKI_DEBUG
	std::cerr << "\ndefence\t" << depth
		  << "\t" << passCount << "\n"
		  << state;
#endif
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

#if USE_CHECKMATER
#else
	if (underAttack)
	{
	  GenerateEscapeKing::generate(static_cast<NumEffectState>(state),moves);

	  if (moves.empty())
	  {
	    result = newNtesukiSucceed();
#if NTESUKI_DEBUG
	    std::cerr << "\nattack suceeded";
#endif
	    (*record)[passLeft] = result;
	    return;
	  }
	}
	else// !underAttack
#endif
	{
	  GetDefenceMoves::generate(static_cast<NumEffectState>(state), moves);
	  if (moves.empty())
	  {
#if USE_CHECKMATER
	    if(underAttack)
	    {
	      result = newNtesukiFail();
	      (*record)[passLeft] = result;
	      return;
	    }
#endif
	    //受けの候補手がない場合には，パスをしようとする
	    if (passCount >= passLimit)
	    {
	      //パスできない! → 攻撃は失敗
	      result = newNtesukiFail();
#if NTESUKI_DEBUG
	      std::cerr << "\nattack failed";
#endif
	      (*record)[passLeft] = result;
	      return;
	    }
	    
	    //パスをする
	    state.changeTurn();
	    path.pushMove(MOVE_INVALID);
	    attack<PlayerTraits<P>::opponent>(depth + 1, passCount + 1);
	    path.popMove(MOVE_INVALID);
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
	  DefenceHelper<NtesukiSearcher, P> helper(this, depth, passCount);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
	  if (isFail(result))
	  {
	    return;
	  }
	  else if (isUnknown(result))
	  {
	    unknown = true;
	  }
	  assert(isSucceed(result));
	}
	if (unknown) result = newNtesukiUnknown(depthLimit - depth);
	else assert(isSucceed(result));
      }
      
      template <Player P>
      int
      search()
      {
#if NTESUKI_DEBUG_0
	std::cerr << "\n" << state;
#endif
	result = newNtesukiUnknown(0);
	for (passLimit = 0; !isSucceed(result); ++passLimit)
	{
#if NTESUKI_DEBUG_0
	  std::cerr << "\npass"<< passLimit;
#endif
	  result = newNtesukiUnknown(0);
	  for (depthLimit = 0; isUnknown(result); ++depthLimit)
	  {
#if NTESUKI_DEBUG_0
	    std::cerr << "\ndepth"<< depthLimit;
#endif
	    nodeCount = 0;
	    attack<P>(0, 0);
#if NTESUKI_DEBUG_0
	    std::cerr << "\nresult\t" << result
		      << "\t" << nodeCount;
#endif
	  }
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
