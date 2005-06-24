/* progressEval.h
 */
#ifndef EVAL_PROGRESSEVAL_H
#define EVAL_PROGRESSEVAL_H

#include "osl/eval/pieceEval.h"
#include "osl/eval/ppair/piecePairPieceEval.h"
#include "osl/eval/endgame/attackDefense.h"
#include "osl/progress/effect5x3.h"
#include "osl/state/numEffectState.h"
namespace osl
{
  namespace eval
  {
    /**
     * 序盤と終盤の内分を使う評価関数.
     * 必要ができれば，序盤と終盤の評価関数をtemplate parameterにする．
     */
    class ProgressEval
    {
    public:
      typedef PiecePairPieceEval opening_eval_t;
      typedef endgame::AttackDefense endgame_eval_t;
      typedef progress::Effect5x3 progress_t;
    private:
      opening_eval_t opening_eval;
      endgame_eval_t endgame_eval;
      progress_t current_progress;
      int black_pawn;
      int white_pawn;
    public:

      ProgressEval(const NumEffectState& state) 
	: opening_eval(state), endgame_eval(state),
	  current_progress(state),
	  black_pawn(state.countPiecesOnStand(BLACK, PAWN)),
	  white_pawn(state.countPiecesOnStand(WHITE, PAWN))
      {
      }

      static bool initialized() 
      { 
	return opening_eval_t::initialized();
      } 
      static bool setUp(const char *filename)
      {
	return opening_eval_t::setUp(filename);
      }

      static int composeValue(int value_opening, int value_endgame, 
			      Progress16 progress16,
			      Progress16 black,
			      Progress16 white,
			      int black_p, int white_p)
      {
	assert(progress16.isValid());
	assert(black.isValid());
	assert(white.isValid());
	assert(value_opening % 2 == 0);
	assert(value_endgame % 2 == 0);
	//
	const int progressTable[16][16] = {
	  { 0, 1, 1, 3, 3, 4, 5, 5, 5, 5, 5, 5, 8, 9,10,10},
	  {-1, 0, 1, 2, 3, 4, 5, 5, 5, 5, 5, 5, 7, 8, 9,10},
	  {-1,-1, 0, 1, 2, 3, 2, 6, 5, 7, 8, 8, 7, 8, 8, 9},
	  {-3,-2,-1, 0, 1, 2, 2, 3, 7, 6, 8, 8, 6, 8, 8, 8},
	  {-3,-3,-2,-1, 0, 1, 2, 3, 4, 5, 4, 6, 6, 6, 8, 8},
	  {-4,-4,-3,-3,-1, 0, 1, 3, 4, 3, 5, 5, 6, 6, 8, 8},
	  {-5,-5,-2,-2,-2,-1, 0, 2, 3, 2, 3, 4, 6, 5, 8, 8},
	  {-5,-5,-6,-3,-3,-3,-2, 0, 1, 3, 4, 4, 7, 5, 8, 8},
	  {-5,-5,-5,-7,-4,-4,-3,-1, 0, 1, 3, 4, 5, 5, 7, 7},
	  {-5,-5,-7,-6,-5,-3,-2,-3,-1, 0, 1, 2, 5, 5, 7, 7},
	  {-5,-5,-8,-8,-4,-5,-3,-4,-3,-1, 0, 2, 4, 4, 6, 6},
	  {-5,-5,-8,-8,-6,-5,-4,-4,-4,-2,-2, 0, 3, 4, 6, 6},
	  {-8,-7,-7,-6,-6,-6,-6,-7,-5,-5,-4,-3, 0, 3, 5, 6},
	  {-9,-8,-8,-8,-6,-6,-5,-5,-5,-5,-4,-4,-3, 0, 5, 6},
	  {-10,-9,-8,-8,-8,-8,-8,-8,-7,-7,-6,-6,-5,-5, 0, 4},
	  {-10,-10,-9,-8,-8,-8,-8,-8,-7,-7,-6,-6,-6,-6,-4, 0}
	};
	//
        int result = value_opening*(16-progress16.value())
	  + value_endgame*progress16.value();
	const int black_progress = black.value();
	const int white_progress = white.value();
	if (black_progress != white_progress)
	  {
	    //const int bonus = Ptype_Eval_Table.value(newPtypeO(BLACK, BISHOP));
	    //result += (bonus * 2 + Ptype_Eval_Table.value(newPtypeO(BLACK, PAWN))) * (white_progress - black_progress) * progress16.value() / 16;
	    result +=  32 * Ptype_Eval_Table.value(newPtypeO(BLACK, PAWN)) * progressTable[black_progress][white_progress];
	    result &= ~1;
	  }
	if (black_p > 1)
	{
	  result -= Ptype_Eval_Table.value(newPtypeO(BLACK, PAWN)) *
	    (black_p - 1) * progress16.value() / 32;
	}
	if (white_p > 1)
	{
	  result -= Ptype_Eval_Table.value(newPtypeO(WHITE, PAWN)) *
	    (white_p - 1) * progress16.value() / 32;
	}
	assert(result % 2 == 0);
	return result;
      }
      const Progress16 progress16() const { return current_progress.progress16(); }
      int value() const
      {
	assert(black_pawn >= 0);
	assert(white_pawn >= 0);
	return composeValue(opening_eval.value(), endgame_eval.value(), 
			    progress16(), current_progress.progress16(BLACK),
			    current_progress.progress16(WHITE),
			    black_pawn, white_pawn);
      }
      static void setValues(const SimpleState&, Progress16 progress16,
			    container::PieceValues&);
      static void setValues(const SimpleState& s, container::PieceValues& o);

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
	if (ptype == PAWN)
	{
	  if (state.getTurn() == BLACK)
	    black_pawn--;
	  else
	    white_pawn--;
	  assert(black_pawn >= 0);
	  assert(white_pawn >= 0);
	}
      }
      void doCaptureMove(const NumEffectState& state,
			 Position from, Position to, 
			 Piece victim,int promote_mask)
      {
	opening_eval.doCaptureMove(state,from,to,victim,promote_mask);
	endgame_eval.doCaptureMove(state,from,to,victim,promote_mask);
	current_progress.doCaptureMove(state,from,to,victim,promote_mask);
	if (unpromote(victim.ptype()) == PAWN)
	{
	  if (state.getTurn() == BLACK)
	    black_pawn++;
	  else
	    white_pawn++;
	  assert(black_pawn >= 0);
	  assert(white_pawn >= 0);
	}
      }
    public:
      static int infty()
      {
	assert(endgame_eval_t::infty() <= opening_eval_t::infty());
	// 序盤を使用
	return composeValue(opening_eval_t::infty(), 0, Progress16(0),
			    Progress16(0), Progress16(0), 0, 0);
      }

      static int captureValue(PtypeO ptypeO)
      {
	// 序盤を使用
	return composeValue(opening_eval_t::captureValue(ptypeO), 0, 
			    Progress16(0), Progress16(0), Progress16(0),
			    0, 0);
      }
    };

  } // namespace eval
} // namespace osl

#endif /* EVAL_PROGRESSEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
