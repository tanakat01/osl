#ifndef _OPENING_BOOK_H
#define _OPENING_BOOK_H
#include "osl/move.h"
#include "osl/stl/vector.h"
#include "osl/simpleState.h"
#include <fstream>

namespace osl
{
  namespace record
  {
    namespace opening
    {
      class OMove
      {
      public:
	OMove(int i) { value = i; }
	OMove(Move m)
	{ 
	  const Position from = osl::getFrom(m);
	  const Position to = osl::getTo(m);
	  const int bitFrom = (isOffBoard(from) ? 0 : 
			       (osl::getX(from) << 4 | osl::getY(from)));
	  const int bitTo = (isOffBoard(to) ? 0 : 
			     (osl::getX(to) << 12 | osl::getY(to) << 8));
	  value = (bitFrom | bitTo |
		   static_cast<unsigned int>(osl::isPromote(m)) << 19 |
		   static_cast<unsigned int>(osl::getCapturePtype(m)) << 20 |
		   static_cast<unsigned int>(osl::getPtype(m)) << 24 |
		   static_cast<int>(osl::getPlayer(m)) << 28);
	}
	Position getFrom()
	{
	  if ((value & 0xff) == 0)
	    return OFFBOARD;
	  else
	    return newPosition((value >> 4) & 0xf, value & 0xf);
	}
	Position getTo()
	{
	  if (((value >> 8) & 0xff) == 0)
	    return OFFBOARD;
	  else
	    return newPosition((value >> 12) & 0xf, (value >> 8) & 0xf);
	}
	bool isPromote()
	{
	  return (value >> 19) & 1;
	}
	Ptype getCapturePtype()
	{
	  return static_cast<Ptype>((value >> 20) & 0xf);
	}
	Ptype getPtype()
	{
	  return static_cast<Ptype>((value >> 24) & 0xf);
	}
	Player getPlayer()
	{
	  return static_cast<Player>((value) >> 28);
	}

	operator Move() { return newMove(getFrom(), getTo(), getPtype(),
					 getCapturePtype(), isPromote(),
					 getPlayer()); }
	operator int() { return value; }
      private:
	int value;
      };

      class OBMove
      {
	Move move;
	int stateIndex;
      public:
	OBMove(Move m,int i) :move(m),stateIndex(i) {}
	Move getMove() const { return move; }
	int getStateIndex() const { return stateIndex; }
      };

      /**
       * StateとOBMoveを保持する
       * Stateはvector<OBMove>と黒から見たwinCount, loseCountを保持する
       * OBMoveはMoveとそのMoveを採用した時のStateのindex
       * ファイル形式
       * state数 - 4byte
       * State - 16byte * state数
       *   + 黒のwinCount
       *   + 白のwinCount
       *   + OBMoveの数 
       *   + OBMoveの開始index
       * OBMove - 8byte * OBMove数
       *   + Move (4byte)
       *   + Stateのindex
       */
      class WinCountBook
      {
	int nStates;
	std::ifstream ifs;
      public:
	WinCountBook(const char *filename);
	~WinCountBook();
	int getWinCount(int stateIndex);
	int getLoseCount(int stateIndex);
	vector<OBMove> getMoves(int stateIndex);
      private:
	int readInt();
	void seek(int offset);
      };

      class OpeningBookTracer
      {
	WinCountBook& book;
	int stateIndex;
      public:
	explicit OpeningBookTracer(WinCountBook&);
	/** 指した手に対応して状態を更新する． */
	void update(Move);
	/**
	 * 良い手を探す．状態は更新しない．
	 * @return 定跡をはずれたら MOVE_INVALID
	 * @param randomness ゼロ以外の場合，最良でない手も確率的に選択
	 */
	Move selectMove(Player turn, bool verbose, int randomness) const;
	void setStateIndex(int index)
	{
	  stateIndex = index;
	}
	int getStateIndex() const { return stateIndex; }
	bool isOutOfBook() const { return stateIndex < 0; }
      };

      class WMove
      {
	Move move;
	int stateIndex;
	int weight;
      public:
	WMove() {}
	WMove(Move m, int i, int w)
	  : move(m), stateIndex(i), weight(w) {}
	Move getMove() const { return move; }
	int getStateIndex() const { return stateIndex; }
	int getWeight() const { return weight; }
	friend std::ostream& operator<<(std::ostream& os, const WMove& w);
	friend std::istream& operator>>(std::istream& is, WMove& w);
      };

      /**
       * StateとWMoveを保持する
       * Stateはvector<WMove>を保持する
       * WMoveはMoveとそのMoveを採用した時のStateのindexと手番から見た
       * Moveの重み(0-1000)をもつ
       * ファイル形式
       * version番号 - 4byte
       * state数 - 4byte
       * move数 - 4byte
       * 開始state index - 4byte
       * State - 8byte * state数
       *   + WMoveの開始index
       *   + WMoveの数 
       * WMove - 12byte * WMove数
       *   + Move (4byte)
       *   + Stateのindex
       *   + Weight
       * CompactBoard形式の盤面 - 164byte * state数
       */
      class WeightedBook
      {
	int nStates;
	int nMoves;
	int startState;
	std::ifstream ifs;
      public:
	WeightedBook(const char *filename);
	~WeightedBook();
	vector<WMove> getMoves(int stateIndex);
	SimpleState getBoard(int stateIndex);
	int getTotalState() const { return nStates; }
	void validate();
      private:
	void seek(int offset);
	static const int HEADER_SIZE = 16;
	static const int STATE_SIZE = 8;
	static const int MOVE_SIZE = 12;
	static const int BOARD_SIZE = 41 * 4;
      };
    }
  } // namespace record
} // namespace osl
#endif // _OPENING_BOOK_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
