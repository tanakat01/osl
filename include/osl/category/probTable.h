/* probTable.h
 */
#ifndef _PROBTABLE_H
#define _PROBTABLE_H

#include "osl/carray.h"
namespace osl
{
  class MoveVector;
  class MoveLogProbVector;
  namespace category
  {
    /**
     * 標準の確率表
     */
    struct ProbTable
    {
      /**
       * -2750以上32ごとのprobを与える。
       * @param 取り返し値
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
      int getProb(const State& state, Move m) const;
      
      template <class State>
      void addProbability(const State& state, 
			  const MoveVector& rawMoves, int limit,
			  MoveLogProbVector& out) const;
      
    };
  } // namespace category
} // osl


#endif /* _PROBTABLE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
