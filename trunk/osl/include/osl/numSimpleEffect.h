#ifndef _NUM_SIMPLE_EFFECT_H
#define _NUM_SIMPLE_EFFECT_H
#include "osl/effect.h"
#include "osl/effectPass.h"
#include "osl/numBitmapEffect.h"
#include "osl/alwaysMoveAction.h"
#include <iostream>
#include <boost/static_assert.hpp>
namespace osl {
  template<class State>
  class NumSimpleEffectTable;
  template<class State>
  bool operator==(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2);
  /**
   * 0-31 : 0-31の直接効き
   * 32-39 : 32-39の短い効き，および32-39の短い間接効き
   * 40-47 : 32-39の長い効き，および32-39の長い間接効き
   */
  template<class State>
  class NumSimpleEffectTable{
  protected:
    NumBitmapEffect effects[POSITION_SIZE];
  public:
    template<Player P,Ptype T,Direction Dir>
    inline void xorEffectShort(Position pos,int num){
      if((PtypeTraits<T>::moveMask & DirectionTraits<Dir>::mask)!=0){
	// setNum0を使いたいが
	effects[pos+DirectionPlayerTraits<Dir,P>::offset].xorNum(num);
      }
    }
    // このDirectionは黒にとってのdirection
    template<Player P,Ptype T,Direction Dir>
    inline void xorEffectLong(const State& state,Position pos,int num){
      if((PtypeTraits<T>::moveMask & DirectionTraits<DirectionPlayerTraits<Dir,P>::directionByBlack>::mask)!=0){

	Offset offset=DirectionPlayerTraits<Dir,BLACK>::offset;
	assert(offset!=0);

	for(;;){
	  pos=pos+offset;
	  effects[pos].xorNum1(num+8);
	  if(!isEmpty(state.getPieceAt(pos))) break;
	}
      }
    }
    template<Player P,Ptype T>
    void xorEffectBy(const State& state,Position pos,int num);
    void xorEffect(const State& state,PtypeO ptypeo,Position pos,int num);
    void xorEffect(const State& state,Piece p){
      xorEffect(state,getPtypeO(p),getPosition(p),getNum(p));
    }
    void init(const State& state);
    NumSimpleEffectTable(const State& state){
      init(state);
    }
    NumBitmapEffect getEffect(Position pos) const{
      return effects[static_cast<int>(pos)];
    }
    void xorBlockAt(const State& state,Position pos,PtypeO ptypeo);
    friend bool operator== <>(const NumSimpleEffectTable& et1,const NumSimpleEffectTable& et2);
  };

