/* piecePairEval.h
 */
#ifndef _PIECE_PAIR_EVAL_H
#define _PIECE_PAIR_EVAL_H

#include "osl/piece.h"
#include "osl/board.h"
#include <cassert>
namespace osl
{
  class PiecePairEvalTable
  {
    static const int maxPieceIndex = 82*(PTYPEO_MIN-1)*2;
    static const int maxPairIndex = maxPieceIndex*maxPieceIndex;
    int values[maxPairIndex];
  public:
    PiecePairEvalTable();
#if 0
    explicit PiecePairEvalTable(const char *filename);
#endif
    ~PiecePairEvalTable();

    void writeInTextFile(const char *filename) const;
    
    static int index(Piece piece)
    {
      const Position pos = getPosition(piece);
      const Player owner = getOwner(piece);
      int positionIndex = 0;
      if (pos)
      {
	const int x = getX(pos);
	const int y = getY(pos); // 1..9
	positionIndex = ((x-1)*9+y);
      }
      const int playerBias = (owner == BLACK) ? 0 : PTYPE_MAX;
      const int result = positionIndex*(getPtype(piece) + playerBias);
      return result;
    }
    static int indexOf(Piece p1, Piece p2)
    {
      return index(p1)*maxPieceIndex + index(p2);
    }
    int& valueOf(Piece p1, Piece p2)
    {
      const int index = indexOf(p1,p2);
      assert((0 <= index) && index < maxPairIndex);
      return values[index];
    }
    int valueOf(Piece p1, Piece p2) const
    {
      const int index = indexOf(p1,p2);
      assert((0 <= index) && index < maxPairIndex);
      return values[index];
    }
  };
} // namespace osl


#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
