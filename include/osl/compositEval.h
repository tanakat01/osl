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

    static int pieceBias;
    static int composeValue(int val, int valPair)
    {
      const int result = val*pieceBias + valPair;
      assert(result % 2 == 0);
      return result;
    }

    int getVal() const{ return composeValue(ev.getVal(), pairEv.getVal()); }

    /** 歩1枚の価値 MTDF が使う */
    int pawnValue() const
    {
      return composeValue(ev.pawnValue(), pairEv.pawnValue());
    }

    /**
     * SOMA は pieceEval に任せる方針
     */
    template<class State,Player P>
    int computeValWithMove(const State& state,Move move) const
    {
      const int valEv = ev.computeValWithMove<State,P>(state,move);
      return composeValue(valEv, 
			  pairEv.computeValWithMove<State,P>(state,move));
    }
    template<class State,Player P>
    int computeValWithTakeBack(const State& state, Position focus) const
    {
      const int valEv = ev.computeValWithTakeBack<State,P>(state,focus);
      return composeValue(valEv, 
			  pairEv.computeValWithTakeBack<State,P>(state,focus));
    }

    template <class State>
    static int diffWithMove(const State& state, Move move)
    {
      return composeValue(PieceEval::diffWithMove(state, move),
			  PiecePairEval::diffWithMove(state, move));
    }

    template<class State> 
    void doSimpleMove(State const& state,Position from, Position to, 
		      int promoteMask)
    {
      ev.doSimpleMove(state,from,to,promoteMask);
      pairEv.doSimpleMove(state,from,to,promoteMask);
    }
    template<class State> 
    void doDropMove(State const& state,Position to,Ptype ptype)
    {
      ev.doDropMove(state,to,ptype);
      pairEv.doDropMove(state,to,ptype);
    }
    template<class State> 
    void doCaptureMove(State const& state,Position from, Position to, 
		       Piece victim,int promoteMask)
    {
      ev.doCaptureMove(state,from,to,victim,promoteMask);
      pairEv.doCaptureMove(state,from,to,victim,promoteMask);
    }
  public:
    template <Player P>
    static int minusInfty()
    {
      return composeValue(PieceEval::minusInfty<P>(),
			  PiecePairEval::minusInfty<P>());
    }
    static bool isEvalValueConsistent(int v)
    {
      return ((v % 2) == 0)
	&& EvalTraits<BLACK>::betterThan(v, minusInfty<BLACK>())
	&& EvalTraits<WHITE>::betterThan(v, minusInfty<WHITE>());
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
