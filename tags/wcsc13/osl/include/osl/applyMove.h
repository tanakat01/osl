/* applyMove.h
 */
#ifndef _APPLY_MOVE_H
#define _APPLY_MOVE_H

#include "osl/position.h"
#include "osl/move.h"
#include "osl/piece.h"
#ifdef APPLY_MOVE_DEBUG
#  include <boost/type_traits/is_base_and_derived.hpp>
#  include <boost/static_assert.hpp>
#endif

namespace osl
{
  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoPutMove;

  /**
   * doUndoMove を呼ぶためのインターフェース
   * 
   * ApplyMove::doUndoMove(state, move, function);
   * のように使う。
   * 各State は ApplyDoUndoSimpleMove<State> (など)の特殊化版を実装すれば高速化できる。
   */  
  struct ApplyMove
  {
    template <class State, class Func>
    static void doUndoMove(State& state, Move move, Func f)
    {
      Position from=getFrom(move);
      Position to=getTo(move);
      if(from==OFFBOARD){
	assert(state.getPieceAt(to) == PIECE_EMPTY);
	ApplyDoUndoPutMove<State>::template doUndoPutMove<State,Func>(state,to,getPtype(move),f);
      }
      else{
	assert(state.getPieceAt(from) != PIECE_EMPTY);
	Piece p1=state.getPieceAt(to);
	if(p1 != PIECE_EMPTY){
	  ApplyDoUndoCaptureMove<State>::template doUndoCaptureMove<State,Func>
	    (state,from,to,p1,getPromoteMask(move),f);
	}
	else{
	  ApplyDoUndoSimpleMove<State>::template doUndoSimpleMove<State,Func>
	    (state,from,to,getPromoteMask(move),f);
	}
      }
    }
  };

  // default implementations
  // 
  template <class State>
  struct ApplyDoUndoSimpleMove
  {
    /**
     * doMove と undoMove 相当の処理をState 型に関して処理を行い
     * func には ActualState 型で渡す
     *
     * 通常は State == ActualState であるが，継承関係の下位(子孫)
     * に置いて ApplyDoUndoSimpleMove などの特別版が定義されていると
     * State が ActualState の親クラスである状態で呼ばれる
     */
    template <class ActualState, typename F>
    static void doUndoSimpleMove(ActualState& realState, 
				 Position from, Position to, int promoteMask,F func){
#ifdef APPLY_MOVE_DEBUG
      BOOST_STATIC_ASSERT((boost::is_base_and_derived<State,ActualState>::value));
#endif
      State& s(realState);		// キャスト
      
      s.doSimpleMove(from,to,promoteMask);
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
      s.undoSimpleMove(from,to,promoteMask);
    }
  };
  template <class State>
  struct ApplyDoUndoPutMove
  {
    template <class ActualState, typename F>
    static void doUndoPutMove(ActualState& realState, Position to, Ptype ptype,F func){
#ifdef APPLY_MOVE_DEBUG
      BOOST_STATIC_ASSERT((boost::is_base_and_derived<State,ActualState>::value));
#endif
      State& s(realState);		// キャスト

      s.doPutMove(to,ptype);
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
      s.undoPutMove(to,ptype);
    }
  };
  template <class State>
  struct ApplyDoUndoCaptureMove
  {
    template <class ActualState, typename F>
    static void doUndoCaptureMove(ActualState& realState, Position from, Position to, Piece victim, 
				  int promoteMask, F func){
#ifdef APPLY_MOVE_DEBUG
      BOOST_STATIC_ASSERT((boost::is_base_and_derived<State,ActualState>::value));
#endif
      State& s(realState);		// キャスト

      Ptype capturePtype=getPtype(victim);
      s.doCaptureMove(from,to,victim,promoteMask);
      s.setTurn(alt(s.getTurn()));
      func(realState,to);
      s.setTurn(alt(s.getTurn()));
      s.undoCaptureMove(from,to,capturePtype,promoteMask);
    }
  };
}


#endif /* _APPLY_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
