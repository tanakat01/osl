/* piecePairEval.h
 */
#ifndef _PIECE_PAIR_EVAL_H
#define _PIECE_PAIR_EVAL_H

#include "osl/piece.h"
#include "osl/board.h"
#include "osl/move.h"
#include "osl/evalTraits.h"
#include <limits>
#include <cassert>
namespace osl
{
  class PiecePairEvalTable
  {
  public:
    static const unsigned int maxPieceIndex = 82*(PTYPE_MAX-1)*2;
    static const unsigned int maxPairIndex = maxPieceIndex*maxPieceIndex;
  private:
    mutable int values[maxPairIndex];
  public:
    PiecePairEvalTable();
    ~PiecePairEvalTable();

    /** 適当にスケーリングすること */
    void loadFromTextFile(const char *filename) const;
    void writeInTextFile(const char *filename) const;
    
    static unsigned int indexOf(unsigned int i1, unsigned int i2)
    {
      return i1*maxPieceIndex + i2;
    }
    static unsigned int indexOf(Player player, Position pos, Ptype ptype)
    {
      int positionIndex = 0;
      if (pos)
      {
	const int x = getX(pos);
	const int y = getY(pos); // 1..9
	positionIndex = ((x-1)*9+y);
      }
      const int playerBias = (player == BLACK) ? 0 : (PTYPE_MAX-1);
      const int result = positionIndex*(ptype-2 + playerBias);
      return result;
    }
    static unsigned int indexOf(Piece piece)
    {
      const Position pos = getPosition(piece);
      const Player owner = getOwner(piece);
      return indexOf(owner, pos, getPtype(piece));
    }
    static unsigned int indexOf(Piece p1, Piece p2)
    {
      return indexOf(indexOf(p1), indexOf(p2));
    }
    int& valueOf(unsigned int i1, unsigned int i2)
    {
      const unsigned int index = indexOf(i1,i2);
      assert((0 <= index) && (index < maxPairIndex));
      return values[index];
    }
    int& valueOf(Piece p1, Piece p2)
    {
      const unsigned int index = indexOf(p1,p2);
      assert((0 <= index) && (index < maxPairIndex));
      return values[index];
    }
    int valueOf(Piece p1, Piece p2) const
    {
      const unsigned int index = indexOf(p1,p2);
      assert((0 <= index) && (index < maxPairIndex));
      return values[index];
    }
  };

  /** user must initialize this befor use */
  extern const PiecePairEvalTable piecePairEvalTable;	

  /**
   * 駒のペアの統計情報を元にした評価関数
   * 必ず偶数
   * 先手有利 +, 後手有利 -
   */
  class PiecePairEval {
    int val;
  public:
    template<class State>
    PiecePairEval(State const& state);
    int getVal() const{ /* assert(isEvalValueConsistent(val)); */ return val; }
    /**
     * SOMA 相当のコードを書くと重いだろうか
     */
    template<class State,Player P>
    int computeValWithMove(State& state,Move move) const;

    /**
     * 駒が indexOld から indexNew に動いたときの値の調整
     * @param state 動く前の局面
     * @param indexOld 駒+移動元
     * @param indexNew 駒+移動先
     */
    template<class State>
    void adjustPairs(const State& state, unsigned int indexOld, unsigned int indexNew)
    {
      for(int i=0;i<PIECE_SIZE;i++) {
	const unsigned int target = PiecePairEvalTable::indexOf(state.getPieceOf(i));
	if (target != indexOld)
	  val += piecePairEvalTable.valueOf(target, indexNew);
	val -= piecePairEvalTable.valueOf(target, indexOld);
      }
      val += piecePairEvalTable.valueOf(indexNew, indexNew);
    }
    template<class State>
    void adjustPairs(const State& state, 
		     unsigned int indexOld, unsigned int indexOld2, 
		     unsigned int indexNew, unsigned int indexNew2)
    {
      for(int i=0;i<PIECE_SIZE;i++) {
	const unsigned int target = PiecePairEvalTable::indexOf(state.getPieceOf(i));
	if ((target != indexOld) && (target != indexOld2))
	{
	  val += piecePairEvalTable.valueOf(target, indexNew);
	  val += piecePairEvalTable.valueOf(target, indexNew2);
	}
	val -= piecePairEvalTable.valueOf(target, indexOld);
	val -= piecePairEvalTable.valueOf(target, indexOld2);
      }
      val += piecePairEvalTable.valueOf(indexNew, indexNew);
      val += piecePairEvalTable.valueOf(indexNew, indexNew2);
      val += piecePairEvalTable.valueOf(indexNew2, indexNew2);
    }
    