  template<class State>
  void NumSimpleEffectTable<State>::xorBlockAt(const State& state,Position pos,PtypeO ptypeo){
    //EffectPass effectPass=ptypeOToEffectPass.getEffectPass(ptypeo);
    unsigned int mask1=(effects[pos].getMask(1))>>8;
    while(mask1!=0){
      int num32=bsf(mask1);
      int mask3= 1<<num32;
      int num=num32+32;
      mask1&= ~mask3;
      Piece p1=state.getPieceOf(num);
      //	Player pl1=getOwner(p1);
      assert(getPtype(p1)!=PPAWN);
      Position pos1=getPosition(p1);
      Direction dir0=directionTable.getDirection(pos-pos1);
      Offset offset0=DirectionTable::getOffset(dir0);
      assert(offset0!=0);
      int mask4Long=(1<<(num32+8));
      Position pos2=pos+offset0;
      effects[pos2].xorMask(1,mask4Long);
      for(;;){
	if(!isEmpty(state.getPieceAt(pos2))) break;
	pos2+=offset0;
	effects[pos2].xorMask(1,mask4Long);
      }
    }
  }
  template<class State>
  void NumSimpleEffectTable<State>::xorEffect(const State& state,PtypeO ptypeo,Position pos,int num){
    switch(ptypeo){
    case NEW_PTYPEO(WHITE,PAWN): xorEffectBy<WHITE,PAWN>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,LANCE): xorEffectBy<WHITE,LANCE>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,KNIGHT): xorEffectBy<WHITE,KNIGHT>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,SILVER): xorEffectBy<WHITE,SILVER>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,PPAWN):
    case NEW_PTYPEO(WHITE,PLANCE):
    case NEW_PTYPEO(WHITE,PKNIGHT):
    case NEW_PTYPEO(WHITE,PSILVER):
    case NEW_PTYPEO(WHITE,GOLD): xorEffectBy<WHITE,GOLD>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,BISHOP): xorEffectBy<WHITE,BISHOP>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,PBISHOP): xorEffectBy<WHITE,PBISHOP>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,ROOK): xorEffectBy<WHITE,ROOK>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,PROOK): xorEffectBy<WHITE,PROOK>(state,pos,num); break;
    case NEW_PTYPEO(WHITE,KING): xorEffectBy<WHITE,KING>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,PAWN): xorEffectBy<BLACK,PAWN>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,LANCE): xorEffectBy<BLACK,LANCE>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,KNIGHT): xorEffectBy<BLACK,KNIGHT>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,SILVER): xorEffectBy<BLACK,SILVER>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,PPAWN):
    case NEW_PTYPEO(BLACK,PLANCE):
    case NEW_PTYPEO(BLACK,PKNIGHT):
    case NEW_PTYPEO(BLACK,PSILVER):
    case NEW_PTYPEO(BLACK,GOLD): xorEffectBy<BLACK,GOLD>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,BISHOP): xorEffectBy<BLACK,BISHOP>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,PBISHOP): xorEffectBy<BLACK,PBISHOP>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,ROOK): xorEffectBy<BLACK,ROOK>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,PROOK): xorEffectBy<BLACK,PROOK>(state,pos,num); break;
    case NEW_PTYPEO(BLACK,KING): xorEffectBy<BLACK,KING>(state,pos,num); break;
    default: assert(0);
    }
    return;
  }
  template<class State>
  template<Player P,Ptype T>
  void NumSimpleEffectTable<State>::xorEffectBy(const State& state,Position pos,int num){
    xorEffectShort<P,T,UL>(pos,num);
    xorEffectShort<P,T,U>(pos,num);
    xorEffectShort<P,T,UR>(pos,num);
    xorEffectShort<P,T,L>(pos,num);
    xorEffectShort<P,T,R>(pos,num);
    xorEffectShort<P,T,DL>(pos,num);
    xorEffectShort<P,T,D>(pos,num);
    xorEffectShort<P,T,DR>(pos,num);
    xorEffectShort<P,T,UUL>(pos,num);
    xorEffectShort<P,T,UUR>(pos,num);
    xorEffectLong<P,T,LONG_UL>(state,pos,num);
    xorEffectLong<P,T,LONG_U>(state,pos,num);
    xorEffectLong<P,T,LONG_UR>(state,pos,num);
    xorEffectLong<P,T,LONG_L>(state,pos,num);
    xorEffectLong<P,T,LONG_R>(state,pos,num);
    xorEffectLong<P,T,LONG_DL>(state,pos,num);
    xorEffectLong<P,T,LONG_D>(state,pos,num);
    xorEffectLong<P,T,LONG_DR>(state,pos,num);
  }
  template<class State>
  void NumSimpleEffectTable<State>::init(const State& state){
    std::fill(&effects[0],&effects[POSITION_SIZE],NumBitmapEffect());
    for(int num=0;num<40;num++){
      if(state.getOnBoardMask(BLACK).isSet(num)){
	xorEffect(state,state.getPieceOf(num));
      }
      else if(state.getOnBoardMask(WHITE).isSet(num)){
	xorEffect(state,state.getPieceOf(num));
      }
    }
  }
  template<class State>
  bool operator==(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2){
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	if(!(et1.getEffect(pos)==et2.getEffect(pos))) return false;
      }
    return true;
  }
  template<class State>
  inline bool operator!=(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2){
    return !(et1==et2);
  }
  template<class State>
  std::ostream& operator<<(std::ostream& os,const NumSimpleEffectTable<State> & effectTable){
    os << "EffectPass" << std::endl;
    for(int y=1;y<=9;y++){
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	os << static_cast<unsigned int>(effectTable.getEffectPass(pos)) << " ";
      }
      os << std::endl;
    }
    os << "Effect" << std::endl;
    for(int y=1;y<=9;y++){
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	os << effectTable.getEffect(pos) << " ";
      }
      os << std::endl;
    }
    return os;
  }

  template<class State>
  class EffectState<State,NumSimpleEffectTable<State> >;
  template<class State>
  bool operator==(const EffectState<State,NumSimpleEffectTable<State> >& st1, const EffectState<State,NumSimpleEffectTable<State> >& st2);
  
  template<class State>
  class EffectState<State,NumSimpleEffectTable<State> > : public State{
    //    State state;
    NumSimpleEffectTable<State> effects;
    friend bool operator==<>(const EffectState& st1,
			     const EffectState& st2);
  public:
    typedef typename State::TrailPtr TrailPtr;
    TrailPtr getPtr() const{return getPtr();}
    void unwind(TrailPtr ptr){ unwind(ptr); }

    explicit EffectState(const State& st);
#if 1
    NumBitmapEffect getEffect(Position pos) const{
      return effects.getEffect(pos);
    }
#endif
    //
    // move methods
    template <class T,class F>
    T doUndoSimpleMove(F func,Position from, Position to, int promoteMask);
    template <class T,class F>
    T doUndoPutMove(F func,Position to, Ptype ptype);
    template <class T,class F>
    T doUndoCaptureMove(F func,Position from, Position to, Piece p1,int promoteMask);
    template<class T,class F>
    T doUndoMove(F func,Move move);
    // effect
    bool isConsistent(bool showError) const;
    // 
    void doSimpleMove(Position from, Position to, int promoteMask){
      Piece p=getPieceAt(from);
      Piece newPiece=promoteWithMask(p,promoteMask);
      newPiece+=(to-from);
      int num=getNum(p);
      PtypeO ptypeO=getPtypeO(p);
      PtypeO newPtypeO=getPtypeO(newPiece);
      // 自分自身の効きを外す
      setPieceOf(num,newPiece);
      effects.xorEffect(*this,ptypeO,from,num);
      // 自分自身がブロックしていたpromoteの延長
      // あるいは自分自身のブロック
      setBoard(to,newPiece);
      effects.xorBlockAt(*this,to,newPtypeO);
      setBoard(from,PIECE_EMPTY);
      effects.xorBlockAt(*this,from,ptypeO);
      // 
      effects.xorEffect(*this,newPtypeO,to,num);
      if(promoteMask!=0 && num < PtypeTraits<PAWN>::indexLimit)
	clearPawn(getTurn(),from);
    }
    
    void undoSimpleMove(Position from, Position to, int promoteMask){
      Piece p0=getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      oldPiece+=(from-to);
      int num=getNum(p0);
      PtypeO ptypeO=getPtypeO(p0);
      PtypeO oldPtypeO=getPtypeO(oldPiece);
      // 自分自身の効きを外す
      setPieceOf(num,oldPiece);
      effects.xorEffect(*this,ptypeO,to,num);
      setBoard(from,oldPiece);
      effects.xorBlockAt(*this,from,oldPtypeO);
      setBoard(to,PIECE_EMPTY);
      effects.xorBlockAt(*this,to,ptypeO);
      // 
      effects.xorEffect(*this,oldPtypeO,from,num);
      if(promoteMask!=0 && num<PtypeTraits<PAWN>::indexLimit){
	setPawn(getTurn(),from);
      }
    }
    
    void doPutMove(Position to,Ptype ptype){
      int numIndex=ptypeTable.getIndex(ptype);
      unsigned int ownMochigoma=
	getOffBoardMask(getTurn()).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
      assert(ownMochigoma!=0 || (std::cout << *this << std::endl, 0));
      int numLow=bsf(ownMochigoma);
      int num=numLow|(numIndex<<5);
      Piece p=newPiece(getTurn(),ptype,num,to);
      PtypeO ptypeO=getPtypeO(p);
      setPieceOf(num,p);
      effects.xorEffect(*this,ptypeO,to,num);
      setBoard(to,p);
      effects.xorBlockAt(*this,to,ptypeO);
      getOffBoardMaskRef(getTurn()).xorMask(numIndex,1<<numLow);
      getOnBoardMaskRef(getTurn()).xorMask(numIndex,1<<numLow);
      if(ptype==PAWN)
	setPawn(getTurn(),to);
    }
    
    void undoPutMove(Position to,Ptype ptype){
      Piece p=getPieceAt(to);
      int num=getNum(p);
      PtypeO ptypeO=getPtypeO(p);
      int numIndex=numToIndex(num);
      int numLow=num&31;
      
      getOffBoardMaskRef(getTurn()).xorMask(numIndex,1<<numLow);
      getOnBoardMaskRef(getTurn()).xorMask(numIndex,1<<numLow);
      setBoard(to,PIECE_EMPTY);
      effects.xorEffect(*this,ptypeO,to,num);
      effects.xorBlockAt(*this,to,ptypeO);
      if(ptype==PAWN)
	clearPawn(getTurn(),to);
    }
    /**
     * SimpleStateのdoCaptureMoveを使いたくても，
     * captureのnumが得られないので駄目
     */
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask);
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask);
    void doMove(Move move){ doMoveFun(*this,move);  }
    void undoMove(Move move){ undoMoveFun(*this,move);  }
    /**
     * あるマスにあるDirectionでの長い利きがあるかどうか
     */
    template<Direction Dir,Player P>
    bool hasEffectDir(Position to){
      BOOST_STATIC_ASSERT( (DirectionTraits<Dir>::isLong) );
      const PieceMask& onBoardMask=getOnBoardMask(P);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1&=(PtypeDirectionTraits<LANCE,Dir>::canMove ? 
	      PtypeFuns<LANCE>::indexMask : 0) |
	(PtypeDirectionTraits<BISHOP,Dir>::canMove ? 
	 PtypeFuns<BISHOP>::indexMask : 0) |
	(PtypeDirectionTraits<ROOK,Dir>::canMove ? 
	 PtypeFuns<ROOK>::indexMask : 0);
      // 短い利きを排除
      mask1&=effects.getEffect(to).getMask(1)>>8;
      while(mask1!=0){
	int num32=bsf(mask1);
	mask1&= ~(1<<num32);
	int num=num32+32;
	Position from=getPosition(getPieceOf(num));
	Direction dir=directionTable.getDirection(to-from);
	if(dir==DirectionPlayerTraits<Dir,P>::directionByBlack)
	  return true;
      }
      return false;
    }
    bool hasEffectBy(Player player,Position p){
      const PieceMask& onBoardMask=getOnBoardMask(player);
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(p);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      return (mask0|mask1)!=0;
    }
    template<class ActualState,Player P,Ptype Type,class Action>
    void forEachEffect(Position pos,Action & action){
      unsigned int mask=getEffect(pos).getMask(PtypeFuns<Type>::indexNum);
      if(PtypeFuns<Type>::indexNum==1){
	mask|=mask>>8;
      }
      mask&=PtypeFuns<Type>::indexMask;
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask&=onBoardMask.getMask(PtypeFuns<Type>::indexNum);
      while(mask!=0){
	int num=bsf(mask);
	mask &= ~(1<<num);
	num+=32*PtypeFuns<Type>::indexNum;
	action.template doAction<P,Type>(reinterpret_cast<ActualState&>(*this),getPieceOf(num),pos);
      }
    }
    /** 速度重視ではなく，実装時間重視 */
    template<class ActualState,Player P,class Action>
    void forSortedEffect(Position pos,Action & action);
  };
  template<class State>
  bool operator==(const EffectState<State,NumSimpleEffectTable<State> >& st1,
		  const EffectState<State,NumSimpleEffectTable<State> >& st2){
    //      if(!(s1.effects == s2.effects)) return false;
    // return true;
    assert(st1.isConsistent(false));
    assert(st2.isConsistent(false));
    if(st1.getTurn()!=st2.getTurn()) return false;
#if 0
    if(st1.getPawnMask(0)!=st2.getPawnMask(0)) return false;
    if(st1.getPawnMask(1)!=st2.getPawnMask(1)) return false;
#endif
    for(int y=1;y<=9;y++)
      for(int x=9;x>0;x--){
	Piece p1=st1.getPieceAt(newPosition(x,y));
	Piece p2=st2.getPieceAt(newPosition(x,y));
	if(getPtypeO(p1)!=getPtypeO(p2)) return false;
      }
    return true;
  }
  template<class State>
  inline bool operator!=(const EffectState<State,NumSimpleEffectTable<State> >& s1,
			 const EffectState<State,NumSimpleEffectTable<State> >& s2){
    return !(s1==s2);
  }

  template<class State>
  EffectState<State,NumSimpleEffectTable<State> >::EffectState(const State& st) 
    : State(st),effects(st){
      // super 呼び出し
      // init();
      // 本当はBitSimpleState& なので話が合わない
      //      effects.init(*this);
    }
  template<class State>
  void EffectState<State,NumSimpleEffectTable<State> >::doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
    Ptype capturePtype=getPtype(p1);
    if(capturePtype==PAWN)
      clearPawn(alt(getTurn()),to);
    int num1=getNum(p1);
    int num1Index=numToIndex(num1);
    int num1Mask=numToMask(num1);
    getOnBoardMaskRef(alt(getTurn())).xorMask(num1Index,num1Mask);
    getOffBoardMaskRef(getTurn()).xorMask(num1Index,num1Mask);
    Piece p0=getPieceAt(from);
    Piece newPiece=promoteWithMask(p0,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(p0);
    setPieceOf(num0,newPiece);
      
    PtypeO ptypeO=getPtypeO(p0);
    PtypeO newPtypeO=getPtypeO(newPiece);
    PtypeO capturePtypeO=getPtypeO(p1);
    effects.xorEffect(*this,ptypeO,from,num0);
    setBoard(to,newPiece);
    effects.xorBlockAt(*this,to,capturePtypeO);
    effects.xorBlockAt(*this,to,newPtypeO);
    setBoard(from,PIECE_EMPTY);
    effects.xorBlockAt(*this,from,ptypeO);
    effects.xorEffect(*this,capturePtypeO,to,num1);
    effects.xorEffect(*this,newPtypeO,to,num0);
    if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
      clearPawn(getTurn(),from);
  }
  template<class State>
  void EffectState<State,NumSimpleEffectTable<State> >::undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
    if(capturePtype==PAWN)
      setPawn(alt(getTurn()),to);
    int numIndex=ptypeTable.getIndex(capturePtype);
    unsigned int ownMochigoma=
      getOffBoardMaskRef(getTurn()).getMask(numIndex) & ptypeTable.getMaskLow(capturePtype);
    assert(ownMochigoma!=0);
    int numLow=bsf(ownMochigoma);
    int num1=numLow|(numIndex<<5);
    int numMask=1<<numLow;
    Piece p1=newPiece(alt(getTurn()),capturePtype,num1,to);
    getOffBoardMaskRef(getTurn()).xorMask(numIndex,numMask);
    getOnBoardMaskRef(alt(getTurn())).xorMask(numIndex,numMask);
    Piece p0=getPieceAt(to);
    Piece oldPiece=unpromoteWithMask(p0,promoteMask);
    oldPiece+=(from-to);
    int num0=getNum(p0);
      
    //
    PtypeO ptypeO=getPtypeO(p0);
    PtypeO oldPtypeO=getPtypeO(oldPiece);
    PtypeO capturePtypeO=getPtypeO(p1);
    setPieceOf(num0,oldPiece);
    setPieceOf(num1,p1);
    effects.xorEffect(*this,ptypeO,to,num0);
    effects.xorEffect(*this,capturePtypeO,to,num1);
    setBoard(from,oldPiece);
    effects.xorBlockAt(*this,from,oldPtypeO);
    setBoard(to,p1);
    effects.xorBlockAt(*this,to,ptypeO);
    effects.xorBlockAt(*this,to,capturePtypeO);
    effects.xorEffect(*this,oldPtypeO,from,num0);
    if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
      setPawn(getTurn(),from);
  }
  template<class State>
  template<class ActualState,Player P,class Action>
  void EffectState<State,NumSimpleEffectTable<State> >::forSortedEffect(Position pos,Action & action){
    forEachEffect<ActualState,P,PAWN,Action>(pos,action);
    forEachEffect<ActualState,P,LANCE,Action>(pos,action);
    forEachEffect<ActualState,P,KNIGHT,Action>(pos,action);
    forEachEffect<ActualState,P,SILVER,Action>(pos,action);
    forEachEffect<ActualState,P,GOLD,Action>(pos,action);
    forEachEffect<ActualState,P,BISHOP,Action>(pos,action);
    forEachEffect<ActualState,P,ROOK,Action>(pos,action);
    forEachEffect<ActualState,P,KING,Action>(pos,action);
  }
  template<class State>
  bool EffectState<State,NumSimpleEffectTable<State> >::isConsistent(bool showError) const{
    if(!State::isConsistent(showError)) return false;
    NumSimpleEffectTable<State> effects1(*this);
    if(!(effects1==effects)){
      if(showError){
	std::cout << "Effect error 1" << std::endl;
	std::cout << *this;
	for(int y=1;y<=9;y++)
	  for(int x=9;x>0;x--){
	    Position pos=newPosition(x,y);
	    if(!(effects1.getEffect(pos)==effects.getEffect(pos))){
	      std::cout << pos << ",real=" << effects.getEffect(pos) << ",ideal=" << effects1.getEffect(pos) << std::endl;
	    }
	  }
      }
      return false;
    }
    return true;
  }
  template<class State>
  std::ostream& operator<<(std::ostream& os,const EffectState<State,NumSimpleEffectTable<State> >& state){
    os<< static_cast<State const&>(state);
    for(int y=1;y<=9;y++){
      os << 'P' << y;  
      for(int x=9;x>0;x--){
	Position pos=newPosition(x,y);
	csaShow(os,state.getPieceAt(pos));
	os<<state.getEffect(pos);
      }
      os << std::endl;
    }
    // 持ち駒の表示
    for(int num=0;num<PIECE_SIZE;num++){
      if(state.getOffBoardMask(BLACK).isSet(num)){
	os << "P+00";
	csaShow(os,numTable.getPtype(num));
	os << std::endl;
      }
      else if(state.getOffBoardMask(WHITE).isSet(num)){
	os << "P-00";
	csaShow(os,numTable.getPtype(num));
	os << std::endl;
      }
    }
    return os;
  }
}
#endif // _NUM_SIMPLE_EFFECT_H
