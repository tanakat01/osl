/* probTable.tcc
 */
#ifndef _PROBTABLE_TCC
#define _PROBTABLE_TCC

#include "osl/category/probTable.h"
#include "osl/moveVector.h"
#include "osl/moveLogProbVector.h"
#include "osl/pieceEval.h"

template <class State> inline
int osl::category::ProbTable::
getProb(const State& state, Move m) const
{
  const int diff = PieceEval::
    computeDiffAfterMoveForRP(state, state.getTurn(), m);
  return getProbOfPieceValue(diff);
}

template <class State>
void osl::category::ProbTable::
addProbability(const State& state, 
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

#endif /* _PROBTABLE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
