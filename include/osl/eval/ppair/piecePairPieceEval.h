/* piecePairPieceEval.h
 */
#ifndef EVAL_PPAIR_PIECEPAIRPIECEEVAL_H
#define EVAL_PPAIR_PIECEPAIRPIECEEVAL_H

#include "osl/eval/ppair/piecePairEval.h"
#include "osl/eval/ppair/piecePairTable.h"
#include "osl/eval/pieceEval.h"

namespace osl
{
  namespace eval
  {
    namespace ppair
    {
      class PiecePairPieceTable : public PiecePairTable<signed short>
      {
      public:
	PiecePairPieceTable();
	~PiecePairPieceTable();
	/**
	 * @return successful load
	 * @param filename PiecePairRawTable 用のファイル
	 */
	bool setUp(const char *filename) const;

	/** user must initialize this before use */
	static const PiecePairPieceTable Table;
      };

      /**
       * 評価関数: PiecePairRawEval + PieceEval の点数を加えたもの
       * - 持駒の点数は表以外で管理 (同じ種類の駒を複数もっていると問題が起こるため)
       */
      class PiecePairPieceEval : public PiecePairEval<PiecePairPieceEval,PiecePairPieceTable>
      {
      public:
	typedef PiecePairEval<PiecePairPieceEval, PiecePairPieceTable> base_t;
	explicit PiecePairPieceEval(const SimpleState& state) 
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
    using ppair::PiecePairPieceTable;
    using ppair::PiecePairPieceEval;
  } // namespace eval
} // namespace osl


#endif /* EVAL_PPAIR_PIECEPAIRPIECEEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
