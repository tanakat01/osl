#ifndef _EVAL_H
#define _EVAL_H
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/evalTraits.h"

namespace osl{
  /**
   * @param EvalT can be PieceEval
   */
  template<typename State,typename EvalT>
  class EvalState : public State{
  public:
    typedef EvalT eval_t;
  private:
    EvalT ev;
  public:
    explicit EvalState(State const& state);
    virtual ~EvalState();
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

}
#endif // _EVAL_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
