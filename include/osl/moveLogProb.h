#ifndef _MOVELOGPROB_H
#define _MOVELOGPROB_H

#include "osl/move.h"
#include <iosfwd>

namespace osl
{
  class MoveLogProb{
    Move move;
    int logProb;
  public:
    MoveLogProb(Move m,int l) :move(m),logProb(l){}
    MoveLogProb(){}
    Move getMove()const{ return move; }
    int getLogProb()const{ return logProb; }
  };
  std::ostream& operator<<(std::ostream& os,MoveLogProb const& moveLogProb);
  bool operator==(MoveLogProb const& lhs,MoveLogProb const& rhs);
} // namespace ostream


#endif /* _MOVELOGPROB_H */
