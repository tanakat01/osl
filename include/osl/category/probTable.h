/* probTable.h
 */
#ifndef _PROBTABLE_H
#define _PROBTABLE_H

#include "osl/carray.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include "osl/pieceEval.h"
namespace osl
{
  namespace category
  {
    struct ProbTable
    {
      /**
       * -2750以上32ごとのprobを与える。
       */
      const CArray<int,172> prob32;
      int getProbOfPieceValue(int diff) const
      {
	if (diff<-2750) 
	  return 1000;
	else if (diff>=2750) 
	  return 19;
	else
	{
	  const size_t index=(diff+2750)>>5;
	  return prob32[index];
	}
      }
      template <class State>
      int getProb(const State& state, Move m) const
      {
	  const int diff = PieceEval::
	    computeDiffAfterMoveForRP(state, state.getTurn(), m);
	  return getProbOfPieceValue(diff);
      }
      
      template <class State>
      void addProbability(const State& state, 
			  const MoveVector& rawMoves, int limit,
			  MoveLogProbVector& out) const
      {
	for (MoveVector::const_iterator p=rawMoves.begin(); 
	     p!=rawMoves.end(); ++p)
	{
	  const int moveProb = getProb(state, *p);
	  if (moveProb <= limit) 
	    out.push_back(*p, moveProb);
	}
      }
      
    };
  } // namespace category
} // osl


#endif /* _PROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
