/* piecePairEval.h
 */
#ifndef _PIECE_PAIR_EVAL_H
#define _PIECE_PAIR_EVAL_H

#include "osl/piece.h"
#include "osl/board.h"
#include "osl/move.h"
#include "osl/evalTraits.h"
#include <cassert>

// 一部の定義は .tcc にある

namespace osl
{
  /**
   * [Position*(Player*Ptype)] ^2
   *
   * TODO:
   * - PtypeO を使って書き直す
   * - 格納形式を signed char にして読込を速くする
   */
  class PiecePairEvalTable
  {
  public:
    static const unsigned int maxPositionIndex = 82;
    static const unsigned int maxPlayerPtypeIndex = (PTYPE_MAX-1)*2;
    static const unsigned int maxPieceIndex = maxPositionIndex*maxPlayerPtypeIndex;
    static const unsigned int maxPairIndex = maxPieceIndex*maxPieceIndex;
  private:
    /** const object に対して，データの変更は不可，読み込みは許可するために
     * mutable にする．
     */
    mutable int values[maxPairIndex];
  public:
    PiecePairEvalTable();
    ~PiecePairEvalTable();

    /** 読み込むときに log スケーリングする 
     * @return successful load
     * @param sameOwnerPairBonus 同じ所有者の駒同士の関係に 
     *   BLACK なら +, WHITE なら - する (駒台以外)
     * @param sameOwnerPairBonusOffBoard 同駒台
     * @param differentOwnerAdjustment 異なる所有者の駒同士の関係に 
     *   元の値が正なら +, 負なら - する (駒台以外)
     * @param differentOwnerAdjustmentOffBoard 同駒台
     */
    bool loadFromTextFile(const char *filename, 
			  int sameOwnerPairBonus=0, 
			  int sameOwnerPairBonusOffBoard=0, 
			  int differentOwnerAdjustment=0,
			  int differentOwnerAdjustmentOffBoard=0) const;
    void writeInTextFile(const char *filename) const;
    
    static unsigned int indexOf(unsigned int i1, unsigned int i2)
    {
      return i1*maxPieceIndex + i2;
    }
    static unsigned int positionIndexOf(Position pos)
    {
      int positionIndex = 0;
      if (pos)
      {
	const int x = getX(pos);
	const int y = getY(pos); // 1..9
	positionIndex = ((x-1)*9+y); // 1..81
      }
      return positionIndex;
    }
    static unsigned int playerPtypeIndexOf(Player player, Ptype ptype)
    {
      // newPtypeO(player,ptype) + 15 を使うと良いかもとも思ったが
      // テーブルがちょっと大きくなる
      const int playerBias = (player == BLACK) ? 0 : (PTYPE_MAX-1);
      return ptype-2 + playerBias;
    }
    static unsigned int indexOf(Player player, Position pos, Ptype ptype)
    {
      const int result = positionIndexOf(pos)+maxPositionIndex*playerPtypeIndexOf(player, ptype);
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
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert((0 <= index) && (index < maxPairIndex));
#endif
      return values[index];
    }
    int& valueOf(Piece p1, Piece p2)
    {
      const unsigned int index = indexOf(p1,p2);
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert((0 <= index) && (index < maxPairIndex));
#endif
      return values[index];
    }
    int valueOf(unsigned int i1, unsigned int i2) const
    {
      const unsigned int index = indexOf(i1,i2);
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert((0 <= index) && (index < maxPairIndex));
#endif
      return values[index];
    }
    int valueOf(Piece p1, Piece p2) const
    {
      const unsigned int index = indexOf(p1,p2);
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert((0 <= index) && (index < maxPairIndex));
#endif
      return values[index];
    }

