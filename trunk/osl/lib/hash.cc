#include "osl/trace.h"
OSL_TRACE;

#include "osl/hash.h"
#include <iomanip>
#include <cstdlib>
#include <iostream>
namespace osl
{
  BOOST_STATIC_ASSERT(sizeof(HashKey) >= sizeof(int)*6);

  std::ostream& operator<<(std::ostream& os,const osl::HashKey& h)
  {
    os << h.getPieceStand();
    os << ':' 
       << std::setfill('0') << std::setbase(16) << std::setw(8)
       << h.getSignature();
    const BoardKey& board_key = h.getSignatureKey().getBoardKey();
    for (size_t i=0; i<board_key.size(); ++i)
    {
      os << ':' 
	 << std::setfill('0') << std::setbase(16) << std::setw(8)
	 << board_key[i];
    }
    return os << ':' << std::setbase(10);
  }
} // namespace osl

osl::HashKey osl::HashKey::
calcHash(const SimpleState& state)
{
  HashKey v;
  for(int num=0;num<40;num++){
    Piece p=state.getPieceOf(num);
    hashGenTable.addHashKey(v,getPosition(p),getPtypeO(p));
  }
  v.setPlayer(state.getTurn());
  return v;
}

osl::HashKey osl::HashKey::
newHashWithMove(Move move) const
{
  HashKey ret(*this);
  Position from=getFrom(move);
  Position to=getTo(move);
  Ptype capturePtype=getCapturePtype(move);
  PtypeO ptypeO=getPtypeO(move);
  PtypeO oldPtypeO=getOldPtypeO(move) ;
  if (capturePtype!=PTYPE_EMPTY)
  {
    PtypeO capturePtypeO=newPtypeO(alt(getPlayer(move)),capturePtype);
    PtypeO capturedPtypeO=captured(capturePtypeO);

    hashGenTable.subHashKey(ret,to,capturePtypeO);
    hashGenTable.addHashKey(ret,OFFBOARD,capturedPtypeO);

    hashGenTable.subHashKey(ret,from,oldPtypeO);
    hashGenTable.addHashKey(ret,to,ptypeO);
  }
  else{
    hashGenTable.subHashKey(ret,from,oldPtypeO);
    hashGenTable.addHashKey(ret,to,ptypeO);
  }
  ret.changeTurn();
  return ret;
}
  

osl::HashGenTable::HashGenTable()
{
#ifndef NDEBUG
  std::cerr << "HashGenTable" << OSL_WORDSIZE << "\n";
#endif
  for(int j=0;j<PTYPEO_SIZE;j++)
  {
    const PtypeO pjo = (PtypeO)(j+PTYPEO_MIN);
    for(int i=0;i<POSITION_SIZE;i++)
    {
      if ((Position)i == OFFBOARD)
      {
	const Ptype pj = getPtype(pjo);
	if (isBasic(pj) && (getOwner(pjo) == BLACK))
	{
	  PieceStand stand;
	  stand.add(pj);
	  hashKey[i][j].setPieceStand(stand);
	}
      }
      else
      {
	hashKey[i][j].setRandom();
      }
    }
  }
}


// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
