/* pieceEval.h
 */
#ifndef _PIECEEVAL_H
#define _PIECEEVAL_H

#include "osl/eval/ptypeEvalTraits.h"
#include "osl/eval/evalTraits.h"
#include "osl/progress/progress32.h"
#include "osl/state/simpleState.h"
#include "osl/misc/carray.h"
#include <cassert>

namespace osl
{
  namespace eval
  {
    class PtypeEvalTable
    {
    private:
      CArray<int, PTYPEO_SIZE> ptypeO2Val;
      CArray<int, PTYPEO_SIZE> promoteVal;
      CArray<int, PTYPEO_SIZE> captureVal;
    public:
      PtypeEvalTable();
      ~PtypeEvalTable();
    private:
      void init();
    public:
      /**
       * 先手から見たptypeOの駒の価値
       */
      int value(PtypeO ptypeO) const{
	assert(isValidPtypeO(ptypeO));
	return ptypeO2Val[ptypeO-PTYPEO_MIN];
      }
      /**
       * ptypeの駒の価値
       */
      int value(Ptype ptype) const{
	assert(isValid(ptype));
	return ptypeO2Val[ptype-PTYPEO_MIN];
      }
      /**
       * ptypeOにpromoteした時の評価値の増減
       */
      int promoteValue(PtypeO ptypeO) const{
	assert(isPromoted(ptypeO));
	return promoteVal[ptypeO-PTYPEO_MIN];
      }
      /**
       * ownerのptypeOがcaptureされた時の評価値の増減
       */
      int captureValue(PtypeO ptypeO) const{
	assert(isValidPtypeO(ptypeO));
	return captureVal[ptypeO-PTYPEO_MIN];
      }
    };
    extern const PtypeEvalTable Ptype_Eval_Table;

    /**
     * 駒の価値ベースの評価関数.
     * 必ず偶数
     * 先手有利 +, 後手有利 -
     * 歩 PtypeEvalTraits<PAWN>::val 点
     */
    class PieceEval
    {
      int val;
    public:
      explicit PieceEval(const SimpleState& state);
      explicit PieceEval(int v) : val(v) {}
      static bool initialized() { return true; }
      void changeTurn() {}
      int value() const
      { 
	assert(isConsistentValueForNormalState<PieceEval>(val)); 
	return val; 
      }
      template <class State>
      static int diffWithMove(const State&, Move move)
      {
	const PtypeO capturePtypeO=newPtypeO(alt(move.player()),
					     move.capturePtype());
	int retVal=Ptype_Eval_Table.captureValue(capturePtypeO);
	if (move.isPromote())
	{
	  retVal+=Ptype_Eval_Table.promoteValue(move.ptypeO());
	}
	return retVal;
      }
      static int infty() { return 57984; }
      /**
       * move 後の評価値を取り返しを加味して求める
       */
      template<class State,Player P>
      int computeValWithMove(const State& state,Move move) const
      {
	typedef typename State::effect_state_t effect_state_t;
	return computeDiffAfterMove<effect_state_t,P>(state,move) + value();
      }
      template<class State>
      int computeValWithMove(const State& state,Move move) const
      {
	if (move.player() == BLACK)
	  return computeValWithMove<State,BLACK>(state,move);
	else
	  return computeValWithMove<State,WHITE>(state,move);
      }

      /**
       * EvalState 経由で探索の末端で呼ばれる評価関数
       *
       */
      template<class State,Player P>
      int computeValWithTakeBack(const State& state, Position /*focus*/) const
      {
	return computeValWithTakeBackMulti<State,P>(state);
      }

      /**
       * 評価値を注目する位置に関する取り返しを加味して求める
       *
       * move.to() == focus だった場合 computeValWithMove(state,move)
       * の結果と state.doMove(move), computeValWithTakeBack(focus)
       * の結果は一致
       * @param P focus にある駒の所有者 alt(P)が手番で取りを始める
       *   とみなす．(実際のstate.getTurn() と一致している必要はない)
       */
      template<class State,Player P>
      int computeValWithTakeBackLimited(const State& state, Position focus) const
      {
	typedef typename State::effect_state_t effect_state_t;
	return computeDiffAfterTakeBackLimited<effect_state_t,P>(state,focus) 
	  + value();
      }
      template<class State>
      int computeValWithTakeBackLimited(Player P, const State& state, Position focus) const
      {
	if (P == BLACK)
	  return computeValWithTakeBackLimited<State,BLACK>(state,focus);
	else
	  return computeValWithTakeBackLimited<State,WHITE>(state,focus);
      }

      template<class State,Player P>
      static int computeDiffAfterTakeBackLimited(const State& state, Position focus);
      template<class State>
      static int computeDiffAfterTakeBackLimited(Player P, const State& state, Position focus)
      {
	if (P == BLACK)
	  return PieceEval::template 
	    computeDiffAfterTakeBackLimited<State,BLACK>(state, focus);
	else
	  return PieceEval::template 
	    computeDiffAfterTakeBackLimited<State,WHITE>(state, focus);
      }

