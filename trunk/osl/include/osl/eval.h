#ifndef _EVAL_H
#define _EVAL_H
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/evalTraits.h"

namespace osl
{
  template <class State>  struct ApplyDoUndoSimpleMove;
  template <class State>  struct ApplyDoUndoCaptureMove;
  template <class State>  struct ApplyDoUndoDropMove;
  template <class State>  struct DoUndoMoveLockSimple;
  template <class State>  struct DoUndoMoveLockCapture;
  template <class State>  struct DoUndoMoveLockDrop;

  /**
   * @param EvalT can be PieceEval
   */
  template<typename State,typename EvalT>
  class EvalState : public State
  {
  public:
    typedef EvalT eval_t;
  private:
    EvalT ev;

    friend class ApplyDoUndoSimpleMove<EvalState>;
    friend class ApplyDoUndoCaptureMove<EvalState>;
    friend class ApplyDoUndoDropMove<EvalState>;
    friend class DoUndoMoveLockSimple<EvalState>;
    friend class DoUndoMoveLockCapture<EvalState>;
    friend class DoUndoMoveLockDrop<EvalState>;
  public:
    explicit EvalState(State const& state);
    virtual ~EvalState();
    /** この辺のメソッドの内容を変えたら ApplyDoUndo{Simple,Drop,Capture}Move の内容も変更すること */
    void doSimpleMove(Position from, Position to, int promoteMask){
      ev.template doSimpleMove<State>(*this,from,to,promoteMask);
      State::doSimpleMove(from,to,promoteMask);
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      ev.template undoSimpleMove<State>(*this,from,to,promoteMask);
      State::undoSimpleMove(from,to,promoteMask);
    }
    void doDropMove(Position to,Ptype ptype){
      ev.template doDropMove<State>(*this,to,ptype);
      State::doDropMove(to,ptype);
    }
    void undoDropMove(Position to,Ptype ptype){
      ev.template undoDropMove<State>(*this,to,ptype);
      State::undoDropMove(to,ptype);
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
    int getVal() const { return ev.getVal(); }
    int pawnValue() const { return ev.pawnValue(); }
    const EvalT& getEval() const { return ev; }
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
    /** SOMA */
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
    /** SOMA なし */
    int computeValWithMoveWithoutSoma(Move move) const
    {
      return getVal() + ev.diffWithMove(*this, move);
    }
    /** SOMA の使用を第二引数の型で制御 */
    template<Player P>
    int computeValWithMove(Move move, Int2Type<true> useSoma) {
      return computeValWithMove<P>(move);
    }
    /** SOMA の使用を第二引数の型で制御 */
    template<Player P>
    int computeValWithMove(Move move, Int2Type<false> useSoma) {
      return computeValWithMoveWithoutSoma(move);
    }
    /**
     * 現在の局面の評価値と move 後の局面の差分(Pが得する場合が正とな
     * るよう符合を補正)を返す．
     * 実現確率探索用。通常は (getValWithMove() - getVal())*符合 だが
     * 実現確率を測定した評価関数と異なる評価関数(例: compositEval)
     * の場合は特別処理が実装されている。
     */
    template<Player P>
    int computeDiffAfterMoveForRP(Move move) {
      const int diff = ev.template computeDiffAfterMoveForRPAbs<EvalState<State,EvalT>,P>(*this,move);
      return (P==BLACK) ? diff : -diff;
    }
    int computeDiffAfterMoveForRP(Player p, Move move) {
      if (p==BLACK)
	return computeDiffAfterMoveForRP<BLACK>(move);
      else
	return computeDiffAfterMoveForRP<WHITE>(move);
    }

  };

  // doUndoMoves
  /**
   * default 版に比べて 評価関数の再計算をサボっている 
   * EvalT にコピーに向かないものを使いたくなった時は memento パターンなどを使うのだろう
   */
  template <typename Base, typename EvalT>
  struct ApplyDoUndoSimpleMove<EvalState<Base,EvalT> >
  {
    typedef EvalState<Base,EvalT> state_t;
    template <typename F>
    static void doUndoSimpleMove(state_t& s,
				 Position from, Position to, int promoteMask,F func)
    {
      EvalT oldEval = s.ev;
      s.ev.doSimpleMove(s,from, to, promoteMask);
      ApplyDoUndoSimpleMove<Base>::template doUndoSimpleMove<F>
	(s,from,to,promoteMask,func);
      s.ev = oldEval;
    }
  };
  template <class Base, class EvalT>
  struct ApplyDoUndoDropMove<EvalState<Base,EvalT> >
  {
    typedef EvalState<Base,EvalT> state_t;
    template <typename F>
    static void doUndoDropMove(state_t& s,
			      Position to, Ptype ptype,F func)
    {
      EvalT oldEval = s.ev;
      s.ev.doDropMove(s,to,ptype);
      ApplyDoUndoDropMove<Base>::template doUndoDropMove<F>
	(s,to,ptype,func);
      s.ev = oldEval;
    }
  };
  template <class Base, class EvalT>
  struct ApplyDoUndoCaptureMove<EvalState<Base,EvalT> >
  {
    typedef EvalState<Base,EvalT> state_t;
    template <typename F>
    static void doUndoCaptureMove(state_t& s, 
				  Position from, Position to, Piece p1, int promoteMask, F func)
    {
      EvalT oldEval = s.ev;
      s.ev.doCaptureMove(s, from, to, p1, promoteMask);
      ApplyDoUndoCaptureMove<Base>::template doUndoCaptureMove<F>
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
