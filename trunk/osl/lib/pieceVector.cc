#include "osl/pieceVector.h"
#include "osl/pieceEval.h"
#include <algorithm>
#include <iostream>

namespace osl
{
  struct PieceLessThan
  {
    bool operator()(Piece p0,Piece p1){
      const Ptype ptype0=unpromote(p0.ptype());
      const Ptype ptype1=unpromote(p1.ptype());
      return Ptype_Eval_Table.getVal(ptype0)<Ptype_Eval_Table.getVal(ptype1);
    }
  };
} // namespace osl

void osl::PieceVector::sort()
{
  std::sort(begin(),end(),PieceLessThan());
}

std::ostream& osl::operator<<(std::ostream& os,PieceVector const& pv)
{
  os << "PieceVector";
  for(size_t i=0; i<pv.size(); i++) {
    os << " " << pv[i];
  }
  return os << std::endl;
}
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
