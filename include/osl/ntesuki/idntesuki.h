/* idntesuki.h
 */
#include "osl/state/hashEffectState.h"

#include "osl/ntesuki/idNtesukiTable.h"
#include "osl/ntesuki/idNtesukiRecord.h"
#include "osl/container/moveVector.h"
#include "osl/move_generator/escape.h"
#include "osl/apply_move/applyMoveWithPath.h"
#include "osl/apply_move/doUndoMoveLock.h"

//Table 等の使い方に関しては oracle prover が参考になりそう
//ApplyMove 系は quiescenceSearch が参考になりそう

#define NTESUKI_DEBUG_0 1
#define USE_CHECKMATER 1

#define GCC_BUG 1

#if USE_CHECKMATER
#include "osl/checkmate/dualCheckmateSearcher.h"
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
	      typename GetDefenseMoves>
    class
    IdNtesukiSearcher
    {
      State& state;
      GetAttackMoves gam;
      GetDefenseMoves gdm;

      int nodeCount, nodeLimit;
      int depthLimit, passLimit;
      bool verbose;
      
      PathEncoding path;
      IdNtesukiResult result;
      IdNtesukiTable table;

      int readUpTo;

#if USE_CHECKMATER
      DualCheckmateSearcher<State> checkmater;
#endif

      template <class Search,Player P>
      class AttackHelper
      {
	int depthLeft, passLeft;
	Search* searcher;
      public:
	AttackHelper(Search* searcher, int depthLeft, int passLeft)
	  : depthLeft(depthLeft), passLeft(passLeft), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template defense<PlayerTraits<P>::opponent>(depthLeft - 1, passLeft, p);
	}
      };

      template <class Search,Player P>
      class DefenseHelper
      {
	int depthLeft, passLeft;
	Search* searcher;
      public:
	DefenseHelper(Search* searcher, int depthLeft, int passLeft)
	  : depthLeft(depthLeft), passLeft(passLeft), searcher(searcher)
	{
	}
	
	void operator()(Position p)
	{
	  (*searcher).template attack<PlayerTraits<P>::opponent>(depthLeft - 1, passLeft, p);
	}
      };
      
    public:
      IdNtesukiSearcher(State& state,
			int nodeLimit, bool verbose,
			int readUpTo = (IdNtesukiRecord::SIZE - 1)
			)
	: state(state), gam(verbose), gdm(verbose),
	  nodeLimit(nodeLimit), verbose(verbose),
	  path(state.getTurn()), table(nodeLimit, verbose), readUpTo(readUpTo)
#if USE_CHECKMATER
	,checkmater(CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, verbose)
#endif
      {
	assert (readUpTo < IdNtesukiRecord::SIZE);
      }

      /**
       * 攻める側の手
       */
      template <Player P>
      void
      attack(const int depthLeft, const int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	++nodeCount;

	const Position opKingPosition 
	  = state.template getKingPosition<PlayerTraits<P>::opponent>();
	const bool inAttack
	  = state.hasEffectBy(P, opKingPosition);
	if (inAttack)
	{
	  std::cerr << "warning: invalid state given to attack\n" << state << lastTo << "\n";
	  return;
	}

	IdNtesukiRecord *record = table.find(state.getHash());
	if (! record)
	{
	  record = table.allocate(state.getHash());
	}

	//look up table
	if ((! isUnknown((*record)[passLeft]))
	    || (*record)[passLeft] >= newIdNtesukiUnknown(depthLeft))
	{
	  result = (*record)[passLeft];
	  return;
	}
	assert(isUnknown((*record)[passLeft]));

	if (0 > depthLeft)
	{
	  result = newIdNtesukiUnknown(0);
	  (*record)[passLeft] = result;
	  return;
	}

	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  //多重反復深化
	  if (isUnknown((*record)[passLeft - 1]) &&
	      (*record)[passLeft - 1] < newIdNtesukiUnknown(depthLeft))
	  {
	    attack<P>(depthLeft, passLeft - 1, lastTo);
	  }

	  if (isSucceed((*record)[passLeft - 1]))
	  {
	    result = newIdNtesukiSuccess();
	    (*record)[passLeft] = result;
	    return;
	  }
	}

#if USE_CHECKMATER
	Move checkmatemove;
	if ((*record)[passLeft] != newIdNtesukiUnknown(0))
	{
	  unsigned short oracle_age_dummy = 0;
	  if (checkmater.template isWinningState<P>
	      (20, state, path, checkmatemove, oracle_age_dummy))
	  {
	    result = newIdNtesukiSuccess();
	    (*record)[passLeft] = result;
	    {
	      DoUndoMoveLock lock(state, checkmatemove);
	      record = table.allocate(state.getHash());
	      (*record)[0] = result;
	    }
	    return;
	  }
	}
