#include <osl/ptype.h>
namespace osl{

  PtypeTable ptypeTable;

  bool canPutTo(Player pl,Ptype ptype,Position pos){
    if(pl==BLACK) return canPutToBy<BLACK>(ptype,pos);
    else return canPutToBy<WHITE>(ptype,pos);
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
