#include <cassert>
#include <osl/moveLogProb.h>
namespace osl{
  std::ostream& operator<<(std::ostream& os,MoveLogProb const& moveLogProb){
    return os << "MoveLogProb("<< moveLogProb.getMove() << "," <<
      moveLogProb.getLogProb() << ")";
  }
  bool operator==(MoveLogProb const& lhs,MoveLogProb const& rhs){
    return lhs.getMove()==rhs.getMove() && lhs.getLogProb()==rhs.getLogProb();
  }
}
