/* compositEval.h
 */
#ifndef _COMPOSITEVAL_H
#define _COMPOSITEVAL_H

#include "osl/eval/pieceEval.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/ppair/endgameEval.h"
#include "osl/progress/effect5x3.h"
#include "osl/state/numEffectState.h"
namespace osl
{
  namespace eval
  {
    /**
     * (unstable) 序盤と終盤の内分を使う評価関数.
     * 必要ができれば，序盤と終盤の評価関数をtemplate parameterにする．
     */
    class CompositEval
    {
    public:
      typedef PiecePairPieceEval opening_eval_t;
      typedef EndgameEval endgame_eval_t;
    private:
      opening_eval_t opening_eval;
      endgame_eval_t endgame_eval;
      progress::Effect5x3 current_progress;
    public:
      CompositEval(const NumEffectState& state) 
	: opening_eval(state), endgame_eval(state),
	  current_progress(state)
      {
      }

      static bool initialized() 
      { 
	return opening_eval_t::initialized() 
	  && endgame_eval_t::initialized();
      } 
      static bool setUp(const char *filename)
      {
	return opening_eval_t::setUp(filename)
	  && endgame_eval_t::setUp(filename);
      }

      static int composeValue(int value_opening, int value_endgame, 
			      int progress16)
      {
	assert(progress16 >= 0);
	assert(progress16 < 16);
	const int result = value_opening*progress16
	  + value_endgame*(16-progress16);
	assert(result % 2 == 0);
	return result;
      }
      int progress16() const { return current_progress.progress16(); }
      int value() const
      {
	return composeValue(opening_eval.value(), endgame_eval.value(), 
			    progress16()); 
      }
      /** 歩1枚の価値 MTDF が使う */
      static int pawnValue()
      {
	return PieceEval::pawnValue();
      }

      int diffWithMove(const NumEffectState& state, Move move) const
      {
	const int diff_opening = opening_eval_t::diffWithMove(state,move);
	const int diff_endgame = endgame_eval_t::diffWithMove(state,move);
	const int new_progress16
	  = current_progress.progress16AfterMove(state, move);
	assert(new_progress16 < 16);
	if (progress16() == new_progress16)
	  return composeValue(diff_opening, diff_endgame, new_progress16);
	return composeValue(opening_eval.value() + diff_opening,
			    endgame_eval.value() + diff_endgame,
			    new_progress16)
	  - value();
      }
      void doSimpleMove(const NumEffectState& state,
			Position from, Position to,  int promote_mask)
      {
	opening_eval.doSimpleMove(state,from,to,promote_mask);
	endgame_eval.doSimpleMove(state,from,to,promote_mask);
	current_progress.doSimpleMove(state,from,to,promote_mask);
      }
      void doDropMove(const NumEffectState& state,Position to,Ptype ptype)
      {
	opening_eval.doDropMove(state,to,ptype);
	endgame_eval.doDropMove(state,to,ptype);
	current_progress.doDropMove(state,to,ptype);
      }
      void doCaptureMove(const NumEffectState& state,
			 Position from, Position to, 
			 Piece victim,int promote_mask)
      {
	opening_eval.doCaptureMove(state,from,to,victim,promote_mask);
	endgame_eval.doCaptureMove(state,from,to,victim,promote_mask);
	current_progress.doCaptureMove(state,from,to,victim,promote_mask);
      }
    public:
      template <Player P>
      static int minusInfty()
      {
	assert(opening_eval_t::minusInfty<P>() 
	       == endgame_eval_t::minusInfty<P>());
	return opening_eval_t::minusInfty<P>();
      }

      static int captureValue(PtypeO ptypeO)
      {
	assert(opening_eval_t::captureValue(ptypeO)
	       == endgame_eval_t::captureValue(ptypeO));
	return opening_eval_t::captureValue(ptypeO);
      }
    };

  } // namespace eval
} // namespace osl

#endif /* _COMPOSITEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
