/* ntesuki.h
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dominanceTable.h"
#include "osl/hashEffectState.h"

#include "osl/moveVector.h"
#include "osl/doUndoMoveLock.h"

//#include "osl/stl/hash_map.h"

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
      int nodeLimit, depthLimit, defenceLimit;
      bool verbose;
      Move lastMove;
      DualCheckMateSearcher<State ,DominanceTable> searcher;
      int nodeCount;

      typedef
      enum
	{
	  depthLimitReached = 0,
	  noNtesukiFound = 0,
	  defenceLimitReached = 2,
	  ntesukiFound = 4
	}
      NtesukiResult;

    public:
      NtesukiSearcher (int nodeLimit, bool verbose)
	: nodeLimit (nodeLimit), verbose (verbose),
	  searcher (CHECKMATE_DEFAULT_TOTAL_NODE_LIMIT, false),
	  nodeCount (0)
      {}

      int getNodeCount() const
      {
	return nodeCount;
      }
      
      template <Player P>
      NtesukiResult
      checkmateOrMove (State state,
		       const int depth,
		       const int defenceDepth)
      {
	++nodeCount;
	check_assert (P == state.getTurn());
	
	if (depth > depthLimit)
	  {
	    return depthLimitReached;
	  }

#if 0
	HashKey hashKey = state.getHash();
	map_t::iterator sit = doneStates.find (hashKey);
	
	if (sit != doneStates.end ())
	  {
	    if (sit->second <= depth)
	      {
		return MOVE_INVALID;
	      }
	  }
	
	doneStates.insert (std::make_pair (hashKey, depth));
#endif

	/* 自分の玉に利きがある */
	const Position myKingPosition 
	  = state.template getKingPosition<P>();
	const bool meUnderAttack
	  = state.hasEffectBy(PlayerTraits<P>::opponent, myKingPosition);
	
	/* 相手の玉に利きがある */
	const Position opKingPosition 
	  = state.template getKingPosition <PlayerTraits<P>::opponent> ();
	const bool opUnderAttack
	  = state.template hasEffectBy<P>(opKingPosition);
      
	/* 相手玉に詰みがあるか調べる */
	if (!opUnderAttack)
	  {
	    Move checkMateMove;
	    const PathEncoding myPath(P);
	    const bool checkmate
	      = searcher.template isWinningState<P>(nodeLimit, state,
						    myPath, checkMateMove);
	    if (checkmate)
	      {
		return ntesukiFound;
	      }
	  }
	
	/* 攻撃を続ける */
	if (!opUnderAttack)
	  {
	    MoveVector moves;
	    GetAttackMoves::generate(state, moves);

	    if (moves.size () != 0)
	      {
		for (size_t j = 0; j < moves.size (); ++j)
		  {
		    DoUndoMoveLock doUndoMoveLock (state, moves [j]);
		    state.changeTurn();
		    NtesukiResult attackResult =
		      checkmateOrMove <P> (state, depth + 1, defenceLimit);
		    state.changeTurn();
		    if (ntesukiFound == attackResult)
		      {
			lastMove = moves [j];
			return ntesukiFound;
		      }
		  }
	      }
	  }
	    
	if (meUnderAttack)
	  {
	    return noNtesukiFound;
	  }

	if (defenceDepth > defenceLimit)
	  {
	    state.changeTurn ();
	    return defenceLimitReached;
	  }

	/* 相手が逃げた後の手を生成する */
	{
	  MoveVector moves;
	  state.changeTurn ();
	  GetDefenceMoves::generate (state, moves);      
	  
	  if (moves.size () != 0)
	    {
	      for (size_t j = 0; j < moves.size (); ++j)
		{
		  DoUndoMoveLock doUndoMoveLock (state, moves [j]);
		  NtesukiResult defenceResult
		    = checkmateOrMove <P> (state, depth + 1, defenceDepth + 1);

		  if (defenceResult != ntesukiFound)
		    {
		      state.changeTurn();
		      return defenceResult;
		    }
		}
	      //all attacks succeeded
	      state.changeTurn();
	      return ntesukiFound;
	    }
	}
	return noNtesukiFound;
      }

      template <Player P>
      int
      search (State state)
      {
	bool turnChanged = false;

	if (P != state.getTurn ())
	  {
	    turnChanged = true;
	    state.changeTurn ();
	  }

	depthLimit = -1;
	NtesukiResult result = noNtesukiFound;
	while (ntesukiFound != result)
	  {
	    ++depthLimit;
	    result = defenceLimitReached;
	    defenceLimit = -1;
	    while (defenceLimitReached == result)
	      {
		++defenceLimit;
		nodeCount = 0;
		result = checkmateOrMove <P> (state, 0, 0);
	      }
	  }
	assert (ntesukiFound == result);

	if (turnChanged)
	  {
	    state.changeTurn ();
	  }
	return depthLimit;
      }

      
      int
      searchSlow (Player P, State state)
      {
	if (P == BLACK)
	  {
	    return search<BLACK>(state);
	  }
	else
	  {
	    return search<WHITE>(state);
	  }
      }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