    /**
     * Note: SimpleState 依存
     * SimpleState は id が onboard にないと，getPieceOf(id) が無効なので workaround
     */
    template <class State>
    static unsigned int getIndexOfPieceNum(State& s, int id)
    {
      const PieceMask& blackPieces = s.getOffBoardMask(BLACK);
      if (blackPieces.isSet(id))
	return indexOf(BLACK, OFFBOARD, numTable.getPtype(id));

      const PieceMask& whitePieces = s.getOffBoardMask(WHITE);
      if (whitePieces.isSet(id))
	return indexOf(WHITE, OFFBOARD, numTable.getPtype(id));

      return indexOf(s.getPieceOf(id));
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

    /** 実現確率探索用 */
    template<class State,Player P>
    int computeDiffAfterMoveForRP(State& state,Move move) const
    {
      // 今のところ実現確率には pieceEval しか役に立たない
      return 0;			
    }

    /**
     * 駒が indexOld から indexNew に動いたときの値の差分
     * @param state 動く前の局面
     * @param indexOld 駒+移動元
     * @param indexNew 駒+移動先
     */
    template<class State>
    static int adjustPairs(const State& state, 
			   unsigned int indexOld, unsigned int indexNew)
    {
      int diff = 0;
      for(int i=0;i<PIECE_SIZE;i++) {
	const unsigned int target = 
	  PiecePairEvalTable::getIndexOfPieceNum(state, i);
	diff -= piecePairEvalTable.valueOf(target, indexOld);
	// 以下は target==indexOld で1回以上(駒台)マッチ
	diff += piecePairEvalTable.valueOf(target, indexNew);
      }
      diff -= piecePairEvalTable.valueOf(indexOld, indexNew); // 足しすぎた分
      diff += piecePairEvalTable.valueOf(indexNew, indexNew);
      return diff;
    }
    template<class State>
    static int adjustPairs(const State& state, 
		     unsigned int indexOld, unsigned int indexOld2, 
		     unsigned int indexNew, unsigned int indexNew2)
    {
      int diff = 0;
      for(int i=0;i<PIECE_SIZE;i++) {
	const unsigned int target = 
	  PiecePairEvalTable::getIndexOfPieceNum(state, i);
	diff += piecePairEvalTable.valueOf(target, indexNew);
	diff += piecePairEvalTable.valueOf(target, indexNew2);
	diff -= piecePairEvalTable.valueOf(target, indexOld);
	diff -= piecePairEvalTable.valueOf(target, indexOld2);
      }

      diff -= piecePairEvalTable.valueOf(indexOld, indexNew);
      diff -= piecePairEvalTable.valueOf(indexOld, indexNew2);
      diff -= piecePairEvalTable.valueOf(indexOld2, indexNew);
      diff -= piecePairEvalTable.valueOf(indexOld2, indexNew2);
      diff += piecePairEvalTable.valueOf(indexOld, indexOld2);

      diff += piecePairEvalTable.valueOf(indexNew, indexNew);
      diff += piecePairEvalTable.valueOf(indexNew, indexNew2);
      diff += piecePairEvalTable.valueOf(indexNew2, indexNew2);
      return diff;
    }
    
    /** この時 state は move する前
     *
     * newPtype は もっと綺麗に求められないだろうか
     */
    template<class State> 
    void doSimpleMove(State const& state,Position from, Position to, int promoteMask){
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert(state.getPieceAt(from) != PIECE_EMPTY);
      assert(state.getPieceAt(to) == PIECE_EMPTY);
#endif
      val += diffAfterSimpleMove(state, from, to, promoteMask);
    }
    template<class State> 
    static int diffAfterSimpleMove(State const& state,
				   Position from, Position to, int promoteMask)
    {
      const Piece oldPiece=state.getPieceAt(from);
      const Piece newPiece=promoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getOwner(oldPiece);
      const Ptype newPtype = getPtype(newPiece);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, to, newPtype);
      return adjustPairs(state, indexOld, indexNew);
    }
    /** この時 state は undo する前 
     * from から to に戻るので undoSimpleMove とは from と to の扱いが逆
     */
    template<class State> 
    void undoSimpleMove(State const& state,Position from, Position to, int promoteMask){
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert(state.getPieceAt(to) != PIECE_EMPTY);
      assert(state.getPieceAt(from) == PIECE_EMPTY);
#endif
      const Piece oldPiece=state.getPieceAt(to);
      const Piece newPiece=unpromoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getOwner(oldPiece);
      const Ptype newPtype = getPtype(newPiece);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, from, newPtype);
      val += adjustPairs(state, indexOld, indexNew);
    }
    template<class State> 
    void doPutMove(State const& state,Position to,Ptype ptype){
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert(state.getPieceAt(to) == PIECE_EMPTY);
#endif
      val += diffAfterPutMove(state, to, ptype);
    }
    template<class State> 
    static int diffAfterPutMove(State const& state,Position to,Ptype ptype)
    {
      const Player player = state.getTurn();
      const unsigned int indexOld = PiecePairEvalTable::indexOf(player, OFFBOARD, ptype);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, to, ptype);
      return adjustPairs(state, indexOld, indexNew);
    }
    template<class State> 
    void undoPutMove(State const& state,Position to,Ptype ptype){
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert(state.getPieceAt(to) != PIECE_EMPTY);
#endif
      const Player player = state.getTurn();
      const unsigned int indexOld = PiecePairEvalTable::indexOf(state.getPieceAt(to));
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, OFFBOARD, ptype);
      val += adjustPairs(state, indexOld, indexNew);
    }
    template<class State> 
    void doCaptureMove(State const& state,Position from, Position to, Piece victim,int promoteMask){
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert(state.getPieceAt(from) != PIECE_EMPTY);
      assert(state.getPieceAt(to) != PIECE_EMPTY);
#endif
      val += diffAfterCaptureMove(state, from, to, victim, promoteMask);
    }
    template<class State> 
    static int diffAfterCaptureMove(State const& state,
				    Position from, Position to, 
				    Piece victim,int promoteMask)
    {
      const Piece oldPiece=state.getPieceAt(from);
      const Piece newPiece=promoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getOwner(oldPiece);
      const Ptype newPtype = getPtype(newPiece);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, to, newPtype);

      const unsigned int indexVictim = PiecePairEvalTable::indexOf(victim);
      const unsigned int indexCaptured = 
	PiecePairEvalTable::indexOf(player, OFFBOARD, unpromote(getPtype(victim)));
      return adjustPairs(state, indexOld, indexVictim, indexNew, indexCaptured);
    }
    template<class State> 
    void undoCaptureMove(State const& state,Position from, Position to, Ptype capturePtype,int promoteMask){
#ifdef PIECE_PAIR_EXTRA_DEBUG
      assert(state.getPieceAt(to) != PIECE_EMPTY);
      assert(state.getPieceAt(from) == PIECE_EMPTY);
#endif
      const Piece oldPiece=state.getPieceAt(to);
      const Piece newPiece=unpromoteWithMask(oldPiece,promoteMask); // pos が不正確
      const Player player = getOwner(oldPiece);
      const Ptype newPtype = getPtype(newPiece);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(player, from, newPtype);

      const unsigned int indexDiscarded = PiecePairEvalTable::indexOf(player, OFFBOARD, unpromote(capturePtype));
      const unsigned int indexRevived = PiecePairEvalTable::indexOf(alt(player), to, capturePtype);
      val += adjustPairs(state, indexOld, indexDiscarded, indexNew, indexRevived);
    }
    template <class State>
    int diffWithMove(const State& state, Move move) const
    {
      const Position from=getFrom(move);
      const Position to=getTo(move);
      if (from==OFFBOARD)
	return diffAfterPutMove(state, to,getPtype(move));

      const Ptype ptypeCaptured=getCapturePtype(move);
      if (ptypeCaptured != PTYPE_EMPTY)
	return diffAfterCaptureMove(state, from, to,
			     newPiece(alt(getPlayer(move)),
				      ptypeCaptured, 0, to), // 駒番号はいい加減，後日interfaceを直す
			     getPromoteMask(move));

      return diffAfterSimpleMove(state, from,to,getPromoteMask(move));
    }
  private:
    static int minusInfty(Int2Type<BLACK>)
    {
      /** CompositEval で足してもoverflowしない値にする */
      // std::numeric_limits<int>::min();
      return -3000000;
    }
    static int minusInfty(Int2Type<WHITE>)
    {
      // std::numeric_limits<int>::max();
      return -minusInfty(Int2Type<BLACK>());
    }
  public:
    template <Player P>
    static int minusInfty()
    {
      return minusInfty(Int2Type<P>());
    }

    /** 歩1枚の価値 MTDF が使う */
    int pawnValue() const
    {
      return 100; // ??
    }

    static bool isEvalValueConsistent(int v)
    {
      return betterThan<BLACK>(v, minusInfty<BLACK>())
	&& betterThan<WHITE>(v, minusInfty<WHITE>());
    }
  };
} // namespace osl


#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