      /**
       * alt(P)にとって一番得な場所での取り合いの値
       *
       * computeValWithTakeBack より若干正確のはず．
       * @param P focus にある駒の所有者 alt(P)が手番で取りを始める
       *   (実際のstate.getTurn() と一致している必要はない)
       */
      template<class State,Player P>
      int computeValWithTakeBackMulti(const State& state) const
      {
	typedef typename State::effect_state_t effect_state_t;
	return computeDiffAfterTakeBackMulti<effect_state_t,P>(state) + value();
      }
      template<class State>
      int computeValWithTakeBackMulti(Player P, const State& state) const
      {
	if (P == BLACK)
	  return computeValWithTakeBackMulti<State,BLACK>(state);
	else
	  return computeValWithTakeBackMulti<State,WHITE>(state);
      }
    
      /** 
       * move による取り返し値の変化 (SOMA)
       *
       * - move 後のマスだけ考える
       * - 基本は価値の小さい順に調べる
       * - 順番に関して，PROMOTE の有無は考えていない
       * - 現在，飛車や香の利きはmove の後ろにあるものしか伸びない
       * - ?? 駒が味方の駒を飛び越える手も考える
       * - 数値の価値は Player にとって．
       * - 王手などは気にしない
       */
      template<class State,Player P>
      static int computeDiffAfterMove(const State& state,Move move);
      template<class State>
      static int computeDiffAfterMove(Player P, const State& state,Move move)
      {
	if (P == BLACK)
	  return computeDiffAfterMove<State,BLACK>(state,move);
	else
	  return computeDiffAfterMove<State,WHITE>(state,move);
      }
      template<class State,Player P>
      static int computeDiffAfterTakeBackMulti(const State& state);

      /** 
       * move による取り返し値の変化 
       *
       * - move 後のマスだけでなく他のマスも考えて一番得な場所に着手
       *   利きはmove.to()に関してのみ伸びる
       * - 王手などは気にしない
       * - move の後の長い利きは取り合いに考慮されないことがある
       */
      template<class State,Player P>
      static int computeDiffAfterMoveMulti(const State& state,Move move);
      template<class State>
      static int computeDiffAfterMoveMulti(Player P, const State& state,Move move)
      {
	if (P == BLACK)
	  return computeDiffAfterMoveMulti<State,BLACK>(state,move);
	else
	  return computeDiffAfterMoveMulti<State,WHITE>(state,move);
      }
    
      /**
       * 実現確率探索用取り返し値
       * 
       * 現在の局面の評価値と move 後の局面の差分(Pが得する場合が正とな
       * るよう符号を補正)を返す．
       */
      template<Player P,class State>
      static int computeDiffAfterMoveForRP(const State& state,Move move)
      {
	assert(move.player()==P);
	typedef typename State::effect_state_t effect_state_t;
	const int diff = computeDiffAfterMove<effect_state_t,P>(state,move);
	return (P==BLACK) ? diff : -diff;
      }
      template<class State>
      static int computeDiffAfterMoveForRP(const State& state, Move move)
      {
	if (move.player()==BLACK)
	  return computeDiffAfterMoveForRP<BLACK,State>(state,move);
	else
	  return computeDiffAfterMoveForRP<WHITE,State>(state,move);
      }
    private:
      void addVal(int d) { val+=d; }
    public:
      // 駒の増減はなし
      // しかし，promote時は変化
      void doSimpleMove(const SimpleState& state,Position from, Position /*to*/, 
			int promote_mask)
      {
	const Piece p0=state.getPieceOnBoard(from);
	const Piece new_piece=p0.promoteWithMask(promote_mask);
	addVal(Ptype_Eval_Table.value(new_piece.ptypeO())
	       - Ptype_Eval_Table.value(p0.ptypeO()));
      }
      void doDropMove(const SimpleState&, Position, Ptype)
      {
      }
      void doCaptureMove(const SimpleState& state,Position from, Position /*to*/, 
			 Piece target, int promote_mask)
      {
	const Piece p0=state.getPieceOnBoard(from);
	const Piece new_piece=p0.promoteWithMask(promote_mask);
	const PtypeO capturePtypeO=target.ptypeO();
	addVal(Ptype_Eval_Table.value(new_piece.ptypeO())-
	       Ptype_Eval_Table.value(p0.ptypeO())+
	       Ptype_Eval_Table.value(captured(capturePtypeO))-
	       Ptype_Eval_Table.value(capturePtypeO));
      }

      const Progress32 progress32() const { return Progress32(0); }
      /**
       * QuiescenceSearch の枝刈で使用
       */
      static int captureValue(PtypeO ptypeO)
      {
	return Ptype_Eval_Table.captureValue(ptypeO);
      }
      static int value(PtypeO ptypeO)
      {
	return Ptype_Eval_Table.value(ptypeO);
      }

      void update(const SimpleState& /*new_state*/, Move last_move)
      {
	if (last_move.isPass() || last_move.isDrop())
	  return;

	addVal(Ptype_Eval_Table.value(last_move.ptypeO())
	       - Ptype_Eval_Table.value(last_move.oldPtypeO()));
	if (last_move.capturePtype() != PTYPE_EMPTY) {
	  const PtypeO capture_ptypeo = last_move.capturePtypeO();
	  addVal(Ptype_Eval_Table.value(captured(capture_ptypeo))
		 - Ptype_Eval_Table.value(capture_ptypeo));
	}
      }
    };

  } // namespace eval
  using eval::PieceEval;
} // namespace osl

#endif /* _PIECEEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
