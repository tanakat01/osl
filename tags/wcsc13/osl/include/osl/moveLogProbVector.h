#ifndef _MOVE_LOG_PROB_VECTOR_H
#define _MOVE_LOG_PROB_VECTOR_H
#include "osl/piece.h"
#include "osl/moveLogProb.h"
#include <iosfwd>
namespace osl{
  class MoveLogProbVector{
    static const size_t MoveMax=600;
    MoveLogProb moves[MoveMax];
    int index;
  public:
    MoveLogProbVector(){ init(); }
    void init() { index=0; }
    // setter, getter
    size_t size() const { return index; }
    MoveLogProb const& operator[] (size_t i) const{
      return moves[i];
    }
    const MoveLogProb* begin() const { return &moves[0]; }
    const MoveLogProb* end()   const { return &moves[index]; }

    MoveLogProb* begin() { return &moves[0]; }
    MoveLogProb* end() { return &moves[index]; }
    // 
    void add(Move move,int prob){
      moves[index++]=MoveLogProb(move,prob);
      assert(size()<MoveMax);
    }
  };
  std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv);

} 
#endif // _MOVE_LOG_PROB_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
