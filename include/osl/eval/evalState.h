#ifndef _EVAL_STATE_H
#define _EVAL_STATE_H
#include "osl/piece.h"
#include "osl/move.h"
#include "osl/eval/evalTraits.h"
#include "osl/apply_move/applyDoUndoXMove.h"
#include "osl/apply_move/doUndoMoveLockForward.h"

namespace osl
{
  namespace state
  {
    class SimpleState;
  }
  namespace eval
  {
    /**
     * (sample) 探索では使われていない
     * @param EvalT can be PieceEval
     */
    template<typename State,typename EvalT>
    class EvalState : public State
    {
    public:
      typedef EvalT eval_t;
    private:
      EvalT ev;

      friend class apply_move::ApplyDoUndoSimpleMove<BLACK,EvalState>;
      friend class apply_move::ApplyDoUndoCaptureMove<BLACK,EvalState>;
      friend class apply_move::ApplyDoUndoDropMove<BLACK,EvalState>;
      friend class apply_move::ApplyDoUndoSimpleMove<WHITE,EvalState>;
      friend class apply_move::ApplyDoUndoCaptureMove<WHITE,EvalState>;
      friend class apply_move::ApplyDoUndoDropMove<WHITE,EvalState>;
      friend class apply_move::DoUndoMoveLockSimple<EvalState>;
      friend class apply_move::DoUndoMoveLockCapture<EvalState>;
      friend class apply_move::DoUndoMoveLockDrop<EvalState>;
    public:
      explicit EvalState(const SimpleState& state);
      virtual ~EvalState();
      /** この辺のメソッドの内容を変えたら ApplyDoUndo{Simple,Drop,Capture}Move の内容も変更すること */
      void doSimpleMove(Position from, Position to, int promoteMask)
      {
	ev.doSimpleMove(*this,from,to,promoteMask);
	State::doSimpleMove(from,to,promoteMask);
      }
      void doDropMove(Position to,Ptype ptype)
      {
	ev.doDropMove(*this,to,ptype);
	State::doDropMove(to,ptype);
      }
      void doCaptureMove(Position from, Position to, Piece target, int promoteMask)
      {
	ev.doCaptureMove(*this,from,to,target,promoteMask);
	State::doCaptureMove(from,to,target,promoteMask);
      }
      bool isConsistent(bool showError=true) const;
      int getVal() const { return ev.getVal(); }
      int pawnValue() const { return ev.pawnValue(); }
      const EvalT& getEval() const { return ev; }
      /** SOMA 
       * @param P 手番
       */
      template <Player P>
      int computeValWithMove(Move move) {
	return ev.template computeValWithMove<EvalState,P>(*this,move);
      }
      /** SOMA
       * @param P 手番でないほう
       */
      template <Player P>
      int computeValWithTakeBack(Position lastTo) {
	return ev.template computeValWithTakeBack<EvalState,P>(*this,lastTo);
      }
      int computeValWithTakeBack(Player P, Position lastTo) {
	if (P == BLACK)
	  return computeValWithTakeBack<BLACK>(lastTo);
	else
	  return computeValWithTakeBack<WHITE>(lastTo);
      }
      int computeValWithMove(Move move) 
      {
	if (move.player()==BLACK)
	  return computeValWithMove<BLACK>(move);
	else
	  return computeValWithMove<WHITE>(move);
      }
      /** SOMA なし */
      int computeValWithMoveWithoutSoma(Move move) const
      {
	return getVal() + ev.diffWithMove(*this, move);
      }
    };

  } // namespace eval

  namespace apply_move
  {
    using eval::EvalState;
    /**
     * default 版に比べて 評価関数の再計算をサボっている 
     * EvalT にコピーに向かないものを使いたくなった時は memento パターンなどを使うのだろう
     */
    template <Player P,typename Base, typename EvalT>
    struct ApplyDoUndoSimpleMove<P,EvalState<Base,EvalT> >
    {
      typedef EvalState<Base,EvalT> state_t;
      template <typename F>
      static void doUndoSimpleMove(state_t& s,
				   Position from, Position to, int promoteMask,F& func)
      {
	EvalT oldEval = s.ev;
	s.ev.doSimpleMove(s,from, to, promoteMask);
	ApplyDoUndoSimpleMove<P,Base>::template doUndoSimpleMove<F>
	  (s,from,to,promoteMask,func);
	s.ev = oldEval;
      }
    };
    template <Player P,class Base, class EvalT>
    struct ApplyDoUndoDropMove<P,EvalState<Base,EvalT> >
    {
      typedef EvalState<Base,EvalT> state_t;
      template <typename F>
      static void doUndoDropMove(state_t& s,
				 Position to, Ptype ptype,F& func)
      {
	EvalT oldEval = s.ev;
	s.ev.doDropMove(s,to,ptype);
	ApplyDoUndoDropMove<P,Base>::template doUndoDropMove<F>
	  (s,to,ptype,func);
	s.ev = oldEval;
      }
    };
    template <Player P,class Base, class EvalT>
    struct ApplyDoUndoCaptureMove<P,EvalState<Base,EvalT> >
    {
      typedef EvalState<Base,EvalT> state_t;
      template <typename F>
      static void doUndoCaptureMove(state_t& s, 
				    Position from, Position to, Piece target, int promoteMask, F& func)
      {
	EvalT oldEval = s.ev;
	s.ev.doCaptureMove(s, from, to, target, promoteMask);
	ApplyDoUndoCaptureMove<P,Base>::template doUndoCaptureMove<F>
	  (s, from, to, target, promoteMask, func);
	s.ev = oldEval;
      }
    };

    template<typename State,typename EvalT>
    class DoUndoMoveLockSimple<EvalState<State, EvalT> >;
    template<typename State,typename EvalT>
    class DoUndoMoveLockCapture<EvalState<State, EvalT> >;
    template<typename State,typename EvalT>
    class DoUndoMoveLockDrop<EvalState<State, EvalT> >;
  } // namespace apply_move
} // namespace osl
#endif /* _EVAL_STATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
