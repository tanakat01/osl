/* applyMove.h
 */
#ifndef _APPLY_MOVE_H
#define _APPLY_MOVE_H

#include "osl/position.h"
#include "osl/move.h"
#include "osl/piece.h"
#include "osl/pathEncoding.h"

namespace osl
{
  // Implementations are provided for evrey States.
  // It is important not to provide default implementations,
  // so as to detect missing implementation in compilation error
  template <Player P,class State>
  struct ApplyDoUndoSimpleMove;
  template <Player P,class State>
  struct ApplyDoUndoCaptureMove;
  template <Player P,class State>
  struct ApplyDoUndoDropMove;

  /**
   * doUndoMove を呼ぶためのインターフェース
   * 
   * ApplyMove<BLACK>::doUndoMove(state, move, function);
   * のように使う。
   * 各State は ApplyDoUndoXXXMove<State> の特殊化版を実装する
   */  
  template<Player P>
  struct ApplyMove
  {
    template <class State, class Func>
    static void doUndoMove(State& state, Move move, Func &f)
    {
      assert(P == getPlayer(move));
      assert(move && isValid(move));
      Position from=getFrom(move);
      Position to=getTo(move);
      if (isOffBoard(from))
      {
	assert(state.getPieceAt(to) == PIECE_EMPTY);
	ApplyDoUndoDropMove<P,State>::template doUndoDropMove<Func>(state,to,getPtype(move),f);
      }
      else
      {
	assert(state.getPieceAt(from) != PIECE_EMPTY);
	Piece captured=state.getPieceAt(to);
	if (captured != PIECE_EMPTY)
	{
	  ApplyDoUndoCaptureMove<P,State>::template doUndoCaptureMove<Func>
	    (state,from,to,captured,getPromoteMask(move),f);
	}
	else
	{
	  ApplyDoUndoSimpleMove<P,State>::template doUndoSimpleMove<Func>
	    (state,from,to,getPromoteMask(move),f);
	}
      }
    }
    /**
     * doUndoMove の PathEncoding をメンテナンスするバージョン
     */
    template <class State, class Helper>
    static 
    void doUndoMove(State& state, PathEncoding& path, Move move, Helper& h)
    {
      PathEncoding oldPath = path;
      path.pushMove(move);
      ApplyMove<P>::doUndoMove(state,move,h);
      path = oldPath;
    }
  };

  struct ApplyMoveOfTurn
  {
    /**
     * doUndoMove を呼ぶためのインターフェース
     * 
     * ApplyMoveOfTurn::doUndoMove(state, move, function);
     * のように使う。
     * ApplyMove と違って Player をtemplate 引数にする必要がない
     */  
    template <class State, class Func>
    static void doUndoMove(State& state, Move move, Func &f)
    {
      assert(state.getTurn() == getPlayer(move));
      if (getPlayer(move) == BLACK)
	ApplyMove<BLACK>::doUndoMove(state, move, f);
      else
	ApplyMove<WHITE>::doUndoMove(state, move, f);
    }

    /**
     * undo しない move を呼ぶ時の interface
     */
    template<typename State>
    static void doMove(State& state, Move move)
    {
      assert(state.isAlmostValidMove(move));
      const Position from=getFrom(move);
      const Position to=getTo(move);
      if (isOffBoard(from))
      {
	state.doDropMove(to,getPtype(move));
      }
      else
      {
	const Piece captured = state.getPieceOnBoard(to);
	if (captured != PIECE_EMPTY)
	{
	  state.doCaptureMove(from,to,captured,getPromoteMask(move));
	}
	else
	{
	  state.doSimpleMove(from,to,getPromoteMask(move));
	}
      }
      state.changeTurn();
    }

    /**
     * 評価関数に変更を反映させるときの interface
     *
     * 普段は EvalState::doMove が面倒を見るが，
     * EvalState とは別にテストしたいときに用いる
     * @param Eval PieceEval とか Progress など
     */
    template<typename Eval, typename State>
    static void doMove(Eval& e, const State& state, Move move)
    {
      const Position from = getFrom(move);
      const Position to = getTo(move);
      if (isOffBoard(from))
      {
	e.doDropMove(state, to, getPtype(move));
      }
      else
      {
	const Piece captured = state.getPieceOnBoard(to);
	if (captured != PIECE_EMPTY)
	{
	  e.doCaptureMove(state, from, to, captured, getPromoteMask(move));
	}
	else
	{
	  e.doSimpleMove(state, from, to, getPromoteMask(move));
	}
      }
    }

  };
} // namespace osl


#endif /* _APPLY_MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
