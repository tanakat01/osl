#include <osl/ptype.h>
namespace osl{

const PtypeTable ptypeTable;

std::ostream& operator<<(std::ostream& os,const Ptype ptype){
  return os << ptypeTable.getName(ptype);
}
std::ostream& csaShow(std::ostream& os,const Ptype ptype){
  return os << ptypeTable.getCsaName(ptype);
}

} // namespace osl
