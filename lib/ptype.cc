#include "osl/ptype.h"
#include <iostream>
#include <string>

bool osl::isValid(Ptype ptype)
{
  return static_cast<int>(ptype)>=PTYPE_MIN 
    && static_cast<int>(ptype)<=PTYPE_MAX;
}

bool osl::isValidPtypeO(int ptypeO)
{
  return (ptypeO >= PTYPEO_MIN) && (ptypeO <= PTYPEO_MAX);
}

std::istream& osl::operator>>(std::istream& is, osl::Ptype& ptype)
{
  std::string s;
  is >> s;
  if (s == "PTYPE_EMPTY")
    ptype = PTYPE_EMPTY;
  else if (s == "PTYPE_EDGE")
    ptype = PTYPE_EDGE;
  else if (s == "PPAWN")
    ptype = PPAWN;
  else if (s == "PLANCE")
    ptype = PLANCE;
  else if (s == "PKNIGHT")
    ptype = PKNIGHT;
  else if (s == "PSILVER")
    ptype = PSILVER;
  else if (s == "PBISHOP")
    ptype = PBISHOP;
  else if (s == "PROOK")
    ptype = PROOK;
  else if (s == "KING")
    ptype = KING;
  else if (s == "GOLD")
    ptype = GOLD;
  else if (s == "PAWN")
    ptype = PAWN;
  else if (s == "LANCE")
    ptype = LANCE;
  else if (s == "KNIGHT")
    ptype = KNIGHT;
  else if (s == "SILVER")
    ptype = SILVER;
  else if (s == "BISHOP")
    ptype = BISHOP;
  else if (s == "ROOK")
    ptype = ROOK;
  else{
    std::cerr << "Incorrect input : " << s << std::endl;
    ptype = PTYPE_EMPTY;
  }
  return is;
}

std::ostream& osl::operator<<(std::ostream& os,const osl::Ptype ptype)
{
    return os << ptypeTable.getName(ptype);
}
  
std::ostream& osl::operator<<(std::ostream& os,const osl::PtypeO ptypeO)
{
  if (isPiece(ptypeO))
    return os << "PtypeO(" << getOwner(ptypeO) << "," 
	      << getPtype(ptypeO) << ")";
  return os << "PtypeO(" << (int)ptypeO << "," << getPtype(ptypeO) << ")";
}

osl::PtypeTable::PtypeTable()
{
#ifndef NDEBUG
  std::cerr << "PtypeTable\n";
#endif
  init();

  const Offset32 long_offset = newOffset32(-1,8);
  EffectContent effectContent=getEffect(newPtypeO(BLACK,ROOK),long_offset);
  assert(effectContent == 0);
}

template<osl::Ptype T>
void osl::PtypeTable::initPtypeSub(Int2Type<true> isBasic)
{
  initPtypeSub<T>(Int2Type<false>());
  numMaskLows[static_cast<int>(T)]=static_cast<mask_t>(PtypeFuns<T>::indexMask);
  numIndices[static_cast<int>(T)]=PtypeFuns<T>::indexNum;
  if(canPromote(T)){
    numMaskLows[static_cast<int>(promote(T))]=static_cast<mask_t>(PtypeFuns<T>::indexMask);
    numIndices[static_cast<int>(promote(T))]=PtypeFuns<T>::indexNum;
  }
  /** ¹õ */
  canDropLimit[0][static_cast<int>(T)]=PtypeTraits<T>::dropBlackFromY;
  /** Çò */
  canDropLimit[1][static_cast<int>(T)]=reverseY(PtypeTraits<T>::dropBlackFromY);
  indexMins[static_cast<int>(T)]=PtypeTraits<T>::indexMin;
  indexLimits[static_cast<int>(T)]=PtypeTraits<T>::indexLimit;
}

template<osl::Ptype T>
void osl::PtypeTable::initPtypeSub(Int2Type<false> isBasic)
{
  names[static_cast<int>(T)]=PtypeTraits<T>::name();
  csaNames[static_cast<int>(T)]=PtypeTraits<T>::csaName();
  moveMasks[static_cast<int>(T)]=PtypeTraits<T>::moveMask;
  betterToPromote[static_cast<int>(T)]=PtypeTraits<T>::betterToPromote;
}

template<osl::Ptype T>
void osl::PtypeTable::initPtype()
{
  initPtypeSub<T>(Int2Type<PtypeTraits<T>::isBasic>());
}