    /** この時 state は move する前
     *
     * newPtype は もっと綺麗に求められないだろうか
     */
    template<class State> 
    void doSimpleMove(State const& state,Position from, Position to, int promoteMask){
      assert(state.getPieceAt(from) != PIECE_EMPTY);
      assert(state.getPieceAt(to) == PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(from);
      const Piece newPiece=promoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getPlayer(oldPiece);
      const Ptype newPtype = getPtype(newPtype);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, to, newPtype);
      adjustPairs(indexOld, indexNew);
    }
    /** この時 state は undo する前 
     * from から to に戻るので undoSimpleMove とは from と to の扱いが逆
     */
    template<class State> 
    void undoSimpleMove(State const& state,Position from, Position to, int promoteMask){
      assert(state.getPieceAt(to) != PIECE_EMPTY);
      assert(state.getPieceAt(from) == PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(to);
      const Piece newPiece=unpromoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getPlayer(oldPiece);
      const Ptype newPtype = getPtype(newPtype);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, from, newPtype);
      adjustPairs(indexOld, indexNew);
    }
    template<class State> 
    void doPutMove(State const& state,Position to,Ptype ptype){
      assert(state.getPieceAt(from) != PIECE_EMPTY);
      assert(state.getPieceAt(to) == PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(from);
      const Player player = getPlayer(oldPiece);
      const Ptype newPtype = getPtype(newPtype);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, to, newPtype);
      adjustPairs(indexOld, indexNew);
    }
    template<class State> 
    void undoPutMove(State const& state,Position to,Ptype ptype){
      assert(state.getPieceAt(to) != PIECE_EMPTY);
      assert(state.getPieceAt(from) == PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(to);
      const Piece newPiece=unpromoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getPlayer(oldPiece);
      const Ptype newPtype = getPtype(newPtype);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, from, newPtype);
      adjustPairs(indexOld, indexNew);
    }
    template<class State> 
    void doCaptureMove(State const& state,Position from, Position to, Piece victim,int promoteMask){
      assert(state.getPieceAt(from) != PIECE_EMPTY);
      assert(state.getPieceAt(to) != PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(from);
      const Piece newPiece=promoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getPlayer(oldPiece);
      const Ptype newPtype = getPtype(newPtype);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, to, newPtype);

      const unsigned int indexVictim = PiecePairEvalTable::indexOld(victim);
      const unsigned int indexCaptured = 
	PiecePairEvalTable::indexOld(player, OFFBOARD, unpromote(getPtype(victim)));
      adjustPairs(indexOld, indexVictim, indexNew, indexCaptured);
    }
    template<class State> 
    void undoCaptureMove(State const& state,Position from, Position to, Ptype capturePtype,int promoteMask){
      assert(state.getPieceAt(to) != PIECE_EMPTY);
      assert(state.getPieceAt(from) == PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(to);
      const Piece newPiece=unpromoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getPlayer(oldPiece);
      const Ptype newPtype = getPtype(newPtype);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, from, newPtype);

      const unsigned int indexDiscarded = PiecePairEvalTable::indexOf(player, OFFBOARD, capturePtype);
      const unsigned int indexRevived = PiecePairEvalTable::indexOf(alt(player), to, capturePtype);
      adjustPairs(indexOld, indexDiscarded, indexNew, indexRevived);
    }

  private:
    static int minusInfty(Int2Type<BLACK>)
    {
      return std::numeric_limits<int>::min();
    }
    static int minusInfty(Int2Type<WHITE>)
    {
      return std::numeric_limits<int>::max();
    }
  public:
    template <Player P>
    static int minusInfty()
    {
      return minusInfty(Int2Type<P>());
    }
  };

  // あとで tcc に分離
  template<class State>
  PiecePairEval::PiecePairEval(State const& state) 
    : val(0)
  {
    for(int i=0;i<PIECE_SIZE;i++){
      for(int j=i;j<PIECE_SIZE;j++){
	val += piecePairEvalTable.valueOf(state.getPieceOf(i), 
					  state.getPieceOf(j));
      }
    }
  }

  template<class State,Player P>
  int PiecePairEval::    
  computeValWithMove(State& state,Move move) const
  {
    Position to=getTo(move);
    const bool kingIsMated = state.template kingCanBeCaptured<P>();
    
    if ((! state.hasEffectBy(alt(P),to))
	&& (! kingIsMated)) {
      const int val = getVal()+diffWithMove(move);
      // assert(isEvalValueConsistent(val));
      return val;
    }
    state.doMove(move);
    int val=getVal();
    if (state.template kingCanBeCaptured<P>()) 
    {
      // 動いた結果王が取られたら負け
      val = minusInfty<P>()+EvalTraits<P>::delta*2;
      goto undo_and_return_val;
    }
    else
    {
      // ここにSOMA のコードを書くかもしれない
    }
  undo_and_return_val:
    state.undoMove(move);
    assert(isEvalValueConsistent(val));
    return val;
  }
} // namespace osl


#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
