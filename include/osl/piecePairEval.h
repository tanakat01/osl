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
  public:
    static const unsigned int maxPieceIndex = 82*(PTYPE_MAX-1)*2;
    static const unsigned int maxPairIndex = maxPieceIndex*maxPieceIndex;
  private:
    int values[maxPairIndex];
  public:
    PiecePairEvalTable();
#if 0
    explicit PiecePairEvalTable(const char *filename);
#endif
    ~PiecePairEvalTable();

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
} // namespace osl


#endif /* _PIECE_PAIR_EVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
