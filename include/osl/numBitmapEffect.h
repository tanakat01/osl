#ifndef _NUM_BITMAP_EFFECT_H
#define _NUM_BITMAP_EFFECT_H

#include "osl/effect.h"
#include "osl/effectPass.h"
#include <iostream>
#include <boost/static_assert.hpp>

namespace osl {
  // 効きをbitmapで表現する方法
  // 1: 効きを駒番号ベース(0-39)のビットマップ NumBitmapEffectTable
  //    + 64 bit 必要
  //    + 駒の種類を必要とする場合は有力? DirBimapEffectTable
  // 2: 効きを方向ベース
  //    + 方向12ビット + 遠効きは駒番号
  //    + 敵と味方の効きを分けると結局は64ビット?
  //    + 12 + 12 + 8 bit で押えることは可能
  // 効きをリストで表現する方法
  // 3: NumListEffectTable
  
  
  class NumBitmapEffect : public PieceMask{
  public:
    NumBitmapEffect(){
      clearAll();
    }
  };
  std::ostream& operator<<(std::ostream& os,const NumBitmapEffect& effectMask);

  /**
   * 0-31 : 0-31の直接効き
   * 32-39 : 32-39の短い効き，および32-39の短い間接効き
   * 40-47 : 32-39の長い効き，および32-39の長い間接効き
   */
  template<class State>
  class NumBitmapEffectTable{
    typedef EffectPass effectType;
  protected:
    EffectPass effectPasses[POSITION_SIZE];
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
    inline void xorEffectLong(Position pos,int num){
      if((PtypeTraits<T>::moveMask & DirectionTraits<DirectionPlayerTraits<Dir,P>::directionByBlack>::mask)!=0){
	int dirMask=1<<((Dir-LONG_UL)+PlayerTraits<P>::index*16);
	Offset offset=DirectionPlayerTraits<Dir,BLACK>::offset;
	assert(offset!=0);
	EffectPass effectPass;
	for(;;){
	  pos=pos+offset;
	  effects[pos].xorNum1(num+8);
	  if(((effectPass=effectPasses[pos])&dirMask)==0)break;
	}
	if((effectPass&(dirMask<<8))!=0)
	  effects[pos+offset].xorNum1(num);
      }
    }
    template<Player P,Ptype T>
    void xorEffectBy(Position pos,int num){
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
      xorEffectLong<P,T,LONG_UL>(pos,num);
      xorEffectLong<P,T,LONG_U>(pos,num);
      xorEffectLong<P,T,LONG_UR>(pos,num);
      xorEffectLong<P,T,LONG_L>(pos,num);
      xorEffectLong<P,T,LONG_R>(pos,num);
      xorEffectLong<P,T,LONG_DL>(pos,num);
      xorEffectLong<P,T,LONG_D>(pos,num);
      xorEffectLong<P,T,LONG_DR>(pos,num);
    }
    void xorEffect(PtypeO ptypeo,Position pos,int num){
      switch(ptypeo){
      case NEW_PTYPEO(WHITE,PAWN): xorEffectBy<WHITE,PAWN>(pos,num); break;
      case NEW_PTYPEO(WHITE,LANCE): xorEffectBy<WHITE,LANCE>(pos,num); break;
      case NEW_PTYPEO(WHITE,KNIGHT): xorEffectBy<WHITE,KNIGHT>(pos,num); break;
      case NEW_PTYPEO(WHITE,SILVER): xorEffectBy<WHITE,SILVER>(pos,num); break;
      case NEW_PTYPEO(WHITE,PPAWN):
      case NEW_PTYPEO(WHITE,PLANCE):
      case NEW_PTYPEO(WHITE,PKNIGHT):
      case NEW_PTYPEO(WHITE,PSILVER):
      case NEW_PTYPEO(WHITE,GOLD): xorEffectBy<WHITE,GOLD>(pos,num); break;
      case NEW_PTYPEO(WHITE,BISHOP): xorEffectBy<WHITE,BISHOP>(pos,num); break;
      case NEW_PTYPEO(WHITE,PBISHOP): xorEffectBy<WHITE,PBISHOP>(pos,num); break;
      case NEW_PTYPEO(WHITE,ROOK): xorEffectBy<WHITE,ROOK>(pos,num); break;
      case NEW_PTYPEO(WHITE,PROOK): xorEffectBy<WHITE,PROOK>(pos,num); break;
      case NEW_PTYPEO(WHITE,KING): xorEffectBy<WHITE,KING>(pos,num); break;
      case NEW_PTYPEO(BLACK,PAWN): xorEffectBy<BLACK,PAWN>(pos,num); break;
      case NEW_PTYPEO(BLACK,LANCE): xorEffectBy<BLACK,LANCE>(pos,num); break;
      case NEW_PTYPEO(BLACK,KNIGHT): xorEffectBy<BLACK,KNIGHT>(pos,num); break;
      case NEW_PTYPEO(BLACK,SILVER): xorEffectBy<BLACK,SILVER>(pos,num); break;
      case NEW_PTYPEO(BLACK,PPAWN):
      case NEW_PTYPEO(BLACK,PLANCE):
      case NEW_PTYPEO(BLACK,PKNIGHT):
      case NEW_PTYPEO(BLACK,PSILVER):
      case NEW_PTYPEO(BLACK,GOLD): xorEffectBy<BLACK,GOLD>(pos,num); break;
      case NEW_PTYPEO(BLACK,BISHOP): xorEffectBy<BLACK,BISHOP>(pos,num); break;
      case NEW_PTYPEO(BLACK,PBISHOP): xorEffectBy<BLACK,PBISHOP>(pos,num); break;
      case NEW_PTYPEO(BLACK,ROOK): xorEffectBy<BLACK,ROOK>(pos,num); break;
      case NEW_PTYPEO(BLACK,PROOK): xorEffectBy<BLACK,PROOK>(pos,num); break;
      case NEW_PTYPEO(BLACK,KING): xorEffectBy<BLACK,KING>(pos,num); break;
      default: assert(0);
      }
      return;
    }
    void xorEffect(Piece p){
      xorEffect(getPtypeO(p),getPosition(p),getNum(p));
    }
    void init(const State& state){
      std::fill(&effectPasses[0],&effectPasses[POSITION_SIZE],static_cast<EffectPass>(0));
      for(Position pos=POSITION_MIN;pos<=POSITION_MAX;++pos){
	Piece p=state.getPieceAt(pos);
	effectPasses[static_cast<int>(pos)]=ptypeOToEffectPass.getEffectPass(getPtypeO(p));
      }
      std::fill(&effects[0],&effects[POSITION_SIZE],NumBitmapEffect());
      for(int num=0;num<40;num++){
	if(state.getOnBoardMask(PlayerTraits<BLACK>::index).isSet(num)){
	  xorEffect(state.getPieceOf(num));
	}
	else if(state.getOnBoardMask(PlayerTraits<WHITE>::index).isSet(num)){
	  xorEffect(state.getPieceOf(num));
	}
      }
    }
    NumBitmapEffectTable(const State& state){
      init(state);
    }
    EffectPass getEffectPass(Position pos) const{
      return effectPasses[static_cast<int>(pos)];
    }
    void setEffectPass(Position pos,EffectPass effectPass){
      effectPasses[static_cast<int>(pos)]=effectPass;
    }
    NumBitmapEffect getEffect(Position pos) const{
      return effects[static_cast<int>(pos)];
    }
    void xorBlockAt(const State& state,Position pos,PtypeO ptypeo){
      EffectPass effectPass=ptypeOToEffectPass.getEffectPass(ptypeo);
      unsigned int mask1=(effects[pos].getMask(1))>>8;
      while(mask1!=0){
	int num32=bsf(mask1);
	int mask3= 1<<num32;
	int num=num32+32;
	mask1&= ~mask3;
	Piece p1=state.getPieceOf(num);
	Player pl1=getOwner(p1);
	assert(getPtype(p1)!=PPAWN);
	Position pos1=getPosition(p1);
	Direction dir0=directionTable.getDirection(pos-pos1);
	Offset offset0=DirectionTable::getOffset(dir0);
	EffectPass dirMask=static_cast<EffectPass>(1<<(dir0-LONG_UL+playerToIndex(pl1)*16));
	if((effectPass&dirMask)==0){
	  int mask4Short=(1<<num32);
	  int mask4Long=mask4Short<<8;
	  int mask4=mask4Short|mask4Long;
	  Position pos2=pos+offset0;
	  // もともとは1つ伸ばしていた．
	  if((effectPass&(dirMask<<8))!=0){
	    effects[pos2].xorMask(1,mask4);
	  }
	  else{
	    effects[pos2].xorMask(1,mask4Long);
	  }
	  EffectPass effectPass1;
	  for(;;){
	    if(((effectPass1=effectPasses[pos2])&dirMask)==0)break;
	    pos2+=offset0;
	    effects[pos2].xorMask(1,mask4Long);
	  }
	  if((effectPass1&(dirMask<<8))!=0)
	    effects[pos2+offset0].xorMask(1,mask4Short);
	}
      }
    }
    friend bool operator==(const NumBitmapEffectTable& et1,const NumBitmapEffectTable& et2){
      for(int y=1;y<=9;y++)
	for(int x=9;x>0;x--){
	  Position pos=newPosition(x,y);
	  if(!(et1.getEffect(pos)==et2.getEffect(pos))) return false;
	}
      return true;
    }
    friend bool operator!=(const NumBitmapEffectTable& et1,const NumBitmapEffectTable& et2){
      return !(et1==et2);
    }
  };

