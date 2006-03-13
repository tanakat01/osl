/* pawnBonus.h
 */
#ifndef EVAL_PAWNBONUS_H
#define EVAL_PAWNBONUS_H

#include "osl/eval/pieceEval.h"
#include "osl/progress/progress16.h"
#include "osl/state/simpleState.h"
#include <boost/static_assert.hpp>

namespace osl
{
  namespace eval
  {
    /**
     * 歩切れなどの評価
     */
    class PawnBonus
    {
      CArray<int,2> pawn_on_stand;
      CArray<int,2> pawns;
    public:
      PawnBonus(const SimpleState& state) 
      {
	pawn_on_stand[playerToIndex(BLACK)] = state.countPiecesOnStand(BLACK, PAWN);
	pawn_on_stand[playerToIndex(WHITE)] = state.countPiecesOnStand(WHITE, PAWN);
	pawns[playerToIndex(BLACK)] = 0;
	pawns[playerToIndex(WHITE)] = 0;
	for (int i = PtypeTraits<PAWN>::indexMin;
	     i < PtypeTraits<PAWN>::indexLimit; i++)
	{
	  const Piece pawn = state.getPieceOf(i);
	  if (pawn.owner() == BLACK)
	    pawns[playerToIndex(BLACK)]++;
	  else
	    pawns[playerToIndex(WHITE)]++;
	}
      }
      static int value(Progress16 progress16,
		       int black_pawn, int white_pawn,
		       int black_pawn_total, int white_pawn_total)
      {
	int result = 0;
	if (black_pawn > 1)
	  {
	    result -=  (black_pawn - 1) * progress16.value() * ( PtypeEvalTraits<PAWN>::val / 32) ;
	  }
	else if (black_pawn == 0 && black_pawn_total < white_pawn_total){
	  result -= PtypeEvalTraits<PAWN>::val / 2;
	}
	if (white_pawn > 1)
	  {
	    result += (white_pawn - 1) * progress16.value() * 
	      (PtypeEvalTraits<PAWN>::val / 32);
	  }
	else if (white_pawn == 0 && white_pawn_total < black_pawn_total){
	  result += PtypeEvalTraits<PAWN>::val / 2;
	}
	return result;
      }
      int value(Progress16 progress16) const { 
	assert(pawn_on_stand[playerToIndex(BLACK)] >= 0);
	assert(pawn_on_stand[playerToIndex(WHITE)] >= 0);
	return value(progress16, 
		     pawn_on_stand[playerToIndex(BLACK)], 
		     pawn_on_stand[playerToIndex(WHITE)],
		     pawns[playerToIndex(BLACK)], pawns[playerToIndex(WHITE)]);
      }

      void doSimpleMove(const SimpleState&, Position, Position, int)
      {
      }
      void doDropMove(const SimpleState& state, Position, Ptype ptype)
      {
	if (ptype == PAWN)
	{
	  pawn_on_stand[playerToIndex(state.getTurn())]--;
	  assert(pawn_on_stand[playerToIndex(BLACK)] >= 0);
	  assert(pawn_on_stand[playerToIndex(WHITE)] >= 0);
	}
      }
      void doCaptureMove(const SimpleState& state, Position, Position, 
			 Piece victim, int)
      {
	if (unpromote(victim.ptype()) == PAWN)
	{
	  pawn_on_stand[playerToIndex(state.getTurn())]++;
	  pawns[playerToIndex(state.getTurn())]++;
	  pawns[playerToIndex(alt(state.getTurn()))]--;
	  assert(pawns[playerToIndex(BLACK)] + pawns[playerToIndex(WHITE)] == 18);
	  assert(pawn_on_stand[playerToIndex(BLACK)] >= 0);
	  assert(pawn_on_stand[playerToIndex(WHITE)] >= 0);
	}
      }
    };

  } // namespace eval
} // namespace osl

#endif /* EVAL_PAWNBONUS_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
