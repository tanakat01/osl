/* pieceEval.h
 */
#ifndef _PIECEEVAL_H
#define _PIECEEVAL_H

#include "osl/misc/loki.h"
#include "osl/piece.h"
#include "osl/ptype.h"
#include "osl/move.h"
#include "osl/eval/evalTraits.h"
#include "osl/misc/carray.h"
#include "osl/state/simpleState.h"
#include <cassert>

namespace osl
{
  namespace eval
  {
    template<Ptype T>
    struct PtypeEvalTraits;
  
    template<>
    struct PtypeEvalTraits<PAWN>{
      static const int val=100;
    };

    template<>
    struct PtypeEvalTraits<PPAWN>{
      static const int val=600;
    };

    template<>
    struct PtypeEvalTraits<LANCE>{
      static const int val=400;
    };

    template<>
    struct PtypeEvalTraits<PLANCE>{
      static const int val=600;
    };

    template<>
    struct PtypeEvalTraits<KNIGHT>{
      static const int val=400;
    };

    template<>
    struct PtypeEvalTraits<PKNIGHT>{
      static const int val=600;
    };

    template<>
    struct PtypeEvalTraits<SILVER>{
      static const int val=550;
    };

    template<>
    struct PtypeEvalTraits<PSILVER>{
      static const int val=600;
    };

    template<>
    struct PtypeEvalTraits<GOLD>{
      static const int val=600;
    };

    template<>
    struct PtypeEvalTraits<BISHOP>{
      static const int val=800;
    };

    template<>
    struct PtypeEvalTraits<PBISHOP>{
      static const int val=1150;
    };

    template<>
    struct PtypeEvalTraits<ROOK>{
      static const int val=950;
    };

    template<>
    struct PtypeEvalTraits<PROOK>{
      static const int val=1300;
    };

    template<>
    struct PtypeEvalTraits<KING>{
      static const int val=10000;
    };
  
    class PtypeEvalTable
    {
    private:
      CArray<int, PTYPEO_SIZE> ptypeO2Val;
      CArray<int, PTYPEO_SIZE> promoteVal;
      CArray<int, PTYPEO_SIZE> captureVal;
      CArray<int, 2> delta;
    public:
      PtypeEvalTable();
      ~PtypeEvalTable();
    private:
      void init();
    public:
      /**
       * 先手から見たptypeOの駒の価値
       */
      int getVal(PtypeO ptypeO) const{
	assert(isValidPtypeO(ptypeO));
	return ptypeO2Val[ptypeO-PTYPEO_MIN];
      }
      /**
       * ptypeの駒の価値
       */
      int getVal(Ptype ptype) const{
	assert(isValid(ptype));
	return ptypeO2Val[ptype-PTYPEO_MIN];
      }
      /**
       * playerにとってちょっと高い値
       */
      int getDelta(Player player) const{
	assert(isValid(player));
	return delta[playerToIndex(player)];
      }
      /**
       * ptypeOにpromoteした時の評価値の増減
       */
      int getPromoteVal(PtypeO ptypeO) const{
	assert(isPromoted(ptypeO));
	return promoteVal[ptypeO-PTYPEO_MIN];
      }
      /**
       * ownerのptypeOがcaptureされた時の評価値の増減
       */
      int getCaptureVal(PtypeO ptypeO) const{
	assert(isValidPtypeO(ptypeO));
	return captureVal[ptypeO-PTYPEO_MIN];
      }
    };
    extern const PtypeEvalTable Ptype_Eval_Table;

    /**
     * 駒の価値ベースの評価関数
     * 必ず偶数
     * 先手有利 +, 後手有利 -
     * 歩100点
     */
    class PieceEval
    {
      int val;
    public:
      explicit PieceEval(const SimpleState& state);
      explicit PieceEval(int v) : val(v) {}
      int getVal() const
      { 
	assert(isEvalValueConsistent(val)); 
	return val; 
      }
      template <class State>
      static int diffWithMove(const State&, Move move)
      {
	const PtypeO capturePtypeO=newPtypeO(alt(move.player()),
					     move.capturePtype());
	int retVal=Ptype_Eval_Table.getCaptureVal(capturePtypeO);
	if (move.isPromote())
	{
	  retVal+=Ptype_Eval_Table.getPromoteVal(move.ptypeO());
	}
	return retVal;
      }
    private:
      static int minusInfty(Int2Type<BLACK>)
      {
	return -45300;
      }
      static int minusInfty(Int2Type<WHITE>)
      {
	return 45300;
      }
    public:
      template <Player P>
      static int minusInfty()
      {
	return minusInfty(Int2Type<P>());
      }
      static bool isEvalValueConsistent(int v)
      {
	// 取り合い解析で玉が巻き込まれると pieceEval で 45300 にはなる可能性がある?
	return ((v % 2) == 0)
	  && EvalTraits<BLACK>::betterThan(v, minusInfty<BLACK>())
	  && EvalTraits<WHITE>::betterThan(v, minusInfty<WHITE>());
      }
      /** 歩1枚の価値 MTDF が使う */
      int pawnValue() const
      {
	return PtypeEvalTraits<PAWN>::val;
      }
    
      /**
       * move 後の評価値を取り返しを加味して求める
       */
      template<class State,Player P>
      int computeValWithMove(const State& state,Move move) const
      {
	typedef typename State::effect_state_t effect_state_t;
	return computeDiffAfterMove<effect_state_t,P>(state,move) + getVal();
      }
      template<class State>
      int computeValWithMove(Player P, const State& state,Move move) const
      {
	if (P == BLACK)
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
	  + getVal();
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
	return computeDiffAfterTakeBackMulti<effect_state_t,P>(state) + getVal();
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


      void addVal(int d) { val+=d; }
      // 駒の増減はなし
      // しかし，promote時は変化
      void doSimpleMove(const SimpleState& state,Position from, Position /*to*/, 
			int promoteMask)
      {
	const Piece p0=state.getPieceOnBoard(from);
	const Piece newPiece=p0.promoteWithMask(promoteMask);
	addVal(Ptype_Eval_Table.getVal(newPiece.ptypeO())-Ptype_Eval_Table.getVal(p0.ptypeO()));
      }
      void doDropMove(const SimpleState&, Position, Ptype)
      {
      }
      void doCaptureMove(const SimpleState& state,Position from, Position /*to*/, 
			 Piece target, int promoteMask)
      {
	const Piece p0=state.getPieceOnBoard(from);
	const Piece newPiece=p0.promoteWithMask(promoteMask);
	const PtypeO capturePtypeO=target.ptypeO();
	addVal(Ptype_Eval_Table.getVal(newPiece.ptypeO())-
	       Ptype_Eval_Table.getVal(p0.ptypeO())+
	       Ptype_Eval_Table.getVal(captured(capturePtypeO))-
	       Ptype_Eval_Table.getVal(capturePtypeO));
      }

      /**
       * QuiescenceSearch の枝刈で使用
       */
      static int getCaptureVal(PtypeO ptypeO)
      {
	return Ptype_Eval_Table.getCaptureVal(ptypeO);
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
