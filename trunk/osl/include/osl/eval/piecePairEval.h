/* piecePairEval.h
 */
#ifndef _PIECE_PAIR_EVAL_H
#define _PIECE_PAIR_EVAL_H

#include "osl/piece.h"
#include "osl/move.h"
#include "osl/eval/evalTraits.h"
#include "osl/positionCompressor.h"
#include "osl/misc/carray.h"
#include "osl/state/simpleState.h"
#include <cassert>

#ifdef PIECE_PAIR_EXTRA_DEBUG
#  define piece_pair_assert(x) assert(x)
#else
#  define piece_pair_assert(x)
#endif

namespace osl
{
namespace eval
{
  /**
   * [Position*(Player*Ptype==PtypeO)] ^2
   */
  class PiecePairEvalTable
  {
  public:
    static const unsigned int maxPositionIndex = 82;
    // static const unsigned int maxPtypeOIndex = PTYPEO_MAX - PTYPEO_MIN + 1;
    // defined in ptype.h
    static const unsigned int maxPtypeOIndex = PTYPEO_SIZE;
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
      assert(i1 < maxPieceIndex);
      assert(i2 < maxPieceIndex);
      return i1*maxPieceIndex + i2;
    }
    static unsigned int canonicalIndexOf(unsigned int i1, unsigned int i2)
    {
      if (i1 > i2)
	std::swap(i1,i2);
      return indexOf(i1,i2);
    }
    /** 逆変換 */
    static void meltIndex(size_t index, 
			  size_t& i1, size_t& i2)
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
    static void meltIndex(size_t index, Position& pos, PtypeO& ptypeo)
    {
      ptypeo = static_cast<PtypeO>((index % maxPtypeOIndex)+PTYPEO_MIN);
      pos    = PositionCompressor::melt(index / maxPtypeOIndex);
    }

    static unsigned int indexOf(Piece piece)
    {
      return indexOf(piece.position(), piece.ptypeO());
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
    static unsigned int getIndexOfPieceNum(const SimpleState& s, int id)
    {
#ifdef STATE_REQUIRE_OFFBOARD_CHECKING
      const PieceMask& blackPieces = s.getOffBoardMask(BLACK);
      if (blackPieces.isSet(id))
	return indexOf(BLACK, Position::STAND(), pieceTable.getPtypeOf(id));

      const PieceMask& whitePieces = s.getOffBoardMask(WHITE);
      if (whitePieces.isSet(id))
	return indexOf(WHITE, Position::STAND(), pieceTable.getPtypeOf(id));
#endif
      return indexOf(s.getPieceOf(id));
    }

    /** 全ての関係についてfを実行する．重複する関係は訪れない */
    template <class F>
    static void forEachRelation(F f);
  };

  /** user must initialize this before use */
  extern const PiecePairEvalTable Piece_Pair_Eval_Table;

  /**
   * 駒のペアの統計情報を元にした評価関数
   * 必ず偶数
   * 先手有利 +, 後手有利 -
   */
  class PiecePairEval 
  {
    int val;
  public:
    PiecePairEval(const SimpleState& state);

