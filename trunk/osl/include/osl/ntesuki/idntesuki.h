/* ntesuki.h
 */
#include "osl/checkmate/dualCheckMateSearcher.h"
#include "osl/checkmate/dominanceTable.h"
//#include "osl/move_generator/escape.h"

//#include "osl/record/record.h"
//#include "osl/record/csa.h"
//#include "osl/record/kisen.h"
#include "osl/hashEffectState.h"

#include "osl/moveVector.h"
//#include "osl/move_classifier/moveAdaptor.h"
//#include "osl/move_classifier/pawnDropCheckmate.h"
//#include "osl/move_classifier/safeMove.h"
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
	      typename GetEscapeMoves>
    class
    NtesukiSearcher
    {
      int limit;
      bool verbose;
      DualCheckMateSearcher<State ,DominanceTable> searcher;
      
    public:
      NtesukiSearcher (int limit, bool verbose)
	: limit (limit), verbose (verbose)
      {}

      template <Player P>
      bool
      checkmateOrMove (State state,
		       const int depth,
		       const int depthLimit)
      {
	check_assert (P == state.getTurn());
	
	if (depth > depthLimit)
	  {
	    return false;
	  }
#if 0
	else if (depth > hardDepthLimit)
	  {
	    /*
	     * hard depth limit に到達した場合には MOVE_MAX を返す
	     */
	    return MOVE_MAX;
	  }
	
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

	/* 自分の玉に利きがある場合にはあきらめる */
	{
	  const Position kingPosition 
	    = state.template getKingPosition <P> ();
	  if (state.hasEffectBy(PlayerTraits<P>::opponent, kingPosition))
	    {
	      return false;
	    }
	}
	
	/* 相手の玉に自分の利きがある */
	{
	  const Position opKingPosition 
	    = state.template getKingPosition <PlayerTraits<P>::opponent> ();
	  
	  if (state.template hasEffectBy <P> (opKingPosition))
	    {
	      return false;
	    }
	}
      
	/* 相手玉に詰みがあるか調べる */
	{
	  Move checkMateMove;
	  const PathEncoding myPath(P);
	  const bool checkmate = searcher.template isWinningState<P>(limit, state, myPath, checkMateMove);
	  if (checkmate)
	    {
	      return true;
	    }
	}
	
	/* 攻撃を続ける */
	{
	  MoveVector moves;
	  GetAttackMoves::generate(state, moves);
	  
	  if (moves.size () != 0)
	    {
	      for (size_t j = 0; j < moves.size (); ++j)
		{
		  DoUndoMoveLock doUndoMoveLock (state, moves [j]);
		  state.changeTurn();
		  bool attackSucceeded = checkmateOrMove <P> (state, depth + 1, depthLimit);
		  state.changeTurn();
		  if (attackSucceeded) return true;
		}
	    }
	}
	    
	/* 相手が逃げた後の手を生成する */
	{
	  MoveVector moves;
	  state.changeTurn ();
	  GetEscapeMoves::generate (state, moves);      
	  
	  if (moves.size () != 0)
	    {
	      for (size_t j = 0; j < moves.size (); ++j)
		{
		  DoUndoMoveLock doUndoMoveLock (state, moves [j]);
		  bool attackSucceeded = checkmateOrMove <P> (state, depth + 1, depthLimit + 2);

		  if (!attackSucceeded)
		    {
		      state.changeTurn();
		      return false;
		    }
		}
	      //all attacks succeeded
	      state.changeTurn();
	      return true;
	    }
	}
	return false;
      }

      template <Player P>
      int
      search (State state)
      {
	int depthLimit = 0;
	bool turnChanged = false;

	if (P != state.getTurn ())
	  {
	    turnChanged = true;
	    state.changeTurn ();
	  }

	while (false == checkmateOrMove <P> (state, 0, depthLimit))
	  ++depthLimit;

	if (turnChanged)
	  {
	    state.changeTurn ();
	  }
	return depthLimit;
      }
    };
  } //ntesuki
} //osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
