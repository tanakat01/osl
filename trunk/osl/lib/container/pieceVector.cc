#include "osl/container/pieceVector.h"
#include "osl/eval/pieceEval.h"
#include <algorithm>
#include <iostream>

namespace osl
{
  struct PieceLessThan
  {
    bool operator()(Piece p0,Piece p1){
      const Ptype ptype0=unpromote(p0.ptype());
      const Ptype ptype1=unpromote(p1.ptype());
      return (eval::Ptype_Eval_Table.getVal(ptype0)
	      < eval::Ptype_Eval_Table.getVal(ptype1));
    }
  };
} // namespace osl

void osl::container::PieceVector::sort()
{
  std::sort(begin(),end(),PieceLessThan());
}

std::ostream& osl::container::operator<<(std::ostream& os,PieceVector const& pv)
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