#endif
	/* 攻める手を生成 */
	MoveVector moves;
	//王手をかけられている場合には逃げる手のみ生成
	const Position kingPosition 
	  = state.template getKingPosition<P>();
	const bool underAttack
	  = state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition);

	if (!underAttack)
	{
	  gam.template generate<P>(state, moves, lastTo, passLeft);
	}
	else
	  GenerateEscapeKing::generate(static_cast<NumEffectState>(state),moves);

	/* 攻め手がなくなる→失敗 */
	if (moves.empty())
	{
	  result = newIdNtesukiFail();
	  (*record)[passLeft] = result;
	  return;
	}

	bool unknown = false;
	for (size_t i=0; i < moves.size(); ++i)
	{
	  const Move m = moves[i];
#if GCC_BUG
	  if (m.isValid())
	  {
	  }
	  else
	  {
	    std::cerr << "warning: invalid move given to defense\n" << state << moves[i] << "\n";
	    continue;
	  }
#else
	  if (!m.isValid())
	  {
	    std::cerr << "warning: invalid move given to defense\n" << state << moves[i] << "\n";
	    continue;
	  }
#endif

	  AttackHelper<IdNtesukiSearcher, P> helper(this, depthLeft, passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, m, helper);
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
	  result = newIdNtesukiUnknown (depthLeft);
	  (*record)[passLeft] = result;
	}
	else
	{
	  assert(isFail(result));
	  (*record)[passLeft] = result;
	}
      }

      /**
       * 守る側の手
       */
      template <Player P>
      void
      defense(int depthLeft, int passLeft, Position lastTo)
      {
	assert(P == state.getTurn());
	++nodeCount;

	const Position opKingPosition 
	  = state.template getKingPosition<PlayerTraits<P>::opponent>();
	const bool inAttack
	  = state.hasEffectBy(P, opKingPosition);
	if (inAttack)
	{
	  std::cerr << "warning: invalid state given to defense\n" << state << lastTo << "\n";
	  return;
	}

	IdNtesukiRecord *record = table.find(state.getHash());
	if (! record)
	{
	  record = table.allocate(state.getHash());
	}

	//look up table
	if ((! isUnknown((*record)[passLeft]))
	    || (*record)[passLeft] >= newIdNtesukiUnknown(depthLeft))
	{
	  result = (*record)[passLeft];
	  return;
	}
	assert(isUnknown((*record)[passLeft]));

	if (0 > depthLeft)
	{
	  result = newIdNtesukiUnknown(0);
	  return;
	}

	//n が少ないときの結果を参照
	if (passLeft > 0)
	{
	  //多重反復深化
	  if (isUnknown((*record)[passLeft - 1]) &&
	      (*record)[passLeft - 1] < newIdNtesukiUnknown(depthLeft))
	  {
	    defense<P>(depthLeft, passLeft - 1, lastTo);
	  }

	  if (isSucceed((*record)[passLeft - 1]))
	  {
	    result = newIdNtesukiSuccess();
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

#if USE_CHECKMATER
#else
	if (underAttack)
	{
	  GenerateEscapeKing::generate(static_cast<NumEffectState>(state),moves);

	  if (moves.empty())
	  {
	    result = newIdNtesukiSuccess();
	    (*record)[passLeft] = result;
	    return;
	  }
	}
	else// !underAttack
#endif
	{
	  gdm.template generate<P>(state, moves, lastTo);
	  if (moves.empty())
	  {
#if USE_CHECKMATER
	    if(underAttack)
	    {
	      result = newIdNtesukiFail();
	      (*record)[passLeft] = result;
	      return;
	    }
#endif
	    //受けの候補手がない場合には，パスをしようとする
	    if (0 == passLeft)
	    {
	      //パスできない! → 攻撃は失敗
	      result = newIdNtesukiFail();
	      (*record)[passLeft] = result;
	      return;
	    }
	    
	    //パスをする
	    const Move pass = Move::PASS(state.getTurn());
	    state.changeTurn();
	    path.pushMove(pass);
	    attack<PlayerTraits<P>::opponent>(depthLeft, passLeft - 1, Position::STAND());
	    path.popMove(pass);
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
	  const Move m = moves[i];
#if GCC_BUG
	  if (m.isValid())
	  {
	  }
	  else
	  {
	    std::cerr << "warning: invalid move given to defense\n" << state << moves[i] << "\n";
	    continue;
	  }
#else
	  if (!m.isValid())
	  {
	    std::cerr << "warning: invalid move given to defense\n" << state << moves[i] << "\n";
	    continue;
	  }
#endif
	  DefenseHelper<IdNtesukiSearcher, P> helper(this, depthLeft, passLeft);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, m, helper);
	  if (isFail(result))
	  {
	    (*record)[passLeft] = result;
	    return;
	  }
	  else if (isUnknown(result))
	  {
	    unknown = true;
	    (*record)[passLeft] = result;
	    return;
	  }
	  assert(isSucceed(result));
	}
	if (unknown)
	{
	  result = newIdNtesukiUnknown(depthLeft);
	  (*record)[passLeft] = result;
	}
	else
	{
	  assert(isSucceed(result));
	  (*record)[passLeft] = result;
	}
      }
      
      template <Player P>
      int
      search()
      {
	result = newIdNtesukiUnknown(0);
	for (passLimit = 0; !isSucceed(result); ++passLimit)
	{
	  if (passLimit >= readUpTo) return -1;
	  result = newIdNtesukiUnknown(0);
	  for (depthLimit = 0; isUnknown(result); ++depthLimit)
	  {
	    nodeCount = 0;
	    attack<P>(depthLimit, passLimit, Position::STAND());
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

      int getNodeCount() const {return nodeCount; }
      IdNtesukiTable& getTable() { return table; }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
