#ifndef _NUM_SIMPLE_EFFECT_H
#define _NUM_SIMPLE_EFFECT_H

#include "osl/ptype.h"
#include "osl/numBitmapEffect.h"
#include "osl/carray.h"

#include <boost/static_assert.hpp>
#include <iostream>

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
    CArray<NumBitmapEffect, POSITION_SIZE> effects;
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
  struct ApplyDoUndoDropMove;

  template<class State>
  class NumSimpleEffect;
  template<class State>
  bool operator==(const NumSimpleEffect<State>& st1, const NumSimpleEffect<State>& st2);
  
  template<class State>
  class NumSimpleEffect: public State{
  public:
    /** 継承したクラスから effect を実装した先祖を取り出すために使用する */
    typedef NumSimpleEffect<State> effect_state_t;
  private:
    //    State state;
    NumSimpleEffectTable<State> effects;
    friend bool operator==<>(const NumSimpleEffect& st1,
			     const NumSimpleEffect& st2);
    typedef NumSimpleEffect state_t;
    friend class ApplyDoUndoSimpleMove<NumSimpleEffect>;
    friend class ApplyDoUndoCaptureMove<NumSimpleEffect>;
    friend class ApplyDoUndoDropMove<NumSimpleEffect>;
    CArray<PieceMask,2> onBoardMask;
  public:
    PieceMask& getOnBoardMaskRef(Player p) {
      return onBoardMask[playerToIndex(p)];
    }
    const PieceMask& getOnBoardMask(Player p) const {
      return onBoardMask[playerToIndex(p)];
    }
    bool isOnBoardNum(int num) const{
      return getOnBoardMask(BLACK).isSet(num) ||
	getOnBoardMask(WHITE).isSet(num);
    }

    template<Player P,Ptype T,typename F>
    void forEachOnBoard(F & func) const {
      int onMask=getOnBoardMask(P).getMask(PtypeFuns<T>::indexNum) & PtypeFuns<T>::indexMask;
    
      while(onMask){
	int numLow=bsf(onMask);
	onMask ^= (1<<numLow);
	int num=numLow+((PtypeFuns<T>::indexNum)<<5);
	Piece p=getPieceOf(num);
	func(p);
      }
    }

    explicit NumSimpleEffect(const State& st);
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
    /**
     * doUndoMove の func 中から，通常の doMove, undoMove が呼ばれると
     * 駒番号が変わって破綻する
     */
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
    
    void doDropMove(Position to,Ptype ptype){
      int numIndex=ptypeTable.getIndex(ptype);
      unsigned int ownMochigoma=
	getOffBoardMask(getTurn()).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
      assert(ownMochigoma!=0 || (std::cerr << *this << std::endl, 0));
      int numLow=bsf(ownMochigoma);
      int num=numLow|(numIndex<<5);
#if 0
      Piece p=newPiece(getTurn(),ptype,num,to);
#else
      Piece p=getPieceOf(num);
      p+=to-OFFBOARD;
#endif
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
    
    void undoDropMove(Position to,Ptype ptype){
      Piece p=getPieceAt(to);
      int num=getNum(p);
      PtypeO ptypeO=getPtypeO(p);
      int numIndex=numToIndex(num);
      int numLow=num&31;
#if 1
    p+=OFFBOARD-to;
    setPieceOf(num,p);
#endif
      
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
    bool hasEffectDir(Position to) const {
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
	Direction dir=directionTable.getLongDirection(to-from);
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
     * @param player 攻撃側
     * @param piece 攻撃側の駒
     * @param target 対象のマス
     */
    bool hasEffectNotBy(Player player,Piece piece,Position target) const {
      assert(getOwner(piece)==player);
      PieceMask onBoardMask=getOnBoardMask(player);
      int num=getNum(piece);
      onBoardMask.clearNum(num);
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(target);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      return (mask0|mask1)!=0;
    }
    /** 
     * 二つ以上の駒から利きがある
     * @param player 攻撃側
     * @param target 対象のマス
     */
    bool hasMultipleEffectBy(Player player,Position target) const {
      NumBitmapEffect effect=effects.getEffect(target);
      unsigned int mask1=effect.getMask(1);
      mask1|=mask1>>8;
      const PieceMask& onBoardMask=getOnBoardMask(player);
      mask1&=onBoardMask.getMask(1);
#if 0
      /** 短い利きだけで複数の利きを作ることはできない */
      if(mask1==0) return false;
#else
      /** というのは, 王手の時にのみ言えること */
      if(mask1==0){
	unsigned int mask0=effect.getMask(0);
	mask0&=onBoardMask.getMask(0);
	if(mask0==0) return false;
	int num=bsf(mask0);
	return mask0!=(1u<<num);
      }
#endif
      int num=bsf(mask1);
      if(mask1!=(1u<<num)) return true;
      unsigned int mask0=effect.getMask(0);
      mask0&=onBoardMask.getMask(0);
      return mask0!=0;
    }
    /**
     * 利きがある時に1つだけpieceを返す
     * ない時はPIECE_EMPTYを返す
     * @param P(template) 攻撃側
     * @param p ターゲットの位置
     */
    template<Player P> 
    Piece hasEffectPiece(Position p) const{
      assert(hasEffectBy(P,p));
      const PieceMask& onBoardMask=getOnBoardMask(P);
      unsigned int mask0=onBoardMask.getMask(0);
      NumBitmapEffect effect=effects.getEffect(p);
      mask0&=effect.getMask(0);
      if(mask0!=0){
	return getPieceOf(bsf(mask0));
      }
      else{
	unsigned int mask1=effect.getMask(1);
	mask1|=(mask1>>8);
	mask1&=onBoardMask.getMask(1);
	if(mask1!=0){
	  int num=bsf(mask1)+32;
	  assert(32<=num && num<=39);
	  return getPieceOf(num);
	}
	else{
	  return PIECE_EMPTY;
	}
      }
    }
    Piece hasEffectPiece(Player pl,Position pos) const{
      if(pl==BLACK) return hasEffectPiece<BLACK>(pos);
      else return hasEffectPiece<WHITE>(pos);
    }
    /**
     * @param P 攻撃側
     * @param Type 攻撃駒
     */
    template<Player P,Ptype Type,class Action>
    void forEachEffectPtype(Position pos,Action & action) const {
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
	action.template doActionPtype<P,Type>(getPieceOf(num),pos);
      }
    }
#if 0
    /**
     * 5/15 の時点で if 0 の中
     * ActualState を外す変更を一応行ったが テストはされていない
     *
     * @param P 攻撃側
     * @param Type 攻撃駒
     */
    template<Player P,Ptype Type,class Action>
    void forEachEffectNotBy(Position pos,Piece p,Action & action){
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
	if(num!=getNum(p))
	  action.template doActionPtype<P,Type>(getPieceOf(num),pos);
      }
    }
#endif
    /** 速度重視ではなく，実装時間重視 
     * pos にある駒を取る move を生成して action の member を呼び出す
     * @param action たとえば AlwayMoveAction
     */
    template<Player P,class Action>
    void forEachEffect(Position pos,Action & action) const {
      const PieceMask& onBoardMask=getOnBoardMask(P);
      unsigned int mask0=getEffect(pos).getMask(0);
      mask0&=onBoardMask.getMask(0);
      while(mask0!=0){
	int num=bsf(mask0);
	mask0 &= ~(1<<num);
	action.template doAction<P>(getPieceOf(num),pos);
      }
      unsigned int mask1=getEffect(pos).getMask(1);
      mask1|=(mask1>>8);
      mask1&=onBoardMask.getMask(1);
      while(mask1!=0){
	int numLow=bsf(mask1);
	mask1 &= ~(1<<numLow);
	int num=numLow+32;
	action.template doAction<P>(getPieceOf(num),pos);
      }
    }

    /** 
     * pos にある駒を取る move を生成して action の member を呼び出す
     * @param action たとえば AlwayMoveAction
     * @param piece  これ以外の駒を使う
     */
    template<Player P,class Action>
    void forEachEffectNotBy(Position pos,Piece piece,Action & action) const {
      PieceMask onBoardMask=getOnBoardMask(P);
      onBoardMask.clearNum(getNum(piece));
      unsigned int mask0=getEffect(pos).getMask(0);
      mask0&=onBoardMask.getMask(0);
      while(mask0!=0){
	int num=bsf(mask0);
	mask0 &= ~(1<<num);
	action.template doAction<P>(getPieceOf(num),pos);
      }
      unsigned int mask1=getEffect(pos).getMask(1);
      mask1|=(mask1>>8);
      mask1&=onBoardMask.getMask(1);
      while(mask1!=0){
	int numLow=bsf(mask1);
	mask1 &= ~(1<<numLow);
	int num=numLow+32;
	action.template doAction<P>(getPieceOf(num),pos);
      }
    }
    

    /** 速度重視ではなく，実装時間重視 
     * pos にある駒を取る move を生成して action の member を呼び出す
     * @param action たとえば AlwayMoveAction
     */
    template<Player P,class Action>
    void forSortedEffect(Position pos,Action & action) const ;
        /**
     * attackerPieceがtargetPositionに利きを持つかどうか
     * targetPositionは空白でも良い
     * @param attackerPiece
     * @param targetPosition
     */
    bool pieceHasEffectTo(Piece attackerPiece,Position targetPosition){
      assert(isPiece(attackerPiece) && isOnBoard(targetPosition));
      NumBitmapEffect effect=effects.getEffect(targetPosition);
      int num=getNum(attackerPiece);
      int index=numToIndex(num);
      int mask=numToMask(num);
#if 1
      if(index!=0)mask|=mask<<8;
#else
      /** 下のコードは条件分岐がないが，呼び出され方次第では遅そうなので
       *  復活させるなら実験してから
       */
      mask|=((mask<<8)&(-index));
#endif
      return (effect.getMask(index) & mask)!=0;
    }
  };

  template<class State>
  template<Player P,class Action>
  void NumSimpleEffect<State>::forSortedEffect(Position pos,Action & action) const {
    forEachEffectPtype<P,PAWN,Action>(pos,action);
    forEachEffectPtype<P,LANCE,Action>(pos,action);
    forEachEffectPtype<P,KNIGHT,Action>(pos,action);
    forEachEffectPtype<P,SILVER,Action>(pos,action);
    forEachEffectPtype<P,GOLD,Action>(pos,action);
    forEachEffectPtype<P,BISHOP,Action>(pos,action);
    forEachEffectPtype<P,ROOK,Action>(pos,action);
    forEachEffectPtype<P,KING,Action>(pos,action);
  }

  template<class State>
  inline bool operator!=(const NumSimpleEffect<State>& s1,
			 const NumSimpleEffect<State>& s2){
    return !(s1==s2);
  }

  /**
   * doUndoMove の func 中から，通常の doMove, undoMove が呼ばれると
   * 駒番号が変わって破綻する
   */
  template<typename BaseState>
  struct ApplyDoUndoSimpleMove<NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoSimpleMove(state_t& s, 
				 Position from, Position to, int promoteMask,F func);
  };
  
  
  template<typename BaseState>
  template <typename F>
  void ApplyDoUndoSimpleMove<NumSimpleEffect<BaseState> >::
  doUndoSimpleMove(state_t& s, 
		   Position from, Position to, int promoteMask,F func)
  {
    Piece oldPiece=s.getPieceAt(from);
    Piece newPiece=promoteWithMask(oldPiece,promoteMask);
    newPiece+=(to-from);
    int num=getNum(oldPiece);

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
      func(to);
      s.setTurn(alt(s.getTurn()));
      s.setPawn(s.getTurn(),from);
    }
    else{
      s.setTurn(alt(s.getTurn()));
      func(to);
      s.setTurn(alt(s.getTurn()));
    }
    // 自分自身の効きを外す

    s.setPieceOf(num,oldPiece);
    s.effects.xorEffect(s,newPtypeO,to,num);
    s.setBoard(from,oldPiece);
    s.effects.xorBlockAt(s,from,oldPtypeO);
    s.setBoard(to,PIECE_EMPTY);
    s.effects.xorBlockAt(s,to,newPtypeO);
    // 
    s.effects.xorEffect(s,oldPtypeO,from,num);
  }

  template<typename BaseState>
  struct ApplyDoUndoDropMove<NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoDropMove(state_t& s, 
			      Position to, Ptype ptype,F func);
  };
  
  template<typename BaseState>
  template <typename F>
  void ApplyDoUndoDropMove<NumSimpleEffect<BaseState> >::
  doUndoDropMove(state_t& s, 
		Position to, Ptype ptype,F func)
  {
    assert(s.isConsistent(true));
    int numIndex=ptypeTable.getIndex(ptype);
    unsigned int ownMochigoma=
      s.getOffBoardMask(s.getTurn()).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
    assert(ownMochigoma!=0 || (std::cerr << s << std::endl, 0));
    int numLow=bsf(ownMochigoma);
    int num=numLow|(numIndex<<5);
#if 0
    Piece p=newPiece(s.getTurn(),ptype,num,to);
#else
    Piece oldPiece=s.getPieceOf(num);
    Piece p=oldPiece;
    p+=to-OFFBOARD;
#endif
    PtypeO ptypeO=getPtypeO(p);
    s.setPieceOf(num,p);
    s.effects.xorEffect(s,ptypeO,to,num);
    s.setBoard(to,p);
    s.effects.xorBlockAt(s,to,ptypeO);
    s.getOffBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    s.getOnBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    if(ptype==PAWN){
      s.setPawn(s.getTurn(),to);
      s.setTurn(alt(s.getTurn()));
      func(to);
      s.setTurn(alt(s.getTurn()));
      s.clearPawn(s.getTurn(),to);
    }
    else{
      s.setTurn(alt(s.getTurn()));
      func(to);
      s.setTurn(alt(s.getTurn()));
    }
    s.getOffBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    s.getOnBoardMaskRef(s.getTurn()).xorMask(numIndex,1<<numLow);
    s.setBoard(to,PIECE_EMPTY);
    s.effects.xorEffect(s,ptypeO,to,num);
    s.effects.xorBlockAt(s,to,ptypeO);
#if 1
    s.setPieceOf(num,oldPiece);
#endif
  }

  template<typename BaseState>
  struct ApplyDoUndoCaptureMove<NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoCaptureMove(state_t& s,
				  Position from,Position to, Piece p1, int promoteMask,F func);
  };
  
  template<typename BaseState>
  template <typename F>
  void ApplyDoUndoCaptureMove<NumSimpleEffect<BaseState> >::
  doUndoCaptureMove(state_t& s,
		    Position from,Position to, Piece p1, int promoteMask,F func)
  {
    Ptype capturePtype=getPtype(p1);
    int num1=getNum(p1);
    int num1Index=numToIndex(num1);
    int num1Mask=numToMask(num1);
    s.getOnBoardMaskRef(alt(s.getTurn())).xorMask(num1Index,num1Mask);
    s.getOffBoardMaskRef(s.getTurn()).xorMask(num1Index,num1Mask);
    Piece oldPiece=s.getPieceAt(from);
    Piece newPiece=promoteWithMask(oldPiece,promoteMask);
    newPiece+=(to-from);
    int num0=getNum(oldPiece);
    s.setPieceOf(num0,newPiece);
#if 1
    s.setPieceOf(num1,captured(p1));
#endif
      
    PtypeO oldPtypeO=getPtypeO(oldPiece);
    PtypeO newPtypeO=getPtypeO(newPiece);
    PtypeO capturePtypeO=getPtypeO(p1);
    s.effects.xorEffect(s,capturePtypeO,to,num1);
    s.effects.xorEffect(s,oldPtypeO,from,num0);
    s.setBoard(to,newPiece);
    s.effects.xorBlockAt(s,to,capturePtypeO);
    s.effects.xorBlockAt(s,to,newPtypeO);
    s.setBoard(from,PIECE_EMPTY);
    // swap the following 2 lines
    s.effects.xorBlockAt(s,from,oldPtypeO);
    s.effects.xorEffect(s,newPtypeO,to,num0);

    s.setTurn(alt(s.getTurn()));
    if(capturePtype==PAWN){
      s.clearPawn(s.getTurn(),to);
      if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
	s.clearPawn(alt(s.getTurn()),from);
	func(to);
	s.setPawn(alt(s.getTurn()),from);
      }
      else{
	func(to);
      }
      s.setPawn(s.getTurn(),to);
    }
    else if(promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit){
      s.clearPawn(alt(s.getTurn()),from);
      func(to);
      s.setPawn(alt(s.getTurn()),from);
    }
    else{
      func(to);
    }
    s.setTurn(alt(s.getTurn()));

    s.getOffBoardMaskRef(s.getTurn()).xorMask(num1Index,num1Mask);
    s.getOnBoardMaskRef(alt(s.getTurn())).xorMask(num1Index,num1Mask);
    s.setPieceOf(num0,oldPiece);
    s.setPieceOf(num1,p1);
    s.effects.xorEffect(s,newPtypeO,to,num0);
    s.effects.xorEffect(s,capturePtypeO,to,num1);
    s.setBoard(from,oldPiece);
    s.effects.xorBlockAt(s,from,oldPtypeO);
    s.setBoard(to,p1);
    s.effects.xorBlockAt(s,to,newPtypeO);
    s.effects.xorBlockAt(s,to,capturePtypeO);
    s.effects.xorEffect(s,oldPtypeO,from,num0);
  }

}
#endif // _NUM_SIMPLE_EFFECT_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
