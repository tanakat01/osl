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
    static const int pieceBias=16;
#endif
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
    int computeValWithMove(State& state,Move move) const
    {
      const int valEv = ev.computeValWithMove<State,P>(state,move);
      // 自玉に王手なら pairEv の方は計算する必要がない
      if (valEv == ev.minusInfty<P>() + EvalTraits<P>::delta*2)
	return minusInfty<P>() + EvalTraits<P>::delta*2;

      return composeValue(valEv, 
			  pairEv.computeValWithMove<State,P>(state,move));
    }
    /** 実現確率探索用 */
    template<class State,Player P>
    int computeDiffAfterMoveForRP(State& state,Move move) const
    {
      // pieceEval に任せる． composeValue してはいけない
      return ev.computeDiffAfterMoveForRP<State,P>(state,move);
    }

    template <class State>
    int diffWithMove(const State& state, Move move) const
    {
      return composeValue(ev.diffWithMove(state, move),
			  pairEv.diffWithMove(state, move));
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
    void doDropMove(State const& state,Position to,Ptype ptype){
      ev.doDropMove(state,to,ptype);
      pairEv.doDropMove(state,to,ptype);
    }
    template<class State> 
    void undoDropMove(State const& state,Position to,Ptype ptype){
      ev.undoDropMove(state,to,ptype);
      pairEv.undoDropMove(state,to,ptype);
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
