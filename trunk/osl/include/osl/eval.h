#ifndef _EVAL_H
#define _EVAL_H
#include <osl/player.h>
#include <osl/ptype.h>
#include <osl/state.h>
#include <osl/effect.h>
#include <osl/hash.h>
namespace osl{
  template<Player P>
  struct EvalTraits;

  template<>
  struct EvalTraits<BLACK>{
    static const int delta=1;
  };

  template<>
  struct EvalTraits<WHITE>{
    static const int delta=-1;
  };

  template<Player P>
  static inline bool betterThan(int v1,int v2);

  template<>
  static inline bool betterThan<BLACK>(int v1,int v2){
    return v1>v2;
  }

  template<>
  static inline bool betterThan<WHITE>(int v1,int v2){
    return v1<v2;
  }

  template<Player P>
  static inline int betterBy(int v1,int v2);
    
  template<>
  static inline int betterBy<BLACK>(int v1,int v2){
    return std::max(v1,v2);
  }

  template<>
  static inline int betterBy<WHITE>(int v1,int v2){
    return std::min(v1,v2);
  }
  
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
    int ptypeO2Val[PTYPEO_SIZE];
    int delta[2];
  public:
    PtypeEvalTable(){ init();}
    void init(){
      delta[playerToIndex(BLACK)]=EvalTraits<BLACK>::delta;
      delta[playerToIndex(WHITE)]=EvalTraits<WHITE>::delta;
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
      ptypeO2Val[ROOK-PTYPEO_MIN]=PtypeEvalTraits<ROOK>::val;
      ptypeO2Val[PROOK-PTYPEO_MIN]=PtypeEvalTraits<PROOK>::val;
      for(int i=PTYPE_MIN;i<=PTYPE_MAX;i++){
	Ptype ptype=static_cast<Ptype>(i);
	ptypeO2Val[newPtypeO(WHITE,ptype)-PTYPEO_MIN]=
	  -ptypeO2Val[newPtypeO(BLACK,ptype)-PTYPEO_MIN];
      }
    }
    int getVal(PtypeO ptypeo) const{
      return ptypeO2Val[ptypeo-PTYPEO_MIN];
    }
    int getDelta(Player player) const{
      return delta[playerToIndex(player)];
    }
  };
  extern const PtypeEvalTable ptypeEvalTable;

  template<class State>
  class
  SortedPieces{
    Piece pieces[40];
    size_t index;
  public:
    typedef Piece* iterator;
    typedef const Piece* const_iterator;

    SortedPieces():index(0){}

    void doAction(State& state,Piece p,Position pos){
      add(p);
    }
    
    void add(Piece piece){
      pieces[index++]=piece;
      assert(index<=40);
    }
    size_t size() const{
      return index;
    }
    
    Piece &operator[](size_t index){
      return pieces[index];
    }

    Piece* begin(){
      return &pieces[0];
    }

    Piece* end(){
      return &pieces[index];
    }
  };

  // 駒の価値ベースの評価関数
  // 必ず偶数
  // 先手有利 +, 後手有利 -
  // 歩100点
  class PieceEval{
    int val;
  public:
   template<class State>
   PieceEval(State const& state){
      int ret=0;
      for(int num=0;num<PIECE_SIZE;num++){
	if(state.getOffBoardMask(playerToIndex(BLACK)).isSet(num)){
	  ret+=ptypeEvalTable.getVal(newPtypeO(BLACK,numTable.getPtype(num)));
	}
	else if(state.getOffBoardMask(playerToIndex(WHITE)).isSet(num)){
	  ret+=ptypeEvalTable.getVal(newPtypeO(WHITE,numTable.getPtype(num)));
	}
	else{
	  assert(state.isOnBoardNum(num));
	  Piece p=state.getPieceOf(num);
	  ret+=ptypeEvalTable.getVal(getPtypeO(p));
	}
      }
      val=ret;
    }
    int getVal() const{ return val; }
    int diffWithMove(Move move) const{
      int retVal=0;
      PtypeO capturePtypeO=newPtypeO(alt(getPlayer(move)),
				     getCapturePtype(move));
      if(capturePtypeO!=PTYPEO_EMPTY){
	retVal+=ptypeEvalTable.getVal(captured(capturePtypeO))-
	  ptypeEvalTable.getVal(capturePtypeO);
      }
      if(isPromote(move)){
	PtypeO promotedPtypeO=getPtypeO(move);
	PtypeO basicPtypeO=unpromote(promotedPtypeO);
	retVal+=ptypeEvalTable.getVal(promotedPtypeO)-
	  ptypeEvalTable.getVal(basicPtypeO);
      }
      return retVal;
    }
    //基本は価値の小さい順に調べる
    // 順番に関して，PROMOTE の有無は考えていない
    // 駒が味方の駒を飛び越える手も考える
    template<class State,Player P>
    int getValWithMove(State& state,Move move) const{
      Position to=getTo(move);
      if(!state.hasEffectBy(alt(P),to)){
	return getVal()+diffWithMove(move);
      }
      state.doMove(move);
      SortedPieces<State> myPieces,opponentPieces;
      state.template forSortedEffect<State,P,SortedPieces<State> >(to, myPieces);
      state.template forSortedEffect<State,PlayerTraits<P>::opponent,SortedPieces<State> >(to, opponentPieces);
      int vals[40];
      PtypeO ptypeO=getPtypeO(move);
      int val=getVal();
      size_t i;
      for(i=0;i<opponentPieces.size();i++){
	vals[i*2]=val;
	// opponentMove
	val+=ptypeEvalTable.getVal(captured(ptypeO))-
	  ptypeEvalTable.getVal(ptypeO);
	Piece oppPiece=opponentPieces[i];
	ptypeO=getPtypeO(oppPiece);
	if(canPromote(ptypeO) &&
	   (canPromotePosition<PlayerTraits<P>::opponent>(to) ||
	    canPromotePosition<PlayerTraits<P>::opponent>(getPosition(oppPiece)))){
	  val+=ptypeEvalTable.getVal(promote(ptypeO))-
	    ptypeEvalTable.getVal(ptypeO);
	  ptypeO=promote(ptypeO);
	}
	vals[i*2+1]=val;
	// myMove
	if(i>=myPieces.size()){
	  break;
	}
	val+=ptypeEvalTable.getVal(captured(ptypeO))-
	  ptypeEvalTable.getVal(ptypeO);
	Piece myPiece=myPieces[i];
	ptypeO=getPtypeO(myPiece);
	if(canPromote(ptypeO) &&
	   (canPromotePosition<P>(to) ||
	    canPromotePosition<P>(getPosition(myPiece)))){
	  val+=ptypeEvalTable.getVal(promote(ptypeO))-
	    ptypeEvalTable.getVal(ptypeO);
	  ptypeO=promote(ptypeO);
	}
      }
      for(int j=i-1;j>=0;j--){
	//
	val=betterBy<P>(val,vals[j*2+1]);
	val=betterBy<PlayerTraits<P>::opponent>(val,vals[j*2]);
      }
      state.undoMove(move);
      return val;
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
    void doPutMove(State const& state,Position to,Ptype ptype){
    }
      template<class State> 
    void undoPutMove(State const& state,Position to,Ptype ptype){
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
  struct PtypeProgressTraits<ROOK>{
    static const int val=10;
  };
  template<>
  struct PtypeProgressTraits<PROOK>{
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
      ptype2Val[ROOK]=PtypeProgressTraits<ROOK>::val;
      ptype2Val[PROOK]=PtypeProgressTraits<PROOK>::val;
      for(int i=PTYPE_MIN;i<=PTYPE_MAX;i++){
	Ptype ptype=static_cast<Ptype>(i);
	for(int y=1;y<10;y++){
	  for(int x=9;x>0;x--){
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
  extern const PtypeProgressTable ptypeProgressTable;

  class Progress{
    int val;
  public:
    Progress(BitSimpleState const& state);
    int getVal() const{ return val; }
    void addVal(int d) { val+=d; }
  };

  // 
  template<typename State,typename EvalT>
  class EvalState : public State{
  private:
    EvalT ev;
  public:
    explicit EvalState(State const& state) :State(state),ev(state){
    }
    virtual ~EvalState(){}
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
    bool isConsistent(bool showError=true) const{
      if(!State::isConsistent(showError)) return false;
      if(ev.getVal() != EvalT(*this).getVal()){
	if(showError) std::cout << "eval missmatch " << ev.getVal() <<
			" != " << EvalT(*this).getVal() << std::endl <<
			*this << std::endl;
	return false;
      }
      return true;
    }
    int getVal() const{
      return ev.getVal();
    }
    template<Player P>
    int getValWithMove(Move move) {
      return ev.template getValWithMove<EvalState<State,EvalT>,P>(*this,move);
    }
  };
  typedef EvalState<SimpleHashState,PieceEval > SimpleEvalState;
}
#endif // _EVAL_H