void osl::PtypeTable::init()
{
  numMaskLows.fill();
  numIndices.fill();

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
  effectTable.fill();
  effectTableNotLongU.fill();
  shortMoveMask.fill();
  BOOST_STATIC_ASSERT(sizeof(EffectContent) == 4);

  const int bad_i1 = newPtypeO(BLACK,ROOK)-PTYPEO_MIN;
  const int bad_i2 = newOffset32(-1,8)-OFFSET32_MIN;
  std::cerr << "---" << "\n";
  std::cerr << this << "\n";
  std::cerr << "black rook\n";
  std::cerr <<    &effect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) << "\n";
  std::cerr << &getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) << "\n";
  std::cerr << &effectTable[bad_i1][bad_i2] << "\n";
  std::cerr << &const_cast<const PtypeTable*>(this)->effectTable[bad_i1][bad_i2] << "\n";
  std::cerr <<    &effect(newPtypeO(BLACK,ROOK),newOffset32(2,8)) << "\n";
  std::cerr << &getEffect(newPtypeO(BLACK,ROOK),newOffset32(2,8)) << "\n";
  std::cerr << "white rook\n";
  std::cerr <<    &effect(newPtypeO(WHITE,ROOK),newOffset32(-1,8)) << "\n";
  std::cerr << &getEffect(newPtypeO(WHITE,ROOK),newOffset32(-1,8)) << "\n";
  std::cerr <<    &effect(newPtypeO(WHITE,ROOK),newOffset32(2,8)) << "\n";
  std::cerr << &getEffect(newPtypeO(WHITE,ROOK),newOffset32(2,8)) << "\n";
  std::cerr << "---" << "\n";
  assert(&effect(newPtypeO(WHITE,ROOK),newOffset32(2,8))
 	 == &getEffect(newPtypeO(WHITE,ROOK),newOffset32(2,8)));
  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);

  //    std::cerr << "moveMasks[ROOK]=" << moveMasks[ROOK] << std::endl;
  for(int ptype=PTYPE_MIN;ptype<=PTYPE_MAX;ptype++){
    for(int j=DIRECTION_MIN;j<=DIRECTION_MAX;j++){
      Direction dir=static_cast<Direction>(j);
      assert((getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0)
             || (std::cerr << ptype << " " << dir << "\n", 0));
      if((moveMasks[ptype]&(1<<dir))!=0){
	int dx=directionTable.getDxForBlack(dir);
	int dy=directionTable.getDyForBlack(dir);
	Offset32 offset32=newOffset32(dx,dy);
	Offset offset=newOffset(dx,dy);
	if(isLong(dir)){
	  shortMoveMask[0][dir-10]|=1<<(ptype-PTYPEO_MIN);
	  shortMoveMask[1][dir-10]|=1<<(ptype-16-PTYPEO_MIN);
	  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	  effectTable[ptype-PTYPEO_MIN][offset32-OFFSET32_MIN]=directEffectVal();
	  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	  effectTable[ptype-16-PTYPEO_MIN][-offset32-OFFSET32_MIN]=directEffectVal();
	  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	  for(int i=2;i<9;i++){
	    offset32=newOffset32(dx*i,dy*i);
	    assert(offset32-OFFSET32_MIN>=0);
	    assert(-offset32-OFFSET32_MIN>=0);
	    assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	    effectTable[ptype-PTYPEO_MIN][offset32-OFFSET32_MIN]=offsetEffectVal(offset);
	    assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	    effectTable[ptype-16-PTYPEO_MIN][-offset32-OFFSET32_MIN]=offsetEffectVal(-offset);
	    assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);

	    if(static_cast<int>(dir)!=LONG_U){
	      effectTableNotLongU[ptype-PTYPEO_MIN][offset32-OFFSET32_MIN]=effectTable[ptype-PTYPEO_MIN][offset32-OFFSET32_MIN];
	      effectTableNotLongU[ptype-16-PTYPEO_MIN][-offset32-OFFSET32_MIN]=effectTable[ptype-16-PTYPEO_MIN][-offset32-OFFSET32_MIN];
	    }
	  }
	}
	else{
	  shortMoveMask[0][dir]|=1<<(ptype-PTYPEO_MIN);
	  shortMoveMask[1][dir]|=1<<(ptype-16-PTYPEO_MIN);
	  assert(offset32-OFFSET32_MIN>=0 || ((std::cerr << dir << "," << offset32 << "," << OFFSET32_MIN << std::endl),0) );
	  assert(-offset-OFFSET32_MIN>=0 || ((std::cerr << dir << "," << offset32 << "," << OFFSET32_MIN << std::endl),0) );
	  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	  effectTable[ptype-PTYPEO_MIN][offset32-OFFSET32_MIN]=directEffectVal();
	  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	  effectTable[ptype-16-PTYPEO_MIN][-offset32-OFFSET32_MIN]=directEffectVal();
	  assert(getEffect(newPtypeO(BLACK,ROOK),newOffset32(-1,8)) == 0);
	}
      }
    }
  }
  //    std::cerr << "moveMasks[ROOK]=" << moveMasks[ROOK] << std::endl;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
