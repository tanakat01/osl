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
const char* csaNames[16]={
  "",
  "",
  "TO",
  "NY",
  "NK",
  "NG",
  "UM",
  "RY",
  "OU",
  "KI",
  "FU",
  "KY",
  "KE",
  "GI",
  "KA",
  "HI",
};

const bool isPromotedFlags[16]={
  ALL_PTYPE_MEMBER(isPromotedFlag)
};

std::ostream& operator<<(std::ostream& os,const Ptype ptype){
  return os << ptypeNames[static_cast<int>(ptype)];
}
std::ostream& csaShow(std::ostream& os,const Ptype ptype){
  return os << csaNames[static_cast<int>(ptype)];
}