  template<class State>
  std::ostream& operator<<(std::ostream& os,const NumBitmapEffectTable<State>& effectTable){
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
  class EffectState<State,NumBitmapEffectTable<State> > : public State{
//      BOOST_STATIC_ASSERT( ( typeof(EffectState<State,NumBitmapEffectTable<State> >) == 
//      typeof( EffectState< SimpleState<Xmask,Trail>,NumBitmapEffectTable<SimpleState<Xmask,Trail> > > ) );
    //    State state;
    NumBitmapEffectTable<State> effects;
    friend bool operator==(const EffectState& st1,
			   const EffectState& st2){
      //      if(!(s1.effects == s2.effects)) return false;
      // return true;
      assert(st1.isConsistent(false));
      assert(st2.isConsistent(false));
      if(st1.getTurn()!=st2.getTurn()) return false;
      for(int y=1;y<=9;y++)
	for(int x=9;x>0;x--){
	  Piece p1=st1.getPieceAt(newPosition(x,y));
	  Piece p2=st2.getPieceAt(newPosition(x,y));
	  if(getPtypeO(p1)!=getPtypeO(p2)) return false;
	}
      return true;
    }

    friend bool operator!=(const EffectState& s1,
			   const EffectState& s2){
      return !(s1==s2);
    }
  public:
    explicit EffectState(const State& st) :State(st),effects(st){
      // super 呼び出し
      // init();
      // 本当はBitSimpleState& なので話が合わない
      //      effects.init(*this);
    }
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
      effects.xorEffect(ptypeO,from,num);
      // 自分自身がブロックしていたpromoteの延長
      // あるいは自分自身のブロック
      effects.setEffectPass(to,ptypeOToEffectPass.getEffectPass(newPtypeO));
      effects.xorBlockAt(*this,to,newPtypeO);
      effects.setEffectPass(from,EFFECT_PASS_EMPTY);
      effects.xorBlockAt(*this,from,ptypeO);
      // 
      effects.xorEffect(newPtypeO,to,num);
      setBoard(to,newPiece);
      setBoard(from,PIECE_EMPTY);
      setPieceOf(num,newPiece);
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
      effects.xorEffect(ptypeO,to,num);
      effects.setEffectPass(from,ptypeOToEffectPass.getEffectPass(oldPtypeO));
      effects.xorBlockAt(*this,from,oldPtypeO);
      effects.setEffectPass(to,EFFECT_PASS_EMPTY);
      effects.xorBlockAt(*this,to,ptypeO);
      // 
      effects.xorEffect(oldPtypeO,from,num);
      setBoard(from,oldPiece);
      setBoard(to,PIECE_EMPTY);
      setPieceOf(num,oldPiece);
      if(promoteMask!=0 && num<PtypeTraits<PAWN>::indexLimit){
	setPawn(getTurn(),from);
      }
    }
    
    void doPutMove(Position to,Ptype ptype){
      int numIndex=ptypeTable.getIndex(ptype);
      unsigned int ownMochigoma=
	getOffBoardMask(playerToIndex(getTurn())).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
      assert(ownMochigoma!=0 || (std::cout << *this << std::endl, 0));
      int numLow=bsf(ownMochigoma);
      int num=numLow|(numIndex<<5);
      Piece p=newPiece(getTurn(),ptype,num,to);
      PtypeO ptypeO=getPtypeO(p);
      effects.xorEffect(ptypeO,to,num);
      effects.setEffectPass(to,ptypeOToEffectPass.getEffectPass(ptypeO));
      effects.xorBlockAt(*this,to,ptypeO);
      setBoard(to,p);
      setPieceOf(num,p);
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      getOnBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      if(ptype==PAWN)
	setPawn(getTurn(),to);
    }
    
    void undoPutMove(Position to,Ptype ptype){
      Piece p=getPieceAt(to);
      int num=getNum(p);
      PtypeO ptypeO=getPtypeO(p);
      effects.xorEffect(ptypeO,to,num);
      effects.setEffectPass(to,EFFECT_PASS_EMPTY);
      int numIndex=numToIndex(num);
      int numLow=num&31;
      
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      getOnBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      setBoard(to,PIECE_EMPTY);
      effects.xorBlockAt(*this,to,ptypeO);
      if(ptype==PAWN)
	clearPawn(getTurn(),to);
    }
    // SimpleStateのdoCaptureMoveを使いたくても，
    // captureのnumが得られないので駄目
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      Ptype capturePtype=getPtype(p1);
      if(capturePtype==PAWN)
	clearPawn(alt(getTurn()),to);
      int num1=getNum(p1);
      int num1Index=numToIndex(num1);
      int num1Mask=numToMask(num1);
      getOnBoardMaskRef(playerToIndex(alt(getTurn()))).xorMask(num1Index,num1Mask);
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(num1Index,num1Mask);
      Piece p0=getPieceAt(from);
      Piece newPiece=promoteWithMask(p0,promoteMask);
      newPiece+=(to-from);
      int num0=getNum(p0);
      setBoard(from,PIECE_EMPTY);
      setPieceOf(num0,newPiece);
      setBoard(to,newPiece);
      
      PtypeO ptypeO=getPtypeO(p0);
      PtypeO newPtypeO=getPtypeO(newPiece);
      PtypeO capturePtypeO=getPtypeO(p1);
      effects.xorEffect(ptypeO,from,num0);
      effects.setEffectPass(to,ptypeOToEffectPass.getEffectPass(newPtypeO));
      effects.xorBlockAt(*this,to,capturePtypeO);
      effects.xorBlockAt(*this,to,newPtypeO);
      effects.setEffectPass(from,EFFECT_PASS_EMPTY);
      effects.xorBlockAt(*this,from,ptypeO);
      effects.xorEffect(capturePtypeO,to,num1);
      effects.xorEffect(newPtypeO,to,num0);
      if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
	clearPawn(getTurn(),from);
    }
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      if(capturePtype==PAWN)
	setPawn(alt(getTurn()),to);
      int numIndex=ptypeTable.getIndex(capturePtype);
      unsigned int ownMochigoma=
	getOffBoardMaskRef(playerToIndex(getTurn())).getMask(numIndex) & ptypeTable.getMaskLow(capturePtype);
      assert(ownMochigoma!=0);
      int numLow=bsf(ownMochigoma);
      int num1=numLow|(numIndex<<5);
      int numMask=1<<numLow;
      Piece p1=newPiece(alt(getTurn()),capturePtype,num1,to);
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,numMask);
      getOnBoardMaskRef(playerToIndex(alt(getTurn()))).xorMask(numIndex,numMask);
      Piece p0=getPieceAt(to);
      Piece oldPiece=unpromoteWithMask(p0,promoteMask);
      oldPiece+=(from-to);
      int num0=getNum(p0);
      setBoard(from,oldPiece);
      setPieceOf(num0,oldPiece);
      setBoard(to,p1);
      setPieceOf(num1,p1);
      
      //
      PtypeO ptypeO=getPtypeO(p0);
      PtypeO oldPtypeO=getPtypeO(oldPiece);
      PtypeO capturePtypeO=getPtypeO(p1);
      effects.xorEffect(ptypeO,to,num0);
      effects.xorEffect(capturePtypeO,to,num1);
      effects.setEffectPass(from,ptypeOToEffectPass.getEffectPass(oldPtypeO));
      effects.xorBlockAt(*this,from,oldPtypeO);
      effects.setEffectPass(to,ptypeOToEffectPass.getEffectPass(capturePtypeO));
      effects.xorBlockAt(*this,to,ptypeO);
      effects.xorBlockAt(*this,to,capturePtypeO);
      effects.xorEffect(oldPtypeO,from,num0);
      if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
	setPawn(getTurn(),from);
    }
    void doMove(Move move){ doMoveFun(*this,move);  }
    void undoMove(Move move){ undoMoveFun(*this,move);  }
    NumBitmapEffect getEffect(Position pos){
      return effects.getEffect(pos);
    }
    bool hasEffectBy(Player player,Position p){
      const PieceMask& onBoardMask=getOnBoardMask(playerToIndex(player));
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(p);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      return (mask0|mask1)!=0;
    }

