/* compositEval.h
 */
#ifndef _COMPOSITEVAL_H
#define _COMPOSITEVAL_H

#include "osl/pieceEval.h"
#include "osl/piecePairEval.h"
namespace osl
{
  class CompositEval
  {
    PieceEval ev;
    PiecePairEval pairEv;
  public:
    template<class State>
    CompositEval(State const& state);

#ifdef DEBUG
    static int pieceBias;
#else
    static const int pieceBias=4;
#endif
    static int composeValue(int val, int valPair)
    {
      return val*pieceBias + valPair;
    }

    int getVal() const{ return composeValue(ev.getVal(), pairEv.getVal()); }
    /**
     * SOMA は pieceEval に任せる方針 (実現確率が pieceEval 差分に依存しているため)
     */
    template<class State,Player P>
    int computeValWithMove(State& state,Move move) const
    {
      return composeValue(ev.computeValWithMove<State,P>(state,move), pairEv.getVal());
    }

    template<class State> 
    void doSimpleMove(State const& state,Position from, Position to, int promoteMask){
      ev.doSimpleMove(state,from,to,promoteMask);
      pairEv.doSimpleMove(state,from,to,promoteMask);
    }
    /** この時 state は undo する前 
     * from から to に戻るので undoSimpleMove とは from と to の扱いが逆
     */
    template<class State> 
    void undoSimpleMove(State const& state,Position from, Position to, int promoteMask){
      ev.undoSimpleMove(state,from,to,promoteMask);
      pairEv.undoSimpleMove(state,from,to,promoteMask);
    }
    template<class State> 
    void doPutMove(State const& state,Position to,Ptype ptype){
      ev.doPutMove(state,to,ptype);
      pairEv.doPutMove(state,to,ptype);
    }
    template<class State> 
    void undoPutMove(State const& state,Position to,Ptype ptype){
      ev.undoPutMove(state,to,ptype);
      pairEv.undoPutMove(state,to,ptype);
    }
    template<class State> 
    void doCaptureMove(State const& state,Position from, Position to, Piece victim,int promoteMask){
      ev.doCaptureMove(state,from,to,victim,promoteMask);
      pairEv.doCaptureMove(state,from,to,victim,promoteMask);
    }
    template<class State> 
    void undoCaptureMove(State const& state,Position from, Position to, Ptype capturePtype,int promoteMask){
      ev.undoCaptureMove(state,from,to,capturePtype,promoteMask);
      pairEv.undoCaptureMove(state,from,to,capturePtype,promoteMask);
    }
  private:
    static int minusInfty(Int2Type<BLACK>)
    {
      return std::numeric_limits<int>::min();
    }
    static int minusInfty(Int2Type<WHITE>)
    {
      return std::numeric_limits<int>::max();
    }
  public:
    template <Player P>
    static int minusInfty()
    {
      return minusInfty(Int2Type<P>());
    }
    static bool isEvalValueConsistent(int v)
    {
      return betterThan<BLACK>(v, minusInfty<BLACK>())
	&& betterThan<WHITE>(v, minusInfty<WHITE>());
    }
  };

  template<class State>
  CompositEval::CompositEval(State const& state) 
    : ev(state), pairEv(state)
  {
  }
};

#endif /* _COMPOSITEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
