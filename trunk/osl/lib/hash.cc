#include "osl/hash.h"
#include <boost/random/mersenne_twister.hpp>
#include <iomanip>
#include <cstdlib>

namespace osl
{
  static boost::mt11213b mtRandom;
  const HashGenTable hashGenTable;

  std::ostream& operator<<(std::ostream& os,const osl::HashKey& h){
    os << std::setfill('0') << std::setbase(16) << std::setw(8);
    for (int i=0; i<h.size(); ++i)
      os << ':' << h.value(i);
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
  
static long myRandom(){
#if 0
  // !!!!!DANGER!!!!!
  // This function causes hash collision in Opteron.
  // (test/checkmate/oracleProverTest)
  long ret=0u;
  for(int i=0;i<32;i++)
    ret^=(long)(osl::mtRandom()<<i);
  return ret;
#else
#  if 1
  return osl::mtRandom();
# else
  return random();
#  endif
#endif
}


void osl::HashKey::
setRandom()
{
#ifdef USE_HASHKEY64
  setValue(0,(((unsigned long long)myRandom()&0xffffffffuLL)<<32)|
    (((unsigned long long)myRandom()&0xffffffffuLL) & (~1))); // 下位一ビットは手番用途に開けておく
  setValue(1,(((unsigned long long)myRandom()&0xffffffffuLL)<<32)); // reserved for PieceStand
#else
  setValue(0,((unsigned int)myRandom() & (~1))); // 下位一ビットは手番用途に開けておく
  setValue(1,(unsigned int)myRandom()); 
  setValue(2,0);			// reserved for PieceStand
#ifdef HASH_KEY_128_BIT
  setValue(3,(unsigned int)myRandom());
#endif
#endif
}

osl::HashGenTable::HashGenTable()
{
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
	  hashKey[i][j] = HashKey(0,0,stand.getFlags(),0);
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
