#ifndef _COMPACT_BOARD_H
#define _COMPACT_BOARD_H
#include "osl/simpleState.h"
#include "osl/stl/vector.h"

namespace osl
{
  namespace record
  {
    class OPiece
    {
    public:
      OPiece(Piece p)
      {
	const Position pos = osl::getPosition(p);
	const int bitPos = isOffBoard(pos) ? 0 : getX(pos) << 4 | getY(pos);
	value = (static_cast<int>(osl::getOwner(p)) << 20 |
		 static_cast<int>(osl::getPtype(p)) << 16 | bitPos);
      }
      OPiece(int i)
      {
	value = i;
      }
      Position getPosition() const
      {
	if ((value & 0xff) == 0)
	  return OFFBOARD;
	else
	  return newPosition((value >> 4) & 0xf, value & 0xf);
      }
      Ptype getPtype() const
      {
	return static_cast<Ptype>((value >> 16) & 0xf);
      }
      Player getOwner() const
      {
	return static_cast<Player>(value >> 20);
      }
      operator int() const { return value; }
      // Order by position in the board.
      bool operator<(const OPiece& y);
    private:
      int value;
    };

    class CompactBoard
    {
    public:
      CompactBoard() {}
      CompactBoard(const SimpleState& state);
      SimpleState getState();
      friend std::ostream& operator<<(std::ostream& os, const CompactBoard& c);
      friend std::istream& operator>>(std::istream& os, CompactBoard& c);
    private:
      osl::vector<OPiece> pieces;
      Player turn;
    };
  }
}

#endif // _COMPACT_BOARD_H
