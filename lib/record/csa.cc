#include "osl/trace.h"
OSL_TRACE;

#include "osl/record/csa.h"
#include "osl/record/csaIOError.h"
#include "osl/simpleState.h"
#include <iostream>
#include <stdexcept>
#include <cassert>
#include <string>

/* ------------------------------------------------------------------------- */

osl::Player osl::record::csa::
charToPlayer(char c)
{
  if(c=='+') 
    return BLACK;
  if(c=='-') 
    return WHITE;
  std::cerr << "oops " << (int)c << "\n";
  throw CsaIOError("not a csa PlayerCharacter "+std::string(1,c));
}

osl::Position osl::record::csa::
strToPos(const std::string& s)
{
  int x=s.at(0)-'0';
  int y=s.at(1)-'0';
  if(x==0 && y==0) return OFFBOARD;
  return newPosition(x,y);
}

osl::Ptype osl::record::csa::
strToPtype(const std::string& s)
{
  for(int i=0;i<16;i++){
    if(s == ptypeTable.getCsaName(static_cast<Ptype>(i))) 
      return static_cast<Ptype>(i);
  }
  throw CsaIOError("unknown std::string in csa::strToPtype "+s);
}

osl::Move osl::record::csa::
strToMove(const std::string& s,const SimpleState& state)
{
  Player pl=csa::charToPlayer(s.at(0));
  Position fromPos=csa::strToPos(s.substr(1,2));
  Position toPos=csa::strToPos(s.substr(3,2));
  Ptype ptype=csa::strToPtype(s.substr(5,2));
  if(fromPos==OFFBOARD){
    if (isPromoted(ptype))
      throw CsaIOError("drop with promote ?! in csa::strToMove "+s);
    return newDrop(toPos,ptype,pl);
  }
  else{
    Piece p0=state.getPieceAt(fromPos);
    Piece p1=state.getPieceAt(toPos);
    Ptype capturePtype=getPtype(p1);
    bool isPromote=(getPtype(p0)!=ptype);
    if (! ((getPtype(p0)==ptype)||(getPtype(p0)==unpromote(ptype))))
      throw CsaIOError("bad promotion in csa::strToMove "+s);
    return newMove(fromPos,toPos,ptype,
		   capturePtype,isPromote,pl);
  }
}

/* ------------------------------------------------------------------------- */
std::string osl::record::csa::
show(Player player)
{
  if (player==BLACK)
    return "+";
  else
    return "-";
}

std::string osl::record::csa::
show(Move move)
{
  if (move == MOVE_INVALID)
    return "%TORYO";
  return show(getPlayer(move))
    + show(getFrom(move))
    + show(getTo(move))
    + show(getPtype(move));
}

std::string osl::record::csa::
show(Position pos)
{
  if (isOffBoard(pos))
    return "00";
  const int x = getX(pos);
  const int y = getY(pos);
  std::string result = "XX";
  result[0] = x + '0';
  result[1] = y + '0';
  return result;
}

std::string osl::record::csa::
show(Ptype ptype)
{
  return ptypeTable.getCsaName(ptype);
}

std::string osl::record::csa::
show(Piece piece)
{
  if (isEdge(piece))
    return "   ";
  if (isEmpty(piece))
    return " * ";

  assert(isPiece(piece) && isPiece(getPtype(piece)));
  assert(unpromote(getPtype(piece)) == numTable.getPtype(getNum(piece)));
  return show(getOwner(piece)) 
    + show(getPtype(piece));
}

/* ------------------------------------------------------------------------- */

std::ostream& osl::csaShow(std::ostream& os,const Position pos)
{
  return os << record::csa::show(pos);
}

std::ostream& osl::csaShow(std::ostream& os, const Piece piece)
{
  return os << record::csa::show(piece);
}

std::ostream& osl::csaShow(std::ostream& os,const osl::Ptype ptype)
{
  return os << record::csa::show(ptype);
}

std::ostream& osl::csaShow(std::ostream& os,const Move move)
{
  return os << record::csa::show(move);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
