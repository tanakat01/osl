#ifndef _EVAL_H
#define _EVAL_H
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/evalTraits.h"

namespace osl{

  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoPutMove;

  /**
   * @param EvalT can be PieceEval
   */
  template<typename State,typename EvalT>
  class EvalState : public State{
  public:
    typedef EvalT eval_t;
  private:
    EvalT ev;

    friend class ApplyDoUndoSimpleMove<EvalState>;
    friend class ApplyDoUndoCaptureMove<EvalState>;
    friend class ApplyDoUndoPutMove<EvalState>;
  public:
    explicit EvalState(State const& state);
    virtual ~EvalState();
    /** この辺のメソッドの内容を変えたら ApplyDoUndo{Simple,Put,Capture}Move の内容も変更すること */
    void doSimpleMove(Position from, Position to, int promoteMask){
      ev.template doSimpleMove<State>(*this,from,to,promoteMask);
      State::doSimpleMove(from,to,promoteMask);
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      ev.template undoSimpleMove<State>(*this,from,to,promoteMask);
      State::undoSimpleMove(from,to,promoteMask);
    }
    void doPutMove(Position to,Ptype ptype){
      ev.template doPutMove<State>(*this,to,ptype);
      State::doPutMove(to,ptype);
    }
    void undoPutMove(Position to,Ptype ptype){
      ev.template undoPutMove<State>(*this,to,ptype);
      State::undoPutMove(to,ptype);
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      ev.template doCaptureMove<State>(*this,from,to,p1,promoteMask);
      State::doCaptureMove(from,to,p1,promoteMask);
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      ev.template undoCaptureMove<State>(*this,from,to,capturePtype,promoteMask);
      State::undoCaptureMove(from,to,capturePtype,promoteMask);
    }
    void doMove(Move move){ doMoveFun(*this,move);  }
    void undoMove(Move move){ undoMoveFun(*this,move);  }
    bool isConsistent(bool showError=true) const;
    int getVal() const{
      return ev.getVal();
    }

    /** 
     * Player P の王に利きがあるかどうか
     * effectState に作るかどうか迷うところ
     */
    template <Player P>
    bool kingCanBeCaptured()
    {
      const int kingIndex=ptypeTable.getKingIndex(P);
      const Position kingPosition=getPosition(getPieceOf(kingIndex));
      return hasEffectBy(PlayerTraits<P>::opponent, kingPosition);
    }
    bool kingCanBeCaptured(Player P)
    {
      if (P==BLACK)
	return kingCanBeCaptured<BLACK>();
      else
	return kingCanBeCaptured<WHITE>();
    }
    
    template<Player P>
    int computeValWithMove(Move move) {
      return ev.template computeValWithMove<EvalState<State,EvalT>,P>(*this,move);
    }
    int computeValWithMove(Player p, Move move) {
      if (p==BLACK)
	return computeValWithMove<BLACK>(move);
      else
	return computeValWithMove<WHITE>(move);
    }
  };

  // doUndoMoves
  /**
   * default 版に比べて 評価関数の再計算をサボっている 
   * EvalT にコピーに向かないものを使いたくなった時は memento パターンなどを使うのだろう
   */
  template <typename State, typename EvalT>
  struct ApplyDoUndoSimpleMove<EvalState<State,EvalT> >
  {
    template <typename F>
    static void doUndoSimpleMove(EvalState<State,EvalT>& s, 
				 Position from, Position to, int promoteMask,F func){
      EvalT oldEval = s.ev;
      s.ev.doSimpleMove(s,from, to, promoteMask);
      ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<F>
	(s,from,to,promoteMask,func);
      s.ev = oldEval;
    }
  };
  template <class State, class EvalT>
  struct ApplyDoUndoPutMove<EvalState<State,EvalT> >
  {
    template <typename F>
    static void doUndoPutMove(EvalState<State,EvalT>& s,
			      Position to, Ptype ptype,F func){
      EvalT oldEval = s.ev;
      s.ev.doPutMove(s,to,ptype);
      ApplyDoUndoPutMove<State>::template doUndoPutMove<F>
	(s,to,ptype,func);
      s.ev = oldEval;
    }
  };
  template <class State, class EvalT>
  struct ApplyDoUndoCaptureMove<EvalState<State,EvalT> >
  {
    template <typename F>
    static void doUndoCaptureMove(EvalState<State,EvalT>& s, 
				  Position from, Position to, Piece p1, int promoteMask, F func){
      EvalT oldEval = s.ev;
      s.ev.doCaptureMove(s, from, to, p1, promoteMask);
      ApplyDoUndoCaptureMove<State>::template doUndoCaptureMove<F>
	(s, from, to, p1, promoteMask, func);
      s.ev = oldEval;
    }
  };
}
#endif // _EVAL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
