#ifndef _OPENING_BOOK_H
#define _OPENING_BOOK_H
#include "osl/move.h"
#include "osl/stl/vector.h"
#include <fstream>

namespace osl
{
  namespace record
  {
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
     *   + OBMoveの開始index
     *   + OBMoveの数 
     *   + 黒のwinCount
     *   + 白のwinCount
     * OBMove - 8byte * OBMove数
     *   + Move (4byte)
     *   + Stateのindex
     */
    class OpeningBook
    {
      int nStates;
      std::ifstream ifs;
    public:
      OpeningBook(const char *filename);
      ~OpeningBook();
      int getWinCount(int stateIndex);
      int getLoseCount(int stateIndex);
      vector<OBMove> getMoves(int stateIndex);
    private:
      int readInt();
      void seek(int offset);
    };

    class OpeningBookTracer
    {
      OpeningBook& book;
      int stateIndex;
    public:
      explicit OpeningBookTracer(OpeningBook&);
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
      
  } // namespace record
  using record::OpeningBook;
} // namespace osl
#endif // _OPENING_BOOK_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
