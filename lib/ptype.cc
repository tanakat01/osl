#include "osl/ptype.h"
#include <iostream>

namespace osl{

  PtypeTable ptypeTable;

  bool canDropTo(Player pl,Ptype ptype,Position pos){
    if(pl==BLACK) return canDropTo<BLACK>(ptype,pos);
    else return canDropTo<WHITE>(ptype,pos);
  }
  std::ostream& operator<<(std::ostream& os,const Ptype ptype){
    return os << ptypeTable.getName(ptype);
  }
  std::ostream& csaShow(std::ostream& os,const Ptype ptype){
    return os << ptypeTable.getCsaName(ptype);
  }
  
  std::ostream& operator<<(std::ostream& os,const PtypeO ptypeO){
    return os << "PtypeO(" << getOwner(ptypeO) << "," << getPtype(ptypeO) << ")";
  }
  
} // namespace osl

osl::PtypeTable::PtypeTable(){
  init();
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
	int offset=DirectionTable::getOffset(static_cast<Direction>(dir));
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
