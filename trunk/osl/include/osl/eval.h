#ifndef _EVAL_H
#define _EVAL_H
#include <osl/ptype.h>
#include <osl/state.h>
namespace osl{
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
  struct PtypeEvalTraits<RUKE>{
    static const int val=950;
  };

  template<>
  struct PtypeEvalTraits<PRUKE>{
    static const int val=1300;
  };

  template<>
  struct PtypeEvalTraits<KING>{
    static const int val=10000;
  };
  
  class PtypeEvalTable{
  private:
    int ptypeO2Val[PTYPEO_SIZE];
  public:
    PtypeEvalTable(){
      ptypeO2Val[PAWN-PTYPEO_MIN]=PtypeEvalTraits<PAWN>::val;
      ptypeO2Val[PPAWN-PTYPEO_MIN]=PtypeEvalTraits<PPAWN>::val;
      ptypeO2Val[LANCE-PTYPEO_MIN]=PtypeEvalTraits<LANCE>::val;
      ptypeO2Val[PLANCE-PTYPEO_MIN]=PtypeEvalTraits<PLANCE>::val;
      ptypeO2Val[KNIGHT-PTYPEO_MIN]=PtypeEvalTraits<KNIGHT>::val;
      ptypeO2Val[PKNIGHT-PTYPEO_MIN]=PtypeEvalTraits<PKNIGHT>::val;
      ptypeO2Val[SILVER-PTYPEO_MIN]=PtypeEvalTraits<SILVER>::val;
      ptypeO2Val[PSILVER-PTYPEO_MIN]=PtypeEvalTraits<PSILVER>::val;
      ptypeO2Val[GOLD-PTYPEO_MIN]=PtypeEvalTraits<GOLD>::val;
      ptypeO2Val[KING-PTYPEO_MIN]=PtypeEvalTraits<KING>::val;
      ptypeO2Val[BISHOP-PTYPEO_MIN]=PtypeEvalTraits<BISHOP>::val;
      ptypeO2Val[PBISHOP-PTYPEO_MIN]=PtypeEvalTraits<PBISHOP>::val;
      ptypeO2Val[RUKE-PTYPEO_MIN]=PtypeEvalTraits<RUKE>::val;
      ptypeO2Val[PRUKE-PTYPEO_MIN]=PtypeEvalTraits<PRUKE>::val;
      for(int i=PTYPE_MIN;i<=PTYPE_MAX;i++){
	Ptype ptype=static_cast<Ptype>(i);
	ptypeO2Val[newPtypeO(WHITE,ptype)-PTYPEO_MIN]=
	  -ptypeO2Val[newPtypeO(BLACK,ptype)-PTYPEO_MIN];
      }
    }
    int getVal(PtypeO ptypeo) const{
      return ptypeO2Val[ptypeo-PTYPEO_MIN];
    }
  };


  // 駒の価値ベースの評価関数
  // 必ず偶数
  // 先手有利 +, 後手有利 -
  // 歩100点
  class PieceEval{
    int val;
  public:
    PieceEval(BitSimpleState const& state);
    int getVal() const{ return val; }
    // 駒の増減はなし
    // しかし，promote時は有効
    void doSimpleMove(Position from,Position to,int promoteMask){
    }
    void undoSimpleMove(Position from,Position to,int promoteMask){
    }
    void doPutMove(Position to,Ptype ptype){}
    void undoPutMove(Position to,Ptype ptype){}
    void doCaptureMove(Position from, Position to,Piece p1,int promoteMask){
    }
    void undoCaptureMove(Position from, Position to,Ptype capturePtype,int promoteMask){
    }

  };

  // ゲームの進行度

  class Progress{
    int progress(BitSimpleState const& state);
  };

  // 
  template<class State,class EvalT>
  class EvalState : public State{
  private:
    EvalT ev;
  public:
    explicit EvalState(State const& state) :State(state),ev(state){
    }
    void doSimpleMove(Position from, Position to, int promoteMask){
      State::doSimpleMove(from,to,promoteMask);
      ev.doSimpleMove(from,to,promoteMask);
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      State::undoSimpleMove(from,to,promoteMask);
      ev.undoSimpleMove(from,to,promoteMask);
    }
    void doPutMove(Position to,Ptype ptype){
      State::doPutMove(to,ptype);
      ev.doPutMove(to,ptype);
    }
    void undoPutMove(Position to,Ptype ptype){
      State::undoPutMove(to,ptype);
      ev.undoPutMove(to,ptype);
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      State::doCaptureMove(from,to,p1,promoteMask);
      ev.doCaptureMove(from,to,p1,promoteMask);
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      State::undoCaptureMove(from,to,capturePtype,promoteMask);
      ev.undoCaptureMove(from,to,capturePtype,promoteMask);
    }
  };
}
#endif // _EVAL_H
