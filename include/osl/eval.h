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
  extern PtypeEvalTable ptypeEvalTable;

  // 駒の価値ベースの評価関数
  // 必ず偶数
  // 先手有利 +, 後手有利 -
  // 歩100点
  class PieceEval{
    int val;
  public:
    PieceEval(BitSimpleState const& state);
    int getVal() const{ return val; }
    void addVal(int d) { val+=d; }
    // 駒の増減はなし
    // しかし，promote時は有効
  };
  
  template<class State>
  int capEval(State const& state,Move move){
    // 
    return 0;
  }

  // ゲームの進行度

  template<Ptype T>
  struct PtypeProgressTraits;
  // 歩
  template<>
  struct PtypeProgressTraits<PAWN>{
    static const int val=2;
  };
  template<>
  struct PtypeProgressTraits<PPAWN>{
    static const int val=2;
  };
  //
  template<>
  struct PtypeProgressTraits<LANCE>{
    static const int val=5;
  };
  template<>
  struct PtypeProgressTraits<PLANCE>{
    static const int val=5;
  };
  //
  template<>
  struct PtypeProgressTraits<KNIGHT>{
    static const int val=5;
  };
  template<>
  struct PtypeProgressTraits<PKNIGHT>{
    static const int val=5;
  };
  //
  template<>
  struct PtypeProgressTraits<SILVER>{
    static const int val=7;
  };
  template<>
  struct PtypeProgressTraits<PSILVER>{
    static const int val=7;
  };
  //
  template<>
  struct PtypeProgressTraits<GOLD>{
    static const int val=8;
  };
  //
  template<>
  struct PtypeProgressTraits<BISHOP>{
    static const int val=7;
  };
  template<>
  struct PtypeProgressTraits<PBISHOP>{
    static const int val=7;
  };
  //
  template<>
  struct PtypeProgressTraits<RUKE>{
    static const int val=10;
  };
  template<>
  struct PtypeProgressTraits<PRUKE>{
    static const int val=10;
  };
  //
  template<>
  struct PtypeProgressTraits<KING>{
    static const int val=15;
  };
  //
  class PtypeProgressTable{
  private:
    int ptype2Val[PTYPE_SIZE];
    int pos2Val[PTYPEO_SIZE][POSITION_SIZE];
    static const int yVals[];
  public:
    PtypeProgressTable(){
      ptype2Val[PAWN]=PtypeProgressTraits<PAWN>::val;
      ptype2Val[PPAWN]=PtypeProgressTraits<PPAWN>::val;
      ptype2Val[LANCE]=PtypeProgressTraits<LANCE>::val;
      ptype2Val[PLANCE]=PtypeProgressTraits<PLANCE>::val;
      ptype2Val[KNIGHT]=PtypeProgressTraits<KNIGHT>::val;
      ptype2Val[PKNIGHT]=PtypeProgressTraits<PKNIGHT>::val;
      ptype2Val[SILVER]=PtypeProgressTraits<SILVER>::val;
      ptype2Val[PSILVER]=PtypeProgressTraits<PSILVER>::val;
      ptype2Val[GOLD]=PtypeProgressTraits<GOLD>::val;
      ptype2Val[KING]=PtypeProgressTraits<KING>::val;
      ptype2Val[BISHOP]=PtypeProgressTraits<BISHOP>::val;
      ptype2Val[PBISHOP]=PtypeProgressTraits<PBISHOP>::val;
      ptype2Val[RUKE]=PtypeProgressTraits<RUKE>::val;
      ptype2Val[PRUKE]=PtypeProgressTraits<PRUKE>::val;
      for(int i=PTYPE_MIN;i<=PTYPE_MAX;i++){
	Ptype ptype=static_cast<Ptype>(i);
	for(int y=1;y<10;y++){
	  for(int x=1;x<10;x++){
	    pos2Val[newPtypeO(BLACK,ptype)-PTYPEO_MIN][newPosition(x,y)]=
	      ptype2Val[i]*yVals[y];
	    pos2Val[newPtypeO(WHITE,ptype)-PTYPEO_MIN][newPosition(x,10-y)]=
	      ptype2Val[i]*yVals[y];
	  }
	}
      }
    }
    int getVal(PtypeO ptypeo,Position pos) const{
      return pos2Val[ptypeo-PTYPEO_MIN][pos];
    }
  };
  extern PtypeProgressTable ptypeProgressTable;

  class Progress{
    int val;
  public:
    Progress(BitSimpleState const& state);
    int getVal() const{ return val; }
    void addVal(int d) { val+=d; }
  };

  // 
  template<class State,class EvalT>
  class EvalState : public State{
  private:
    EvalT ev;
  public:
    explicit EvalState(State const& state) :State(state),ev(state){
    }
    void doSimpleMove(Position from, Position to, int promoteMask);
    void undoSimpleMove(Position from, Position to, int promoteMask);
    void doPutMove(Position to,Ptype ptype);
    void undoPutMove(Position to,Ptype ptype);
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask);
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask);
  };
  // 
  template<class State>
  class EvalState<State,PieceEval> : public State{
  private:
    PieceEval ev;
  public:
    explicit EvalState(State const& state) :State(state),ev(state){
    }
    void doSimpleMove(Position from, Position to, int promoteMask){
      Piece p0=getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      ev.addVal(ptypeEvalTable.getVal(getPtypeO(newPiece))-ptypeEvalTable.getVal(getPtypeO(p0)));
      State::doSimpleMove(from,to,promoteMask);
    }
    void undoSimpleMove(Position from, Position to, int promoteMask){
      Piece p0=getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      ev.addVal(ptypeEvalTable.getVal(getPtypeO(oldPiece))-ptypeEvalTable.getVal(getPtypeO(p0)));
      State::undoSimpleMove(from,to,promoteMask);
    }
    void doPutMove(Position to,Ptype ptype){
      State::doPutMove(to,ptype);
    }
    void undoPutMove(Position to,Ptype ptype){
      State::undoPutMove(to,ptype);
    }
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      Piece p0=getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      PtypeO capturePtypeO=getPtypeO(p1);
      ev.addVal(ptypeEvalTable.getVal(getPtypeO(newPiece))-
		ptypeEvalTable.getVal(getPtypeO(p0))+
		ptypeEvalTable.getVal(captured(capturePtypeO))-
		ptypeEvalTable.getVal(capturePtypeO));
      State::doCaptureMove(from,to,p1,promoteMask);
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      Piece p0=getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      PtypeO capturePtypeO=newPtypeO(alt(getTurn()),capturePtype);
      ev.addVal(ptypeEvalTable.getVal(getPtypeO(oldPiece))-
		ptypeEvalTable.getVal(getPtypeO(p0))+
		ptypeEvalTable.getVal(capturePtypeO)-
		ptypeEvalTable.getVal(captured(capturePtypeO)));
      State::undoCaptureMove(from,to,capturePtype,promoteMask);
    }
    void doMove(Move move){
      Position from=getFrom(move);
      Position to=getTo(move);
      if(from==OFFBOARD){
	doPutMove(to,getPtype(move));
      }
      else{
	Piece p1=getPieceAt(to);
	if(p1 != PIECE_EMPTY){
	  doCaptureMove(from,to,p1,getPromoteMask(move));
	}
	else{
	  doSimpleMove(from,to,getPromoteMask(move));
	}
      }
      setTurn(alt(getTurn()));
    }
    void undoMove(Move move){
      setTurn(alt(getTurn()));
      Position from=getFrom(move);
      Position to=getTo(move);
      if(from==OFFBOARD){
	undoPutMove(to,getPtype(move));
      }
      else{
	Ptype capturePtype=getCapturePtype(move);
	if(capturePtype!=PTYPE_EMPTY){
	  undoCaptureMove(from,to,capturePtype,getPromoteMask(move));
	}
	else{
	  undoSimpleMove(from,to,getPromoteMask(move));
	}
      }
    }
    bool isConsistent(bool showError=true) const{
      if(!State::isConsistent(showError)) return false;
      if(ev.getVal() != PieceEval(*this).getVal()){
	if(showError) std::cout << "eval missmatch " << ev.getVal() <<
			" != " << PieceEval(*this).getVal() << std::endl <<
			*this << std::endl;
	return false;
      }
      return true;
    }
    int getVal() const{
      return ev.getVal();
    }
  };
  
}
#endif // _EVAL_H