#if 0
    template<Player P>
    void t3(Int2Type<P>){}
    template<>
    void t3(Int2Type<WHITE>()){}
    template<>
    void t3(Int2Type<BLACK>()){}
#endif
    //void t3(Int2Type< -1 >){}
    //    void t3(Int2Type< 0 >){}
    //    void t4(Int2Type< 0 >){}

    template<class ActualState,Player P,Ptype Type,class Action>
    void forEachEffect(Position pos,Action & action){
      unsigned int mask=getEffect(pos).getMask(PtypeFuns<Type>::indexNum);
      if(PtypeFuns<Type>::indexNum==1){
	mask|=mask>>8;
      }
      mask&=PtypeFuns<Type>::indexMask;
      const PieceMask& onBoardMask=getOnBoardMask(playerToIndex(P));
      mask&=onBoardMask.getMask(PtypeFuns<Type>::indexNum);
      while(mask!=0){
	int num=bsf(mask);
	mask &= ~(1<<num);
	num+=32*PtypeFuns<Type>::indexNum;
	action.doAction(reinterpret_cast<ActualState&>(*this),getPieceOf(num),pos);
      }
    }
    //速度重視ではなく，実装時間重視
    template<class ActualState,Player P,class Action>
    void forSortedEffect(Position pos,Action & action){
      forEachEffect<ActualState,P,PAWN,Action>(pos,action);
      forEachEffect<ActualState,P,LANCE,Action>(pos,action);
      forEachEffect<ActualState,P,KNIGHT,Action>(pos,action);
      forEachEffect<ActualState,P,SILVER,Action>(pos,action);
      forEachEffect<ActualState,P,GOLD,Action>(pos,action);
      forEachEffect<ActualState,P,BISHOP,Action>(pos,action);
      forEachEffect<ActualState,P,ROOK,Action>(pos,action);
      forEachEffect<ActualState,P,KING,Action>(pos,action);
    }
    //
    NumBitmapEffect getEffect(Position pos) const { return effects.getEffect(pos); }
  };
  template<class State>
  bool EffectState<State,NumBitmapEffectTable<State> >::isConsistent(bool showError) const{
    if(!State::isConsistent(showError)) return false;
    NumBitmapEffectTable<State> effects1(*this);
    if(!(effects1==effects)){
      if(showError){
	std::cout << "Effect error 1" << std::endl;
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
  std::ostream& operator<<(std::ostream& os,const EffectState<State,NumBitmapEffectTable<State> >& state){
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
	if(state.getOffBoardMask(0).isSet(num)){
	  os << "P+00";
	  csaShow(os,numTable.getPtype(num));
	  os << std::endl;
	}
	else if(state.getOffBoardMask(1).isSet(num)){
	  os << "P-00";
	  csaShow(os,numTable.getPtype(num));
	  os << std::endl;
	}
      }
      return os;
    }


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
    void xorEffectBy(const State& state,Position pos,int num){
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
    void xorEffect(const State& state,PtypeO ptypeo,Position pos,int num){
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
    void xorBlockAt(const State& state,Position pos,PtypeO ptypeo){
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
    friend bool operator==(const NumSimpleEffectTable& et1,const NumSimpleEffectTable& et2){
      for(int y=1;y<=9;y++)
	for(int x=9;x>0;x--){
	  Position pos=newPosition(x,y);
	  if(!(et1.getEffect(pos)==et2.getEffect(pos))) return false;
	}
      return true;
    }
    friend bool operator!=(const NumSimpleEffectTable& et1,const NumSimpleEffectTable& et2){
      return !(et1==et2);
    }
  };
  template<class State>
  void NumSimpleEffectTable<State>::init(const State& state){
    std::fill(&effects[0],&effects[POSITION_SIZE],NumBitmapEffect());
    for(int num=0;num<40;num++){
      if(state.getOnBoardMask(PlayerTraits<BLACK>::index).isSet(num)){
	xorEffect(state,state.getPieceOf(num));
      }
      else if(state.getOnBoardMask(PlayerTraits<WHITE>::index).isSet(num)){
	xorEffect(state,state.getPieceOf(num));
      }
    }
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
  class EffectState<State,NumSimpleEffectTable<State> > : public State{
    //    State state;
    NumSimpleEffectTable<State> effects;
    friend bool operator==(const EffectState& st1,
			   const EffectState& st2){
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

    friend bool operator!=(const EffectState& s1,
			   const EffectState& s2){
      return !(s1==s2);
    }
  public:
    typedef typename State::TrailPtr TrailPtr;
    TrailPtr getPtr() const{return getPtr();}
    void unwind(TrailPtr ptr){ unwind(ptr); }

    explicit EffectState(const State& st) :State(st),effects(st){
      // super 呼び出し
      // init();
      // 本当はBitSimpleState& なので話が合わない
      //      effects.init(*this);
    }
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
	getOffBoardMask(playerToIndex(getTurn())).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
      assert(ownMochigoma!=0 || (std::cout << *this << std::endl, 0));
      int numLow=bsf(ownMochigoma);
      int num=numLow|(numIndex<<5);
      Piece p=newPiece(getTurn(),ptype,num,to);
      PtypeO ptypeO=getPtypeO(p);
      setPieceOf(num,p);
      effects.xorEffect(*this,ptypeO,to,num);
      setBoard(to,p);
      effects.xorBlockAt(*this,to,ptypeO);
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      getOnBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      if(ptype==PAWN)
	setPawn(getTurn(),to);
    }
    
    void undoPutMove(Position to,Ptype ptype){
      Piece p=getPieceAt(to);
      int num=getNum(p);
      PtypeO ptypeO=getPtypeO(p);
      int numIndex=numToIndex(num);
      int numLow=num&31;
      
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      getOnBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,1<<numLow);
      setBoard(to,PIECE_EMPTY);
      effects.xorEffect(*this,ptypeO,to,num);
      effects.xorBlockAt(*this,to,ptypeO);
      if(ptype==PAWN)
	clearPawn(getTurn(),to);
    }
    // SimpleStateのdoCaptureMoveを使いたくても，
    // captureのnumが得られないので駄目
    void doCaptureMove(Position from, Position to, Piece p1,int promoteMask){
      Ptype capturePtype=getPtype(p1);
      if(capturePtype==PAWN)
	clearPawn(alt(getTurn()),to);
      int num1=getNum(p1);
      int num1Index=numToIndex(num1);
      int num1Mask=numToMask(num1);
      getOnBoardMaskRef(playerToIndex(alt(getTurn()))).xorMask(num1Index,num1Mask);
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(num1Index,num1Mask);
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
    void undoCaptureMove(Position from, Position to, Ptype capturePtype,int promoteMask){
      if(capturePtype==PAWN)
	setPawn(alt(getTurn()),to);
      int numIndex=ptypeTable.getIndex(capturePtype);
      unsigned int ownMochigoma=
	getOffBoardMaskRef(playerToIndex(getTurn())).getMask(numIndex) & ptypeTable.getMaskLow(capturePtype);
      assert(ownMochigoma!=0);
      int numLow=bsf(ownMochigoma);
      int num1=numLow|(numIndex<<5);
      int numMask=1<<numLow;
      Piece p1=newPiece(alt(getTurn()),capturePtype,num1,to);
      getOffBoardMaskRef(playerToIndex(getTurn())).xorMask(numIndex,numMask);
      getOnBoardMaskRef(playerToIndex(alt(getTurn()))).xorMask(numIndex,numMask);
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
    void doMove(Move move){ doMoveFun(*this,move);  }
    void undoMove(Move move){ undoMoveFun(*this,move);  }
    /**
     * あるマスにあるDirectionでの長い利きがあるかどうか
     */
    template<Direction Dir,Player P>
    bool hasEffectDir(Position to){
      BOOST_STATIC_ASSERT( (DirectionTraits<Dir>::isLong) );
      const PieceMask& onBoardMask=getOnBoardMask(playerToIndex(P));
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
      const PieceMask& onBoardMask=getOnBoardMask(playerToIndex(player));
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
      const PieceMask& onBoardMask=getOnBoardMask(playerToIndex(P));
      mask&=onBoardMask.getMask(PtypeFuns<Type>::indexNum);
      while(mask!=0){
	int num=bsf(mask);
	mask &= ~(1<<num);
	num+=32*PtypeFuns<Type>::indexNum;
	action.doAction(reinterpret_cast<ActualState&>(*this),getPieceOf(num),pos);
      }
    }
    //速度重視ではなく，実装時間重視
    template<class ActualState,Player P,class Action>
    void forSortedEffect(Position pos,Action & action){
      forEachEffect<ActualState,P,PAWN,Action>(pos,action);
      forEachEffect<ActualState,P,LANCE,Action>(pos,action);
      forEachEffect<ActualState,P,KNIGHT,Action>(pos,action);
      forEachEffect<ActualState,P,SILVER,Action>(pos,action);
      forEachEffect<ActualState,P,GOLD,Action>(pos,action);
      forEachEffect<ActualState,P,BISHOP,Action>(pos,action);
      forEachEffect<ActualState,P,ROOK,Action>(pos,action);
      forEachEffect<ActualState,P,KING,Action>(pos,action);
    }
  };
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
      if(state.getOffBoardMask(0).isSet(num)){
	os << "P+00";
	csaShow(os,numTable.getPtype(num));
	os << std::endl;
      }
      else if(state.getOffBoardMask(1).isSet(num)){
	os << "P-00";
	csaShow(os,numTable.getPtype(num));
	os << std::endl;
      }
    }
    return os;
  }
}
#endif // _NUM_BITMAP_EFFECT_H
