#include "osl/ptype.h"
#include <iostream>

namespace osl{

  PtypeTable ptypeTable;

  std::ostream& operator<<(std::ostream& os,const Ptype ptype){
    return os << ptypeTable.getName(ptype);
  }
  std::ostream& csaShow(std::ostream& os,const Ptype ptype){
    return os << ptypeTable.getCsaName(ptype);
  }
  
  std::ostream& operator<<(std::ostream& os,const PtypeO ptypeO)
  {
    if (isPiece(ptypeO))
      return os << "PtypeO(" << getOwner(ptypeO) << "," 
		<< getPtype(ptypeO) << ")";
    return os << "PtypeO(" << (int)ptypeO << "," << getPtype(ptypeO) << ")";
  }
  
} // namespace osl

osl::PtypeTable::PtypeTable(){
  init();
}

template<osl::Ptype T> inline
void osl::PtypeTable::initPtypeSub(Int2Type<true> isBasic)
{
  initPtypeSub<T>(Int2Type<false>());
  numMaskLows[static_cast<int>(T)]=PtypeFuns<T>::indexMask;
  numIndices[static_cast<int>(T)]=PtypeFuns<T>::indexNum;
  if(canPromote(T)){
    numMaskLows[static_cast<int>(promote(T))]=PtypeFuns<T>::indexMask;
    numIndices[static_cast<int>(promote(T))]=PtypeFuns<T>::indexNum;
  }
  /** ¹õ */
  canDropLimit[0][static_cast<int>(T)]=newPosition(1,PtypeTraits<T>::dropBlackFromY);
  /** Çò */
  canDropLimit[1][static_cast<int>(T)]=newPosition(9,10-PtypeTraits<T>::dropBlackFromY);
  indexMins[static_cast<int>(T)]=PtypeTraits<T>::indexMin;
  indexLimits[static_cast<int>(T)]=PtypeTraits<T>::indexLimit;
}

template<osl::Ptype T> inline
void osl::PtypeTable::initPtypeSub(Int2Type<false> isBasic)
{
  names[static_cast<int>(T)]=PtypeTraits<T>::name();
  csaNames[static_cast<int>(T)]=PtypeTraits<T>::csaName();
  moveMasks[static_cast<int>(T)]=PtypeTraits<T>::moveMask;
  betterToPromote[static_cast<int>(T)]=PtypeTraits<T>::betterToPromote;
}

template<osl::Ptype T> inline
void osl::PtypeTable::initPtype()
{
  initPtypeSub<T>(Int2Type<PtypeTraits<T>::isBasic>());
}

void osl::PtypeTable::init(){
#if 0
  std::fill(numMaskLows.begin(), numMaskLows.end(), 0);
  std::fill(numIndices.begin(), numIndices.end(), 0);
#endif
  numMaskLows.clear();
  numIndices.clear();

  initPtype<PTYPE_EMPTY>(); 
  initPtype<PTYPE_EDGE>(); 
  initPtype<PPAWN>(); 
  initPtype<PLANCE>(); 
  initPtype<PKNIGHT>(); 
  initPtype<PSILVER>(); 
  initPtype<PBISHOP>(); 
  initPtype<PROOK>(); 
  initPtype<GOLD>(); 
  initPtype<KING>(); 
  initPtype<PAWN>(); 
  initPtype<LANCE>(); 
  initPtype<KNIGHT>(); 
  initPtype<SILVER>(); 
  initPtype<BISHOP>(); 
  initPtype<ROOK>(); 
  memset(&effectTable[0][0],0,sizeof(effectTable));
  memset(&effectTableNotLongU[0][0],0,sizeof(effectTableNotLongU));
  memset(&shortMoveMask[0][0],0,sizeof(shortMoveMask));
  //    std::cout << "moveMasks[ROOK]=" << moveMasks[ROOK] << std::endl;
  for(int ptype=PTYPE_MIN;ptype<=PTYPE_MAX;ptype++){
    for(int dir=DIRECTION_MIN;dir<=DIRECTION_MAX;dir++){
      if((moveMasks[ptype]&(1<<dir))!=0){
	int offset=directionTable.getOffsetForBlack(static_cast<Direction>(dir));
	if(isLong(static_cast<Direction>(dir))){
	  shortMoveMask[0][dir-10]|=1<<(ptype-PTYPEO_MIN);
	  shortMoveMask[1][dir-10]|=1<<(ptype-16-PTYPEO_MIN);
	  effectTable[ptype-PTYPEO_MIN][offset-(onBoardMin()-onBoardMax())]=directEffectVal;
	  effectTable[ptype-16-PTYPEO_MIN][-offset-(onBoardMin()-onBoardMax())]=directEffectVal;
	  for(int i=2;i<9;i++){
	    assert(offset*i-(onBoardMin()-onBoardMax())>=0);
	    assert(-offset*i-(onBoardMin()-onBoardMax())>=0);
	    effectTable[ptype-PTYPEO_MIN][offset*i-(onBoardMin()-onBoardMax())]=offsetEffectVal(offset);
	    effectTable[ptype-16-PTYPEO_MIN][-offset*i-(onBoardMin()-onBoardMax())]=offsetEffectVal(-offset);
	    if(static_cast<int>(dir)!=LONG_U){
	      effectTableNotLongU[ptype-PTYPEO_MIN][offset*i-(onBoardMin()-onBoardMax())]=effectTable[ptype-PTYPEO_MIN][offset*i-(onBoardMin()-onBoardMax())];
	      effectTableNotLongU[ptype-16-PTYPEO_MIN][-offset*i-(onBoardMin()-onBoardMax())]=effectTable[ptype-16-PTYPEO_MIN][-offset*i-(onBoardMin()-onBoardMax())];
	    }
	  }
	}
	else{
	  shortMoveMask[0][dir]|=1<<(ptype-PTYPEO_MIN);
	  shortMoveMask[1][dir]|=1<<(ptype-16-PTYPEO_MIN);
	  assert(offset-(onBoardMin()-onBoardMax())>=0 || ((std::cout << dir << "," << offset << "," << onBoardMin() << "," << onBoardMax() << std::endl),0) );
	  assert(-offset-(onBoardMin()-onBoardMax())>=0 || ((std::cout << dir << "," << offset << "," << onBoardMin() << "," << onBoardMax() << std::endl),0) );
	  effectTable[ptype-PTYPEO_MIN][offset-(onBoardMin()-onBoardMax())]=directEffectVal;
	  effectTable[ptype-16-PTYPEO_MIN][-offset-(onBoardMin()-onBoardMax())]=directEffectVal;
	}
      }
    }
  }
  //    std::cout << "moveMasks[ROOK]=" << moveMasks[ROOK] << std::endl;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
