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
    MoveLogProb* begin() { return &moves[0]; }
    MoveLogProb* end() { return &moves[index]; }
    // 
    void add(Move move,int prob){
      moves[index++]=MoveLogProb(move,prob);
      assert(size()<MoveMax);
    }
  };
  static std::ostream& operator<<(std::ostream& os,MoveLogProbVector const& mv){
    os<< "LogProbVectorn" << std::endl;
    for(size_t i=0;i<mv.size();i++){
      os<<mv[i]<<std::endl;
    }
    return os<<std::endl;
  }
  template<class State,typename LimitPolicy>
  class LimitAction{
    MoveLogProbVector& moves;
    int limit;
  public:
    LimitAction(MoveLogProbVector& m,int limit):limit(limit),moves(m){}
    // 
    void add(State& state,Move move){
      int moveLimit=LimitPolicy::computeProb(state,move);
      if( limit<moveLimit ) return; 
      moves.add(move,moveLimit);
    }
    /** コマをとらないMove */
    void doSimpleMove(State& state,Position from,Position to,Ptype ptype, bool isPromote,Player p){
      add(state,newMove(from,to,ptype,PTYPE_EMPTY,isPromote,p));
    }
    /** コマを取る(かもしれない?)Move */
    void doUnknownMove(State& state,Position from,Position to,Piece p1,Ptype ptype,bool isPromote,Player p){
      add(state,newMove(from,to,ptype,getPtype(p1),isPromote,p));
    }
    /** コマを打つMove */
    void doPutMove(State& state,Position to,Ptype ptype,Player p){
      add(state,newPut(to,ptype,p));
    }
  };

} 
#endif // _MOVE_LOG_PROB_VECTOR_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
