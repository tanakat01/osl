#ifndef _NUM_SIMPLE_EFFECT_H
#define _NUM_SIMPLE_EFFECT_H
#include "osl/effect.h"
#include "osl/effectPass.h"
#include "osl/numBitmapEffect.h"
#include "osl/alwaysMoveAction.h"
#include "osl/state.h"
#include <iostream>
#include <boost/static_assert.hpp>

// Note: no-inline (and no-template-member) functions are moved into numSimpleEffect.tcc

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
  inline bool operator!=(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2){
    return !(et1==et2);
  }

  template <class State>
  struct ApplyDoUndoSimpleMove;
  template <class State>
  struct ApplyDoUndoCaptureMove;
  template <class State>
  struct ApplyDoUndoPutMove;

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
    typedef EffectState<State,NumSimpleEffectTable<State> > state_t;
    friend class ApplyDoUndoSimpleMove<EffectState>;
    friend class ApplyDoUndoCaptureMove<EffectState>;
    friend class ApplyDoUndoPutMove<EffectState>;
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
      assert(ownMochigoma!=0 || (std::cerr << *this << std::endl, 0));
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
    /** 
     * @param player 攻撃側
     * @param target 対象のマス
     */
    bool hasEffectBy(Player player,Position target) const {
      const PieceMask& onBoardMask=getOnBoardMask(player);
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(target);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      return (mask0|mask1)!=0;
    }
    /**
     * 利きがある時に1つだけpieceを返す
     */
    Piece hasEffectPiece(Player player,Position p){
      assert(hasEffectBy(player,p));
      const PieceMask& onBoardMask=getOnBoardMask(player);
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(p);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      int num=0;
      if(mask0!=0){
	num=bsf(mask0);
      }
      else{
	mask1|=mask1>>8;
	num=bsf(mask1)+32;
      }
      assert(0<=num && num<40);
      return getPieceOf(num);
    }
    /**
     * @param P 攻撃側
     * @param Type 攻撃駒
     */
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
    /** 速度重視ではなく，実装時間重視 
     * pos ni aru komawo toru move wo seisei site action no member wo yobi dasu
     * @param action tatoeba AlwaysMoveAction
     */
    template<class ActualState,Player P,class Action>
    void forSortedEffect(Position pos,Action & action);
  };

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
  inline bool operator!=(const EffectState<State,NumSimpleEffectTable<State> >& s1,
			 const EffectState<State,NumSimpleEffectTable<State> >& s2){
    return !(s1==s2);
  }
  
  /**
   * 
   * 
   */
#if 1
  template<typename State>
  struct ApplyDoUndoSimpleMove<EffectState<State,NumSimpleEffectTable<State> > >
  {
    template <typename F>
    static void doUndoSimpleMove(EffectState<State,NumSimpleEffectTable<State> > & s, 
				 Position from, Position to, int promoteMask,F func){
      Piece oldPiece=s.getPieceAt(from);
      Piece newPiece=promoteWithMask(oldPiece,promoteMask);
      newPiece+=(to-from);
      int num=getNum(oldPiece);
      std::cerr << num << "," << oldPiece << std::endl;
      PtypeO oldPtypeO=getPtypeO(oldPiece);
      PtypeO newPtypeO=getPtypeO(newPiece);
      // 自分自身の効きを外す
      s.setPieceOf(num,newPiece);
      s.effects.xorEffect(s,oldPtypeO,from,num);
      // 自分自身がブロックしていたpromoteの延長
      // あるいは自分自身のブロック
      s.setBoard(to,newPiece);
      s.effects.xorBlockAt(s,to,newPtypeO);
      s.setBoard(from,PIECE_EMPTY);
      s.effects.xorBlockAt(s,from,oldPtypeO);
      // 
      s.effects.xorEffect(s,newPtypeO,to,num);
      if(promoteMask!=0 && num < PtypeTraits<PAWN>::indexLimit){
	s.clearPawn(s.getTurn(),from);
	s.setTurn(alt(s.getTurn()));
	func(s,to);
	s.setTurn(alt(s.getTurn()));
	s.setPawn(s.getTurn(),from);
      }
      else{
	s.setTurn(alt(s.getTurn()));
	func(s,to);
	s.setTurn(alt(s.getTurn()));
      }
      // 自分自身の効きを外す
      std::cerr << num << "," << oldPiece << std::endl;
      s.setPieceOf(num,oldPiece);
      s.effects.xorEffect(s,newPtypeO,to,num);
      s.setBoard(from,oldPiece);
      s.effects.xorBlockAt(s,from,oldPtypeO);
      s.setBoard(to,PIECE_EMPTY);
      s.effects.xorBlockAt(s,to,newPtypeO);
      // 
      s.effects.xorEffect(s,oldPtypeO,from,num);
    }
  };
#endif
}
#endif // _NUM_SIMPLE_EFFECT_H
