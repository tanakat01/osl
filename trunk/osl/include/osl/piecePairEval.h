/* piecePairEval.h
 */
#ifndef _PIECE_PAIR_EVAL_H
#define _PIECE_PAIR_EVAL_H

#include "osl/piece.h"
#include "osl/board.h"
#include "osl/move.h"
#include "osl/evalTraits.h"
#include "osl/positionCompressor.h"
#include "osl/carray.h"
#include <cassert>

#ifdef PIECE_PAIR_EXTRA_DEBUG
#  define piece_pair_assert(x) assert(x)
#else
#  define piece_pair_assert(x)
#endif

// 一部の定義は .tcc にある

namespace osl
{
  /**
   * [Position*(Player*Ptype==PtypeO)] ^2
   */
  class PiecePairEvalTable
  {
  public:
    static const unsigned int maxPositionIndex = 82;
    static const unsigned int maxPtypeOIndex = PTYPEO_MAX - PTYPEO_MIN + 1;
    static const unsigned int maxPieceIndex = maxPositionIndex*maxPtypeOIndex;
    static const unsigned int maxPairIndex = maxPieceIndex*maxPieceIndex;
  private:
    /** 
     * const object に対して，データの変更は不可，読み込みは許可するために
     * mutable にする．
     */
    mutable CArray<signed char, maxPairIndex> values;
  public:
    PiecePairEvalTable();
    ~PiecePairEvalTable();

    /**
     * 既に log を取られたデータを扱う
     * @return successful load
     */
    bool loadFromBinaryFile(const char *filename) const;
    void writeInBinaryFile(const char *filename) const;
    
    static unsigned int indexOf(unsigned int i1, unsigned int i2)
    {
      return i1*maxPieceIndex + i2;
    }
    static unsigned int canonicalIndexOf(unsigned int i1, unsigned int i2)
    {
      if (i1 > i2)
	std::swap(i1,i2);
      return indexOf(i1,i2);
    }
    /** 逆変換 */
    static void meltIndex(unsigned int index, 
			  unsigned int& i1, unsigned int& i2)
    {
      i1 = index / maxPieceIndex;
      i2 = index % maxPieceIndex;
    }
    static unsigned int positionIndexOf(Position pos)
    {
      unsigned int result = PositionCompressor::compress(pos);
      assert(result < maxPositionIndex);
      return result;
    }
    static unsigned int ptypeOIndexOf(PtypeO ptypeo)
    {
      return ptypeo - PTYPEO_MIN;
    }
    static unsigned int indexOf(Position pos, PtypeO ptypeo)
    {
      const int result = ptypeOIndexOf(ptypeo)
	+ maxPtypeOIndex*positionIndexOf(pos);
      return result;
    }
    /** 逆変換 */
    static void meltIndex(unsigned int index, Position& pos, PtypeO& ptypeo)
    {
      ptypeo = static_cast<PtypeO>((index % maxPtypeOIndex)+PTYPEO_MIN);
      pos    = PositionCompressor::melt(index / maxPtypeOIndex);
    }

    static unsigned int indexOf(Piece piece)
    {
      return indexOf(getPosition(piece), getPtypeO(piece));
    }
    static unsigned int indexOf(Piece p1, Piece p2)
    {
      return indexOf(indexOf(p1), indexOf(p2));
    }
    const signed char& value(unsigned int i) const
    {
      return values[i];
    }
    signed char& valueOf(unsigned int i1, unsigned int i2)
    {
      const unsigned int index = indexOf(i1,i2);
      return values[index];
    }
    signed char& valueOf(Piece p1, Piece p2)
    {
      const unsigned int index = indexOf(p1,p2);
      return values[index];
    }
    int valueOf(unsigned int i1, unsigned int i2) const
    {
      const unsigned int index = indexOf(i1,i2);
      return values[index];
    }
    int valueOf(Piece p1, Piece p2) const
    {
      const unsigned int index = indexOf(p1,p2);
      return values[index];
    }

