/* pieceEval.h
 */
#ifndef _PIECEEVAL_H
#define _PIECEEVAL_H

#include "osl/piece.h"
#include "osl/ptype.h"
#include "osl/move.h"
#include "osl/evalTraits.h"
#include "osl/loki.h"
#include "osl/carray.h"
#include <cassert>

// see also pieceEval.tcc
namespace osl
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
  
  class PtypeEvalTable{
  private:
#if 0
    int ptypeO2Val[PTYPEO_SIZE];
    int promoteVal[PTYPEO_SIZE];
    int captureVal[PTYPEO_SIZE];
    int delta[2];
#else
    CArray<int, PTYPEO_SIZE> ptypeO2Val;
    CArray<int, PTYPEO_SIZE> promoteVal;
    CArray<int, PTYPEO_SIZE> captureVal;
    CArray<int, 2> delta;
#endif
  public:
    PtypeEvalTable();
    ~PtypeEvalTable();
    void init();
    /**
     * 先手から見たptypeOの駒の価値
     */
    int getVal(PtypeO ptypeO) const{
      assert(isValid(ptypeO));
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
      assert(isValid(ptypeO));
      return captureVal[ptypeO-PTYPEO_MIN];
    }
  };
  extern const PtypeEvalTable ptypeEvalTable;

  /**
   * 駒の価値ベースの評価関数
   * 必ず偶数
   * 先手有利 +, 後手有利 -
   * 歩100点
   */
  class PieceEval{
    int val;
  public:
    template<class State>
    PieceEval(State const& state);
    int getVal() const{ assert(isEvalValueConsistent(val)); return val; }
    template <class State>
    int diffWithMove(const State&, Move move) const{
      PtypeO capturePtypeO=newPtypeO(alt(getPlayer(move)),
				     getCapturePtype(move));
      int retVal=ptypeEvalTable.getCaptureVal(capturePtypeO);
      if(isPromote(move)){
	retVal+=ptypeEvalTable.getPromoteVal(getPtypeO(move));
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
     * SOMA
     * - 基本は価値の小さい順に調べる
     * - 順番に関して，PROMOTE の有無は考えていない
     * - 駒が味方の駒を飛び越える手も考える
     */
    template<class State,Player P>
    int computeValWithMove(State& state,Move move) const;

    /** 実現確率探索用 */
    template<class State,Player P>
    int computeDiffAfterMoveForRP(State& state,Move move) const
    {
      return computeValWithMove<State,P>(state,move) - getVal();
    }

    void addVal(int d) { val+=d; }
    // 駒の増減はなし
    // しかし，promote時は有効
    template<class State> 
    void doSimpleMove(State const& state,Position from, Position to, int promoteMask){
      Piece p0=state.getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      addVal(ptypeEvalTable.getVal(getPtypeO(newPiece))-ptypeEvalTable.getVal(getPtypeO(p0)));
    }
    template<class State> 
    void undoSimpleMove(State const& state,Position from, Position to, int promoteMask){
      Piece p0=state.getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      addVal(ptypeEvalTable.getVal(getPtypeO(oldPiece))-ptypeEvalTable.getVal(getPtypeO(p0)));
    }
    template<class State> 
    void doDropMove(State const& state,Position to,Ptype ptype){
    }
    template<class State> 
    void undoDropMove(State const& state,Position to,Ptype ptype){
    }
    template<class State> 
    void doCaptureMove(State const& state,Position from, Position to, Piece p1,int promoteMask){
      Piece p0=state.getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      PtypeO capturePtypeO=getPtypeO(p1);
      addVal(ptypeEvalTable.getVal(getPtypeO(newPiece))-
	     ptypeEvalTable.getVal(getPtypeO(p0))+
	     ptypeEvalTable.getVal(captured(capturePtypeO))-
	     ptypeEvalTable.getVal(capturePtypeO));
    }
    template<class State> 
    void undoCaptureMove(State const& state,Position from, Position to, Ptype capturePtype,int promoteMask){
      Piece p0=state.getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      PtypeO capturePtypeO=newPtypeO(alt(state.getTurn()),capturePtype);
      addVal(ptypeEvalTable.getVal(getPtypeO(oldPiece))-
	     ptypeEvalTable.getVal(getPtypeO(p0))+
	     ptypeEvalTable.getVal(capturePtypeO)-
	     ptypeEvalTable.getVal(captured(capturePtypeO)));
    }
  };

} // namespace osl

#endif /* _PIECEEVAL_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
