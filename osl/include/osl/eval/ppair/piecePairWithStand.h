/* piecePairWithStand.h
 */
#ifndef EVAL_PPAIR_PIECEPAIRWITHSTAND_H
#define EVAL_PPAIR_PIECEPAIRWITHSTAND_H

#include "osl/eval/ppair/piecePairEval.h"
#include "osl/eval/pieceEval.h"

namespace osl
{
  namespace eval
  {
    namespace ppair
    {
      /**
       * 持駒の点数は表以外で管理するフレームワーク.  
       * 
       * (持駒の点数を表に書き込むと，同じ種類の駒を複数もっていると問
       * 題が起こるため)
       */
      template <class Table>
      class PiecePairWithStand
	: public PiecePairEval<PiecePairWithStand<Table>,Table>
      {
      public:
	typedef PiecePairEval<PiecePairWithStand<Table>, Table> base_t;
	explicit PiecePairWithStand(const SimpleState& state) 
	  : base_t(state)
	{
	  for (int i=0; i<Piece::SIZE; i++) 
	  {
	    const Piece piece = state.getPieceOf(i);
	    if (piece.isOnBoard())
	      continue;
	    base_t::val += Ptype_Eval_Table.value(piece.ptypeO());
	  }
	}
      protected:
	~PiecePairWithStand() {}
      public:
	static int diffAfterDropMove(const SimpleState& state,Position to,PtypeO ptypeo)
	{
	  return base_t::diffAfterDropMove(state,to,ptypeo) - Ptype_Eval_Table.value(ptypeo);
	}
	static int diffAfterCaptureMove(const SimpleState& state,
					Position from, Position to, 
					PtypeO victim,int promote_mask)
	{
	  return base_t::diffAfterCaptureMove(state,from,to,victim,promote_mask) 
	    - Ptype_Eval_Table.value(unpromote(victim));
	}
	static void setValues(const SimpleState&, container::PieceValues&);
      };
      
    } // namespace ppair
  } // namespace eval
} // namespace osl


#endif /* EVAL_PPAIR_PIECEPAIRWITHSTAND_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
