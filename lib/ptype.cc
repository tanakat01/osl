#include "ptype.h"

const char* ptypeNames[16]={
  "PTYPE_EMPTY",
  "PTYPE_EDGE",
  "PPAWN",
  "PLANCE",
  "PKNIGHT",
  "PSILVER",
  "PBISHOP",
  "PRUKE",
  "KING",
  "GOLD",
  "PAWN",
  "LANCE",
  "KNIGHT",
  "SILVER",
  "BISHOP",
  "RUKE",
};

const bool isPromotedFlags[16]={
  ALL_PTYPE_MEMBER(isPromotedFlag)
};

ostream& operator<<(ostream& os,const Ptype ptype){
  return os << ptypeNames[static_cast<int>(ptype)];
}
