#include <osl/ptype.h>
namespace osl{

PtypeTable ptypeTable;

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
