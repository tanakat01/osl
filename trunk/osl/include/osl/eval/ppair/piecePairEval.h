/* piecePairEval.h
 */
#ifndef _PIECE_PAIR_EVAL_H
#define _PIECE_PAIR_EVAL_H

#include "osl/eval/ppair/piecePairIndex.h"
#include "osl/eval/ptypeEvalTraits.h"
#include "osl/eval/evalTraits.h"
#include "osl/state/simpleState.h"
#include "osl/move.h"
#include "osl/misc/carray.h"


namespace osl
{
  namespace container
  {
    class PieceValues;
  } // container
  
  namespace eval
  {
    namespace ppair
    {
      /**
       * PiecePairEval の，template parameterに依存しない部分の
       * 共通の実装.
       */
      class PiecePairEvalBase
      {
      protected:
	int val;
	PiecePairEvalBase() : val(0)
	{
	}
	~PiecePairEvalBase()
	{
	}
      public:
	/** roundup は 2^n であること */
	static const int ROUND_UP = 64;
	static int roundUp(int v)
	{
	  return v & (~(ROUND_UP-1)); 
	}
	int value() const	{ return roundUp(val); }
	int rawValue() const { return val; }
      protected:
	static int minusInfty(Int2Type<BLACK>)
	{
	  /** CompositEval で足してもoverflowしない値にする */
	  return -3000000;
	}
	static int minusInfty(Int2Type<WHITE>)
	{
	  return -minusInfty(Int2Type<BLACK>());
	}
      public:
	template <Player P>
	static int minusInfty()
	{
	  return minusInfty(Int2Type<P>());
	}

	/** 歩1枚の価値 MTDF が使う */
	static int pawnValue()
	{
	  return PtypeEvalTraits<PAWN>::val; 
	}
      };

      /**
       * 駒のペアの統計情報を元にした評価関数.
       * - 必ず偶数
       * - 先手有利 +, 後手有利 -
       * @param Table PiecePairTable のどれかのinstatiationを想定
       */
      template <class Table>
      class PiecePairEval : public PiecePairEvalBase
      {
      public:
	explicit PiecePairEval(const SimpleState& state);

	/**
	 * 駒が old_index から new_index に動いたときの値の差分
	 * @param state 動く前の局面
	 * @param old_index 駒+移動元
	 * @param new_index 駒+移動先
	 */
	static int adjustPairs(const SimpleState& state,
			       unsigned int old_index, unsigned int new_index);    
	static int adjustPairs(const SimpleState& state, 
			       unsigned int old_index, unsigned int old_index2, 
			       unsigned int new_index, unsigned int new_index2);
	/** この時 state は move する前
	 */
	void doSimpleMove(const SimpleState& state,Position from, Position to, 
			  int promote_mask);
	static int diffAfterSimpleMove(const SimpleState& state,
				       Position from, Position to, 
				       int promote_mask)
	{
	  const Piece old_piece=state.getPieceAt(from);
	  const PtypeO newPtypeO = promoteWithMask(old_piece.ptypeO(), promote_mask);
	  const unsigned int old_index = PiecePairIndex::indexOf(old_piece);
	  const unsigned int new_index = PiecePairIndex::indexOf(to, newPtypeO);
	  return adjustPairs(state, old_index, new_index);
	}
	void doDropMove(const SimpleState& state,Position to,Ptype ptype);
	static int diffAfterDropMove(const SimpleState& state,Position to,PtypeO ptypeo)
	{
	  const unsigned int old_index = PiecePairIndex::indexOf(Position::STAND(), ptypeo);
	  const unsigned int new_index = PiecePairIndex::indexOf(to, ptypeo);
	  return adjustPairs(state, old_index, new_index);
	}
	void doCaptureMove(const SimpleState& state,Position from, Position to, 
			   Piece victim,int promote_mask);
	static int diffAfterCaptureMove(const SimpleState& state,
					Position from, Position to, 
					PtypeO victim,int promote_mask)
	{
	  const Piece old_piece=state.getPieceAt(from);
	  const PtypeO newPtypeO = promoteWithMask(old_piece.ptypeO(), promote_mask);
	  const unsigned int old_index = PiecePairIndex::indexOf(old_piece);
	  const unsigned int new_index = PiecePairIndex::indexOf(to, newPtypeO);

	  const unsigned int indexVictim = PiecePairIndex::indexOf(to, victim);
	  const unsigned int indexCaptured = 
	    PiecePairIndex::indexOf(Position::STAND(), captured(victim));
	  return adjustPairs(state, old_index, indexVictim, 
			     new_index, indexCaptured);
	}
	static int diffWithMove(const SimpleState& state, Move move)
	{
	  const Position from=move.from();
	  const Position to=move.to();
	  if (from.isPieceStand())
	    return diffAfterDropMove(state, to,move.ptypeO());

	  const Ptype ptypeCaptured=move.capturePtype();
	  if (ptypeCaptured != PTYPE_EMPTY)
	    return diffAfterCaptureMove(state, from, to,
					newPtypeO(alt(move.player()),
						  ptypeCaptured),
					move.promoteMask());

	  return diffAfterSimpleMove(state, from,to,move.promoteMask());
	}
	
	static void setValues(const SimpleState&, container::PieceValues&);
      };

    } // namespace ppair
  } // namespace eval
} // namespace osl

#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
