#include <iostream>
#include <algorithm>
#include "osl/record/record.h"
#include "osl/record/compactBoard.h"

namespace osl
{
  namespace record
  {

    struct opiece_sort
    { 
      bool operator()(const OPiece& x, const OPiece& y)
      {
	// need to special case pieces on stand
	if (x.getPosition() == OFFBOARD || y.getPosition() == OFFBOARD)
	  {
	    if (x.getPosition() == OFFBOARD && y.getPosition() != OFFBOARD)
	      return true;
	    else if (x.getPosition() != OFFBOARD && y.getPosition() == OFFBOARD)
	      return false;
	    else
	      {
		if (x.getOwner() != y.getOwner())
		  return x.getOwner() == WHITE;
		return x.getPtype() < y.getPtype();
	      }
	  }
	else
	  {
	    if (getX(x.getPosition()) < getX(y.getPosition()))
	      return true;
	    else if (getX(x.getPosition()) > getX(y.getPosition()))
	      return false;
	    else
	      {
		if (getY(x.getPosition()) <= getY(y.getPosition()))
		  return true;
		else
		  return false;
	      }
	  }
      }
    };

    CompactBoard::CompactBoard(const SimpleState& state)
    {
      pieces.reserve(40);
      for (int i = 0; i < 40; i++)
      {
	pieces.push_back(OPiece(state.getPieceOf(i)));
      }
      std::sort(pieces.begin(), pieces.end(), opiece_sort());
      turn = state.getTurn();
    }

    SimpleState
    CompactBoard::getState()
    {
      assert(pieces.size() == 40);

      SimpleState state;
      state.init();

      for (unsigned int i = 0; i < pieces.size(); i++)
      {
	const OPiece& p = pieces[i];
	state.setPiece(p.getOwner(), p.getPosition(), p.getPtype());
      }
      state.setTurn(turn);

      return state;
    }

    std::ostream& operator<<(std::ostream& os, const CompactBoard& c)
    {
      assert(c.pieces.size() == 40);

      for (unsigned int i = 0; i < c.pieces.size(); i++)
      {
	writeInt(os, static_cast<int>(c.pieces[i]));
      }
      writeInt(os, static_cast<int>(c.turn));
      return os;
    }

    std::istream& operator>>(std::istream& is, CompactBoard& c)
    {
      assert(c.pieces.size() == 0);

      for (unsigned int i = 0; i < 40; i++)
      {
	c.pieces.push_back(OPiece(readInt(is)));
      }
      c.turn = static_cast<Player>(readInt(is));
      return is;
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