    /** roundup は 2^n であること */
    static const int ROUND_UP = 64;
    static int roundUp(int v)
    {
      return v & (~(ROUND_UP-1)); 
    }
    int getVal() const	{ return roundUp(val); }
    int getRawVal() const { return val; }
    /**
     * TODO: SOMA 相当のコードを書くと重いだろうか?
     */
    template<class State,Player P>
    int computeValWithMove(const State& state,Move move) const
    {
      return computeValWithMove(P, state, move);
    }
    int computeValWithMove(Player P, const SimpleState& state,Move move) const;
    template<class State,Player P>
    int computeValWithTakeBack(const State&, Position) const
    {
      return getVal();
    }
    /**
     * 駒が indexOld から indexNew に動いたときの値の差分
     * @param state 動く前の局面
     * @param indexOld 駒+移動元
     * @param indexNew 駒+移動先
     */
    static int adjustPairs(const SimpleState& state,
			   unsigned int indexOld, unsigned int indexNew);    
    static int adjustPairs(const SimpleState& state, 
			   unsigned int indexOld, unsigned int indexOld2, 
			   unsigned int indexNew, unsigned int indexNew2);
    /** この時 state は move する前
     */
    void doSimpleMove(const SimpleState& state,Position from, Position to, int promoteMask);
    template <class State>
    static int diffAfterSimpleMove(const State& state,
				   Position from, Position to, int promoteMask)
    {
      const Piece oldPiece=state.getPieceAt(from);
      const PtypeO newPtypeO = promoteWithMask(oldPiece.ptypeO(), promoteMask);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(to, newPtypeO);
      return adjustPairs(state, indexOld, indexNew);
    }
    void doDropMove(const SimpleState& state,Position to,Ptype ptype);
    template <class State>
    static int diffAfterDropMove(const State& state,Position to,PtypeO ptypeo)
    {
      const unsigned int indexOld = PiecePairEvalTable::indexOf(Position::STAND(), ptypeo);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(to, ptypeo);
      return adjustPairs(state, indexOld, indexNew);
    }
    void doCaptureMove(const SimpleState& state,Position from, Position to, Piece victim,int promoteMask);
    template <class State>
    static int diffAfterCaptureMove(const State& state,
				    Position from, Position to, 
				    PtypeO victim,int promoteMask)
    {
      const Piece oldPiece=state.getPieceAt(from);
      const PtypeO newPtypeO = promoteWithMask(oldPiece.ptypeO(), promoteMask);
      const unsigned int indexOld = PiecePairEvalTable::indexOf(oldPiece);
      const unsigned int indexNew = PiecePairEvalTable::indexOf(to, newPtypeO);

      const unsigned int indexVictim = PiecePairEvalTable::indexOf(to, victim);
      const unsigned int indexCaptured = 
	PiecePairEvalTable::indexOf(Position::STAND(), captured(victim));
      return adjustPairs(state, indexOld, indexVictim, indexNew, indexCaptured);
    }
    template <class State>
    static int diffWithMove(const State& state, Move move)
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
  private:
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
} // namespace eval
} // namespace osl

template <class F>
void osl::eval::PiecePairEvalTable::forEachRelation(F f)
{
  for (int x=1; x<=9; ++x)
  {
    for (int y=1; y<=9; ++y)
    {
      const Position pos1(x,y);
      for (int ptype=PPAWN; ptype<=PTYPE_MAX; ++ptype)
      {
	const Ptype p1 = static_cast<Ptype>(ptype);
	const unsigned int i1 = 
	  indexOf(pos1, newPtypeO(BLACK, p1));
	const unsigned int i1w = 
	  indexOf(pos1, newPtypeO(WHITE, p1));
	f(indexOf(i1,i1));
	f(indexOf(i1w,i1w));
	
	for (int x2=x; x2<=9; ++x2)
	{
	  for (int y2=((x2 == x) ? y+1 : 1); y2<=9; ++y2)
	  {
	    const Position pos2(x2,y2);
	    
	    for (int ptype2=PPAWN; ptype2<=PTYPE_MAX; ++ptype2)
	    {
	      const Ptype p2 = static_cast<Ptype>(ptype2);
	      const unsigned int i2 = 
		indexOf(pos2, newPtypeO(BLACK, p2));
	      const unsigned int i2w = 
		indexOf(pos2, newPtypeO(WHITE, p2));

	      f(indexOf(i1, i2));
	      f(indexOf(i1, i2w));
	      f(indexOf(i1w, i2));
	      f(indexOf(i1w, i2w));
	    }
	  }
	}

	for (int ptype2=KING; ptype2<=PTYPE_MAX; ++ptype2)
	{
	  const Ptype p2 = static_cast<Ptype>(ptype2);
	  const unsigned int i2 = 
	    indexOf(Position::STAND(), newPtypeO(BLACK, p2));
	  const unsigned int i2w = 
	    indexOf(Position::STAND(), newPtypeO(WHITE, p2));

	  f(indexOf(i1, i2));
	  f(indexOf(i1, i2w));
	  f(indexOf(i1w, i2));
	  f(indexOf(i1w, i2w));
	}
      }	// ptype
    } // x
  } // y

  // 持駒同士は最後に
  for (int ptype=KING; ptype<=PTYPE_MAX; ++ptype)
  {
    const Ptype p1 = static_cast<Ptype>(ptype);
    const unsigned int i1 = 
      indexOf(Position::STAND(), newPtypeO(BLACK, p1));
    const unsigned int i1w = 
      indexOf(Position::STAND(), newPtypeO(WHITE, p1));
    f(indexOf(i1, i1));
    f(indexOf(i1, i1w));
    f(indexOf(i1w, i1w));
    for (int ptype2=ptype+1; ptype2<=PTYPE_MAX; ++ptype2)
    {
      const Ptype p2 = static_cast<Ptype>(ptype2);
      const unsigned int i2 = 
	indexOf(Position::STAND(), newPtypeO(BLACK, p2));
      const unsigned int i2w = 
	indexOf(Position::STAND(), newPtypeO(WHITE, p2));

      f(indexOf(i1, i2));
      f(indexOf(i1, i2w));
      f(indexOf(i1w, i2));
      f(indexOf(i1w, i2w));
    }
  }
}

#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
