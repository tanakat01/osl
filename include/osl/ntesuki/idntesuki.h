/* ntesuki.h
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

#include "osl/moveVector.h"
#include "osl/applyMoveWithPath.h"

//Table 等の使い方に関しては oracle prover が参考になりそう
//ApplyMove 系は quiescenceSearch が参考になりそう

#define NTESUKI_DEBUG 0

#include <string>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <unistd.h>

using namespace osl::checkmate;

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

      DualCheckMateSearcher<State ,DominanceTable> checkmater;
      PathEncoding path;

      enum NtesukiResult
	{
	  ntesukiNotFound = 0,
	  ntesukiFound = 1
	}
      result;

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
	
	void operator() (Position p)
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
	
	void operator() (Position p)
	{
	  (*searcher).template attack<PlayerTraits<P>::opponent>(depth + 1, passCount);
	}
      };
      
    public:
      NtesukiSearcher (State& state, int nodeLimit, bool verbose)
	: state(state), nodeLimit (nodeLimit), verbose (verbose),
	  checkmater (CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, false),
	  path (state.getTurn())
      {}

      template <Player P>
      void
      attack (int depth, int passCount)
      {
	assert (P == state.getTurn ());
	++nodeCount;

	if (depth > depthLimit)
	{
	  result = ntesukiNotFound;
	  return;
	}

#if NTESUKI_DEBUG
	std::cerr << "\nattack\t" << depth
		  << "\t" << passCount << "\n"
		  << state;
#endif
	//call checkmater to see if we don't have to search
	Move checkMateMove;
	const bool checkmate
	  = checkmater.template isWinningState<P>(nodeLimit, state,
						  path, checkMateMove);
	if (checkmate)
	{
	  result = ntesukiFound;
	  return;
	}

	MoveVector moves;
	GetAttackMoves::generate(static_cast<NumEffectState>(state), moves);

	if (moves.empty())
	{
	  result = ntesukiNotFound;
	  return;
	}

	for (size_t i=0; i < moves.size(); ++i)
	{
	  AttackHelper<NtesukiSearcher, P> helper(this, depth, passCount);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
	  if (ntesukiFound == result) return;
	}

	//all attacks failed one way or another
	assert(ntesukiNotFound == result);
      }

      template <Player P>
      void
      defence (int depth, int passCount)
      {
	assert (P == state.getTurn ());
	++nodeCount;

	if (depth > depthLimit)
	{
	  result = ntesukiNotFound;
	  return;
	}

#if NTESUKI_DEBUG
	std::cerr << "\ndefence\t" << depth
		  << "\t" << passCount << "\n"
		  << state;
#endif
	MoveVector moves;
	GetDefenceMoves::generate(static_cast<NumEffectState>(state), moves);

	/*
	 * 受けの候補手がない場合には，パスをする
	 */
	if (moves.empty())
	{
	  const Position myKingPosition 
	    = state.template getKingPosition<P>();
	  const bool meUnderAttack
	    = state.hasEffectBy(PlayerTraits<P>::opponent, myKingPosition);

	  if (meUnderAttack || passCount >= passLimit)
	  {
	    result = ntesukiNotFound;
	    return;
	  }

	  state.changeTurn();
	  path.pushMove(MOVE_INVALID);
	  attack<PlayerTraits<P>::opponent>(depth + 1, passCount + 1);
	  path.popMove(MOVE_INVALID);
	  state.changeTurn();
	  return;
	}
	    
	/*
	 * 受ける手の実行
	 */
	for (size_t i = 0; i < moves.size(); ++i)
	{
	  DefenceHelper<NtesukiSearcher, P> helper(this, depth, passCount);
	  ApplyMoveWithPath<P>::doUndoMove(state, path, moves[i], helper);
	  if (result == ntesukiNotFound) return;
	}

	assert (result == ntesukiFound);
      }

      template <Player P>
      int
      search ()
      {
	result = ntesukiNotFound;
	for (passLimit = 0; ntesukiNotFound == result; ++passLimit)
	{
#if NTESUKI_DEBUG
	  std::cerr << "\npass"<< passLimit;
#endif
	  nodeCount = 0;

	  int lastNodeCount = -1;
	  for (depthLimit = 0;
	       ntesukiNotFound == result && lastNodeCount < nodeCount;
	       depthLimit += 2)
	  {
#if NTESUKI_DEBUG
	    std::cerr << "\ndepth"<< depthLimit;
#endif
	    lastNodeCount = nodeCount;
	    nodeCount = 0;
	    attack<P>(0, 0);
#if NTESUKI_DEBUG
	    std::cerr << "\nresult\t" << result
		      << "\t" << nodeCount;
#endif
	  }
	}
	return --passLimit;
      }
      
      int
      searchSlow (Player P)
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