    /**
     * Note: SimpleState 依存
     * 以前は SimpleState は id が onboard にないと，getPieceOf(id) が無効だったが
     * 今は常に使えるようになった。
     */
    template <class State>
    static unsigned int getIndexOfPieceNum(State& s, int id)
    {
#ifdef STATE_REQUIRE_OFFBOARD_CHECKING
      const PieceMask& blackPieces = s.getOffBoardMask(BLACK);
      if (blackPieces.isSet(id))
	return indexOf(BLACK, OFFBOARD, numTable.getPtype(id));

      const PieceMask& whitePieces = s.getOffBoardMask(WHITE);
      if (whitePieces.isSet(id))
	return indexOf(WHITE, OFFBOARD, numTable.getPtype(id));
#endif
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

    /** roundup は 2^n であること */
    static const int ROUND_UP = 64;
    static int roundUp(int v)
    {
      return v & (~(ROUND_UP-1)); 
    }
    int getVal() const
    { 
      return roundUp(val);
    }
    /**
     * SOMA 相当のコードを書くと重いだろうか
     */
    template<class State,Player P>
    int computeValWithMove(State& state,Move move) const;

    /** 実現確率探索用 
     * Abs: 絶対値 (Player による補正をしていない)
     */
    template<class State,Player P>
    int computeDiffAfterMoveForRPAbs(State& state,Move move) const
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
	std::cerr << "a-" << target << " " << indexOld << "\n";
	// 以下は target==indexOld で1回以上(駒台)マッチ
	diff += piecePairEvalTable.valueOf(target, indexNew);
	std::cerr << "a+" << target << " " << indexNew << "\n";
      }
      diff -= piecePairEvalTable.valueOf(indexOld, indexNew); // 足しすぎた分
      std::cerr << "a-" << indexOld << " " << indexNew << "\n";
      diff += piecePairEvalTable.valueOf(indexNew, indexNew);
      std::cerr << "a+" << indexNew << " " << indexNew << "\n";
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
     */
    template<class State> 
    void doSimpleMove(State const& state,Position from, Position to, int promoteMask){
      piece_pair_assert(state.getPieceAt(from) != PIECE_EMPTY);
      piece_pair_assert(state.getPieceAt(to) == PIECE_EMPTY);
      val += diffAfterSimpleMove(state, from, to, promoteMask);
    }
    template<class State> 
    static int diffAfterSimpleMove(State const& state,
				   Position from, Position to, int promoteMask)
    {
      const Piece oldPiece=state.getPieceAt(from);
      const PtypeO newPtypeO = promoteWithMask(getPtypeO(oldPiece), promoteMask);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(to, newPtypeO);
      return adjustPairs(state, indexOld, indexNew);
    }
    /** この時 state は undo する前 
     * from から to に戻るので undoSimpleMove とは from と to の扱いが逆
     */
    template<class State> 
    void undoSimpleMove(State const& state,Position from, Position to, int promoteMask){
      piece_pair_assert(state.getPieceAt(to) != PIECE_EMPTY);
      piece_pair_assert(state.getPieceAt(from) == PIECE_EMPTY);
      const Piece oldPiece=state.getPieceAt(to);
      const PtypeO newPtypeO = unpromoteWithMask(getPtypeO(oldPiece),promoteMask);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(from, newPtypeO);
      val += adjustPairs(state, indexOld, indexNew);
    }
    template<class State> 
    void doDropMove(State const& state,Position to,Ptype ptype){
      piece_pair_assert(state.getPieceAt(to) == PIECE_EMPTY);
      const Player player = state.getTurn();
      val += diffAfterDropMove(state, to, newPtypeO(player, ptype));
    }
    template<class State> 
    static int diffAfterDropMove(State const& state,Position to,PtypeO ptypeo)
    {
      const unsigned int indexOld = PiecePairEvalTable::indexOf(OFFBOARD, ptypeo);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(to, ptypeo);
      return adjustPairs(state, indexOld, indexNew);
    }
    template<class State> 
    void undoDropMove(State const& state,Position to,Ptype ptype){
      piece_pair_assert(state.getPieceAt(to) != PIECE_EMPTY);
      const Player player = state.getTurn();
      const unsigned int indexOld = PiecePairEvalTable::indexOf(state.getPieceAt(to));
      const unsigned int indexNew = PiecePairEvalTable::indexOf(OFFBOARD, newPtypeO(player, ptype));
      val += adjustPairs(state, indexOld, indexNew);
    }
    template<class State> 
    void doCaptureMove(State const& state,Position from, Position to, Piece victim,int promoteMask){
      piece_pair_assert(state.getPieceAt(from) != PIECE_EMPTY);
      piece_pair_assert(state.getPieceAt(to) != PIECE_EMPTY);
      val += diffAfterCaptureMove(state, from, to, getPtypeO(victim), promoteMask);
    }
    template<class State> 
    static int diffAfterCaptureMove(State const& state,
				    Position from, Position to, 
				    PtypeO victim,int promoteMask)
    {
      const Piece oldPiece=state.getPieceAt(from);
      const PtypeO newPtypeO = promoteWithMask(getPtypeO(oldPiece), promoteMask);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(to, newPtypeO);

      const unsigned int indexVictim = PiecePairEvalTable::indexOf(to, victim);
      const unsigned int indexCaptured = 
	PiecePairEvalTable::indexOf(OFFBOARD, captured(victim));
      return adjustPairs(state, indexOld, indexVictim, indexNew, indexCaptured);
    }
    template<class State> 
    void undoCaptureMove(State const& state,Position from, Position to, Ptype capturePtype,int promoteMask){
      piece_pair_assert(state.getPieceAt(to) != PIECE_EMPTY);
      piece_pair_assert(state.getPieceAt(from) == PIECE_EMPTY);

      const Piece oldPiece=state.getPieceAt(to);
      const Player player = getOwner(oldPiece);
      const PtypeO newPtypeo = unpromoteWithMask(getPtypeO(oldPiece),promoteMask);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(from, newPtypeo);

      const unsigned int indexDiscarded = 
	PiecePairEvalTable::indexOf(OFFBOARD, newPtypeO(player, unpromote(capturePtype)));
      const unsigned int indexRevived = 
	PiecePairEvalTable::indexOf(to, newPtypeO(alt(player), capturePtype));
      val += adjustPairs(state, indexOld, indexDiscarded, indexNew, indexRevived);
    }
    template <class State>
    int diffWithMove(const State& state, Move move) const
    {
      const Position from=getFrom(move);
      const Position to=getTo(move);
      if (from==OFFBOARD)
	return diffAfterDropMove(state, to,getPtypeO(move));

      const Ptype ptypeCaptured=getCapturePtype(move);
      if (ptypeCaptured != PTYPE_EMPTY)
	return diffAfterCaptureMove(state, from, to,
				    newPtypeO(alt(getPlayer(move)),
					      ptypeCaptured),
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
      return ((v % 2) == 0)
	&& EvalTraits<BLACK>::betterThan(v, minusInfty<BLACK>())
	&& EvalTraits<WHITE>::betterThan(v, minusInfty<WHITE>());
    }
  };
} // namespace osl


#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
