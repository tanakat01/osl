#ifndef _NUM_SIMPLE_EFFECT_H
#define _NUM_SIMPLE_EFFECT_H

#include "osl/ptype.h"
#include "osl/piece.h"
#include "osl/simpleState.h"
#include "osl/numBitmapEffect.h"
#include "osl/carray.h"
#include "osl/doUndoMoveLock.h"
#include "osl/applyMove.h"

#include <boost/static_assert.hpp>

// Note: no-inline (and no-template-member) functions are moved into numSimpleEffect.tcc

namespace osl 
{
  template<class State>
  class NumSimpleEffectTable;
  template<class State>
  bool operator==(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2);
  /**
   * 以前の定義
   * 0-31 : 0-31の直接効き
   * 32-39 : 32-39の短い効き(obsolete および32-39の短い間接効き)
   * 40-47 : 32-39の長い効き(obsoleteおよび32-39の長い間接効き)
   * 今後(2004/4/13)
   * 0-39 : 0-39の利き
   * 40-47 : 32-39の長い利き
   * 実はこれまで，長い利きが隣接していた時は両方立てていた? そうでもない．
   */
#ifdef FAST_INT64
  const mask_t longEffectMask=static_cast<mask_t>(0xff0000000000uLL);
  const int longToNumOffset=-8;
#else
  const mask_t longEffectMask=static_cast<mask_t>(0xff00u);
  const int longToNumOffset=32-8;
#endif  
  inline mask_t makeLongMask(int num){
    return (mask_t)((mask_int_t)0x101<<PieceMask::numToOffset(num));
  }
  template<class State>
  class NumSimpleEffectTable{
  protected:
    CArray<NumBitmapEffect, POSITION_SIZE> effects;
  public:
    template<Player P,Ptype T,Direction Dir>
    inline void xorEffectShort(Position pos,int num){
      if ((PtypeTraits<T>::moveMask & DirectionTraits<Dir>::mask)!=0){
	// setNum0を使いたいが
	effects[pos+DirectionPlayerTraits<Dir,P>::offset].xorNum(num);
      }
    }
    // このDirectionは黒にとってのdirection
    template<Player P,Ptype T,Direction Dir>
    inline void xorEffectLong(const State& state,Position pos,int num){
      if ((PtypeTraits<T>::moveMask & DirectionTraits<DirectionPlayerTraits<Dir,P>::directionByBlack>::mask)!=0){

	Offset offset=DirectionPlayerTraits<Dir,BLACK>::offset;
	assert(offset!=0);

	mask_t longMask=makeLongMask(num);
	for (;;){
	  pos=pos+offset;
	  effects[pos].xorMask(1,longMask);
	  if (!isEmpty(state.getPieceAt(pos))) break;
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

  template <Player P,class State>
  struct ApplyDoUndoSimpleMove;
  template <Player P,class State>
  struct ApplyDoUndoCaptureMove;
  template <Player P,class State>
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
    NumSimpleEffectTable<typename State::simple_state_t> effects;
    friend bool operator==<>(const NumSimpleEffect& st1,
			     const NumSimpleEffect& st2);
    typedef NumSimpleEffect state_t;
    friend class ApplyDoUndoSimpleMove<BLACK,NumSimpleEffect>;
    friend class ApplyDoUndoCaptureMove<BLACK,NumSimpleEffect>;
    friend class ApplyDoUndoDropMove<BLACK,NumSimpleEffect>;
    friend class ApplyDoUndoSimpleMove<WHITE,NumSimpleEffect>;
    friend class ApplyDoUndoCaptureMove<WHITE,NumSimpleEffect>;
    friend class ApplyDoUndoDropMove<WHITE,NumSimpleEffect>;
    CArray<PieceMask,2> onBoardMask;
  public:
    PieceMask& getOnBoardMask(Player p) {
      return onBoardMask[playerToIndex(p)];
    }
    const PieceMask& getOnBoardMask(Player p) const {
      return onBoardMask[playerToIndex(p)];
    }
    bool isOnBoardNum(int num) const{
      return getOnBoardMask(BLACK).isSet(num) ||
	getOnBoardMask(WHITE).isSet(num);
    }

    Piece getPieceOf(int num) const{
      return State::getPieceOf(num);
    }
    /** T は isBasic でなくても動くが unpromote(T) の結果と同じ 
     * 64bit版も問題ないはず
     */ 
    template<Player P,Ptype T,typename F>
    void forEachOnBoard(F& func) const {
      mask_t onMask=getOnBoardMask(P).getMask(PtypeFuns<T>::indexNum) 
	& static_cast<mask_t>(PtypeFuns<T>::indexMask);
    
      while (onMask!=static_cast<mask_t>(0) ){
	int num=getOne(onMask)+((PtypeFuns<T>::indexNum)<<5);
	Piece p = State::getPieceOf(num);
	func(p);
      }
    }

    explicit NumSimpleEffect(const SimpleState& st);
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
    void doSimpleMove(Position from, Position to, int promoteMask);
    void doDropMove(Position to,Ptype ptype);
    /**
     * SimpleStateのdoCaptureMoveを使いたくても，
     * captureのnumが得られないので駄目
     */
    void doCaptureMove(Position from, Position to, Piece target,int promoteMask);
    void doMove(Move move){ ApplyMoveOfTurn::doMove(*this,move); }
    /**
     * あるマスにあるDirectionでの長い利きがあるかどうか
     * 64bit版対応済み
     */
    template<Direction Dir,Player P>
    bool hasEffectDir(Position to) const {
      BOOST_STATIC_ASSERT( (DirectionTraits<Dir>::isLong) );
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask_t mask1=onBoardMask.getMask(1);
      mask1&=(PtypeDirectionTraits<LANCE,Dir>::canMove ? 
	      static_cast<mask_t>(PtypeFuns<LANCE>::indexMask) : static_cast<mask_t>(0)) |
	(PtypeDirectionTraits<BISHOP,Dir>::canMove ? 
	 static_cast<mask_t>(PtypeFuns<BISHOP>::indexMask) : static_cast<mask_t>(0)) |
	(PtypeDirectionTraits<ROOK,Dir>::canMove ? 
	 static_cast<mask_t>(PtypeFuns<ROOK>::indexMask) : static_cast<mask_t>(0));
      mask1=static_cast<mask_t>(static_cast<mask_int_t>(mask1)<<8);
      // 短い利きを排除
      mask1&=effects.getEffect(to).getMask(1)&longEffectMask;
      while (mask1!=static_cast<mask_t>(0)){
	int num=getOne(mask1)+longToNumOffset;
	Position from = getPosition(State::getPieceOf(num));
	Direction dir=directionTable.getLongDirection<BLACK>(positionDiff(to,from));
	if (dir==DirectionPlayerTraits<Dir,P>::directionByBlack)
	  return true;
      }
      return false;
    }
    /** 
     * @param player 攻撃側
     * @param target 対象のマス
     */
    bool hasEffectBy(Player player,Position target) const {
#if 0
      const PieceMask& onBoardMask=getOnBoardMask(player);
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(target);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      return (mask0|mask1)!=0;
#else
      return !(getOnBoardMask(player)&effects.getEffect(target)).isEmpty();
#endif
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
#if 0
      unsigned int mask0=onBoardMask.getMask(0);
      unsigned int mask1=onBoardMask.getMask(1);
      mask1|=(mask1<<8);
      NumBitmapEffect effect=effects.getEffect(target);
      mask0&=effect.getMask(0);
      mask1&=effect.getMask(1);
      return (mask0|mask1)!=0;
#else
      return !(onBoardMask&effects.getEffect(target)).isEmpty();
#endif
    }
    /** 
     * 二つ以上の駒から利きがある
     * そもそも利きがあない場合も呼ばれる?
     * @param player 攻撃側
     * @param target 対象のマス
     */
    bool hasMultipleEffectBy(Player player,Position target) const {
#if 1
      PieceMask effectMask=getOnBoardMask(player)&effects.getEffect(target);
      return effectMask.hasMultipleBit();
#else
      NumBitmapEffect effect=effects.getEffect(target);
      mask_t mask1=effect.getMask(1);
#if 0
      mask1|=mask1>>8;
#endif
      const PieceMask& onBoardMask=getOnBoardMask(player);
      mask1&=onBoardMask.getMask(1);
#if 0
      /** 短い利きだけで複数の利きを作ることはできない */
      if (mask1==0) return false;
#else
      /** というのは, 王手の時にのみ言えること */
      if (mask1==0){
	unsigned int mask0=effect.getMask(0);
	mask0&=onBoardMask.getMask(0);
	if (mask0==0) return false;
	int num=bsf(mask0);
	return mask0!=(1u<<num);
      }
#endif
      int num=bsf(mask1);
      if (mask1!=(1u<<num)) return true;
      unsigned int mask0=effect.getMask(0);
      mask0&=onBoardMask.getMask(0);
      return mask0!=0;
#endif
    }

    /**

    * 注意! 現在仕様が揺れている

|  NumSimpleEffectを作った時は，この仕様で書いたけれども他の effectでは
| 利きがあることを仮定したかったのかもしれません(利きがあることを仮定す
| ると，NumSimpleEffectでもif文が一つ減ってうれしいのはたしかです)．
| template引数にするか，あるいはPIECE_EMPTYを返すことを求めるようにする
| かのどちらかにしましょうか

     * 利きがある時に1つだけpieceを返す
     * ない時はPIECE_EMPTYを返す
     * @param P(template) 攻撃側
     * @param p ターゲットの位置
     */
    template<Player P> 
    Piece hasEffectPiece(Position p) const{
      assert(hasEffectBy(P,p));
#ifdef FAST_INT64
      const PieceMask pieceMask=getOnBoardMask(P)&effects.getEffect(p);
      if(pieceMask.isEmpty()) return PIECE_EMPTY;
      return getPieceOf(bsf(pieceMask.getMask(0)));
#else
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask_t mask0=onBoardMask.getMask(0);
      NumBitmapEffect effect=effects.getEffect(p);
      mask0&=effect.getMask(0);
      if (mask0!=0){
	return State::getPieceOf(bsf(mask0));
      }
      else{
	unsigned int mask1=effect.getMask(1);
	mask1|=(mask1>>8);
	mask1&=onBoardMask.getMask(1);
	if (mask1!=0){
	  int num=bsf(mask1)+32;
	  assert(32<=num && num<=39);
	  return State::getPieceOf(num);
	}
	else{
	  return PIECE_EMPTY;
	}
      }
#endif
    }
    Piece hasEffectPiece(Player pl,Position pos) const{
      if (pl==BLACK) return hasEffectPiece<BLACK>(pos);
      else return hasEffectPiece<WHITE>(pos);
    }
    /**
     * @param P 攻撃側
     * @param Type 攻撃駒
     */
    template<Player P,Ptype Type,class Action>
    void forEachEffectPtype(Position pos,Action & action) const {
      mask_t mask=getEffect(pos).getMask(PtypeFuns<Type>::indexNum);
#if 0
      if (PtypeFuns<Type>::indexNum==1){
	mask|=mask>>8;
      }
#endif
      mask&=static_cast<mask_t>(PtypeFuns<Type>::indexMask);
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask&=onBoardMask.getMask(PtypeFuns<Type>::indexNum);
      while (mask!=0){
#if 0
	int num=bsf(mask);
	mask &= ~(1<<num);
	num+=(PtypeFuns<Type>::indexNum<<5);
#else
	int num=getOne(mask)+(PtypeFuns<Type>::indexNum<<5);
#endif
	action.template doActionPtype<P,Type>(State::getPieceOf(num),pos);
      }
    }

    /** 
     * pos にある駒を取る move を生成して action の member を呼び出す.
     * 速度重視ではなく，実装時間重視 
     * @param action たとえば AlwayMoveAction
     */
    template<Player P,class Action>
    void forEachEffect(Position pos,Action & action) const {
      PieceMask pieceMask=getOnBoardMask(P)&getEffect(pos);
#ifdef FAST_INT64
      mask_t mask=pieceMask.getMask(0);
      while(mask!=(mask_t)0){
	int num=getOne(mask);
	action.template doAction<P>(State::getPieceOf(num),pos);
      }
#else
      mask_t mask0=pieceMask.getMask(0);
      while (mask0!=0){
	int num=getOne(mask0);
	action.template doAction<P>(State::getPieceOf(num),pos);
      }
      mask_t mask1=pieceMask.getMask(1);
      while (mask1!=0){
	int num=getOne(mask1)+32;
	action.template doAction<P>(State::getPieceOf(num),pos);
      }
#endif
    }

    /** 
     * pos にある駒を取る move を生成して action の member を呼び出す
     * @param action たとえば AlwayMoveAction
     * @param piece  これ以外の駒を使う
     */
    template<Player P,class Action>
    void forEachEffectNotBy(Position pos,Piece piece,Action & action) const {
      PieceMask pieceMask=getOnBoardMask(P);
      pieceMask.clearNum(getNum(piece));
      PieceMask effectMask=(PieceMask)getEffect(pos);
      pieceMask=(pieceMask&effectMask);
#ifdef FAST_INT64
      mask_t mask=pieceMask.getMask(0);
      while (mask!=0){
	int num=getOne(mask);
	action.template doAction<P>(State::getPieceOf(num),pos);
      }
#else	
      mask_t mask0=pieceMask.getMask(0);
      while (mask0!=0){
	int num=getOne(mask0);
	action.template doAction<P>(State::getPieceOf(num),pos);
      }
      mask_t mask1=pieceMask.getMask(1);
      while (mask1!=0){
	int num=getOne(mask1)+32;
	action.template doAction<P>(State::getPieceOf(num),pos);
      }
#endif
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
     * @param attackerPiece 攻撃駒
     * @param targetPosition
     */
    bool hasEffectTo(Piece attackerPiece,Position targetPosition) const
    {
      assert(isPiece(attackerPiece) && isOnBoard(targetPosition));
#if 1
      return effects.getEffect(targetPosition).isSet(getNum(attackerPiece));
#else
      NumBitmapEffect effect=effects.getEffect(targetPosition);
      int num=getNum(attackerPiece);
      int index=PieceMask::numToIndex(num);
      int mask=PieceMask::numToMask(num);
#if 1
      if (index!=0)mask|=mask<<8;
#else
      /** 下のコードは条件分岐がないが，呼び出され方次第では遅そうなので
       *  復活させるなら実験してから
       */
      mask|=((mask<<8)&(-index));
#endif
      return (effect.getMask(index) & mask)!=0;
#endif
    }

    template<Player P>
    bool hasEffectBy(Position target) const {
      Piece attackerPiece;
      return hasEffectBy<P>(target, attackerPiece);
    }
    
    /**
     * @param P(template) - 利きをつけている側のプレイヤ
     * @param target - 利きをつけられた場所
     * @param attackerPiece - multiple attackの場合はPIECE_EMPTY
     *        そうでないなら利きをつけている駒を返す
     */
    template<Player P>
    bool hasEffectBy(Position target,Piece& attackerPiece) const {
      attackerPiece=PIECE_EMPTY;
      const PieceMask& pieceMask=getOnBoardMask(P)&effects.getEffect(target);
#ifdef FAST_INT64
      mask_t mask=pieceMask.getMask(0);
      if (mask==(mask_t)0) return false;
      int num=bsf(mask);
      if(mask== PieceMask::numToMask(num)){
	attackerPiece=State::getPieceOf(num);
      }
      return true;
#else
      mask_t mask0=pieceMask.getMask(0);
      mask_t mask1=pieceMask.getMask(1);
      if (mask0!=0){
	if(mask1!=0){
	  return true;
	}
	else{
	  int num=bsf(mask0);
	  if(mask0 == PieceMask::numToMask(num)){
	    attackerPiece=State::getPieceOf(num);
	  }
	  return true;
	}
      }
      else if (mask1!=0){
	int num=bsf(mask1);
	if(mask1==PieceMask::numToMask(num)){
	  attackerPiece=State::getPieceOf(num+32);
	}
	return true;
      }
      else return false;
#endif
    }
    /**
     * 一手前の手が王手かどうか
     * 一つの駒による王手の場合はattckPieceにその駒を入れる
     * 複数の駒による王手の場合はPIECE_EMPTYを入れる
     * @param P(template) - 現在の手番(したがって, 前回のmoveはalt(P))
     */
    template<Player P>
    bool lastMoveIsCheck(Move lastMove,Piece &attackPiece) const{
      return hasEffectBy<PlayerTraits<P>::opponent>
	(getPosition(State::getPieceOf(KingTraits<P>::index)),attackPiece);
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

  template<Player P,typename BaseState>
  struct ApplyDoUndoSimpleMove<P,NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoSimpleMove(state_t& s, 
				 Position from, Position to, int promoteMask,F& func);

    static 
    void prologue(state_t& s, Position from, Position to, int promoteMask,
		  Piece& oldPiece, int& num, 
		  PtypeO& oldPtypeO, PtypeO& newPtypeO)
    {
      oldPiece=s.getPieceAt(from);
      Piece newPiece=promoteWithMask(oldPiece,promoteMask);
      newPiece+=(to-from);
      num=getNum(oldPiece);

      oldPtypeO=getPtypeO(oldPiece);
      newPtypeO=getPtypeO(newPiece);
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
    }
    static 
    void epilogue(state_t& s, Position from, Position to, Piece oldPiece, 
		  int num, PtypeO oldPtypeO, PtypeO newPtypeO)
    {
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
  
  
  template<Player P,typename BaseState>
  template <typename F>
  void ApplyDoUndoSimpleMove<P,NumSimpleEffect<BaseState> >::
  doUndoSimpleMove(state_t& s, 
		   Position from, Position to, int promoteMask,F& func)
  {
    Piece oldPiece;
    int num;
    PtypeO oldPtypeO, newPtypeO;
    prologue(s, from, to, promoteMask, oldPiece, num, oldPtypeO, newPtypeO);

    if (promoteMask!=0 && num < PtypeTraits<PAWN>::indexLimit)
      {
	s.clearPawn(P,from);
	s.changeTurn();
	func(to);
	s.changeTurn();
	s.setPawn(P,from);
      }
    else
      {
	s.changeTurn();
	func(to);
	s.changeTurn();
      }

    epilogue(s, from, to, oldPiece, num, oldPtypeO, newPtypeO);
  }

  template<Player P,typename BaseState>
  struct ApplyDoUndoDropMove<P,NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoDropMove(state_t& s, 
			       Position to, Ptype ptype,F func);
    static 
    void prologue(state_t& s, Position to, Ptype ptype,
		  Piece& oldPiece, int& num, PtypeO& ptypeO, 
		  int& numIndex, int& numLow)
    {
#ifdef FAST_INT64
      numIndex=0;
#else
      numIndex=ptypeTable.getIndex(ptype);
#endif
      const mask_t ownMochigoma=
	s.getOffBoardMask(P).getMask(numIndex) & ptypeTable.getMaskLow(ptype);
      assert(ownMochigoma!=0);
      numLow = bsf(ownMochigoma);
      num = numLow|(numIndex<<5);
      oldPiece=s.getPieceOf(num);
      Piece newPiece=oldPiece;
      newPiece+=to-OFFBOARD;
      ptypeO=getPtypeO(newPiece);
      s.setPieceOf(num,newPiece);
      s.effects.xorEffect(s,ptypeO,to,num);
      s.setBoard(to,newPiece);
      s.effects.xorBlockAt(s,to,ptypeO);
      s.getOffBoardMask(P).xorMask(numIndex,PieceMask::numToMask(numLow));
      s.getOnBoardMask(P).xorMask(numIndex,PieceMask::numToMask(numLow));
    }

    static 
    void epilogue(state_t& s, Position to, Piece oldPiece, 
		  int num, PtypeO ptypeO, int numIndex, int numLow)
    {
      s.getOffBoardMask(P).xorMask(numIndex,PieceMask::numToMask(numLow));
      s.getOnBoardMask(P).xorMask(numIndex,PieceMask::numToMask(numLow));
      s.setBoard(to,PIECE_EMPTY);
      s.effects.xorEffect(s,ptypeO,to,num);
      s.effects.xorBlockAt(s,to,ptypeO);
      s.setPieceOf(num,oldPiece);
    }
  };
  
  template<Player P,typename BaseState>
  template <typename F>
  void ApplyDoUndoDropMove<P,NumSimpleEffect<BaseState> >::
  doUndoDropMove(state_t& s, 
		 Position to, Ptype ptype,F func)
  {
    Piece oldPiece;
    PtypeO ptypeO;
    int num, numIndex, numLow;
    prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numLow);

    if (ptype==PAWN)
      {
	s.setPawn(P,to);
	s.changeTurn();
	func(to);
	s.changeTurn();
	s.clearPawn(P,to);
      }
    else
      {
	s.changeTurn();
	func(to);
	s.changeTurn();
      }
    epilogue(s, to, oldPiece, num, ptypeO, numIndex, numLow);
    
  }

  template<Player P,typename BaseState>
  struct ApplyDoUndoCaptureMove<P,NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoCaptureMove(state_t& s, Position from,Position to, 
				  Piece target, int promoteMask,F func);
    static
    void prologue(state_t& s, Position from, Position to, Piece target, 
		  int promoteMask,
		  Piece& oldPiece, PtypeO& oldPtypeO, PtypeO& capturePtypeO, 
		  PtypeO& newPtypeO, int& num0, int& num1, 
		  int& num1Index, mask_t& num1Mask)
    {
      num1=getNum(target);
      num1Index=PieceMask::numToIndex(num1);
      num1Mask=PieceMask::numToMask(num1);
      s.getOnBoardMask(PlayerTraits<P>::opponent).xorMask(num1Index,num1Mask);
      s.getOffBoardMask(P).xorMask(num1Index,num1Mask);
      oldPiece=s.getPieceAt(from);
      Piece newPiece=promoteWithMask(oldPiece,promoteMask);
      newPiece+=(to-from);
      num0=getNum(oldPiece);
      s.setPieceOf(num0,newPiece);
      s.setPieceOf(num1,captured(target));
      
      oldPtypeO=getPtypeO(oldPiece);
      newPtypeO=getPtypeO(newPiece);
      capturePtypeO=getPtypeO(target);
      s.effects.xorEffect(s,capturePtypeO,to,num1);
      s.effects.xorEffect(s,oldPtypeO,from,num0);
      s.setBoard(to,newPiece);
      s.effects.xorBlockAt(s,to,capturePtypeO);
      s.effects.xorBlockAt(s,to,newPtypeO);
      s.setBoard(from,PIECE_EMPTY);
      s.effects.xorBlockAt(s,from,oldPtypeO);
      s.effects.xorEffect(s,newPtypeO,to,num0);
    }
    static
    void epilogue(state_t& s, Position from, Position to, Piece target, 
		  Piece oldPiece, PtypeO oldPtypeO, PtypeO capturePtypeO, 
		  PtypeO newPtypeO, int num0, int num1, 
		  int num1Index, mask_t num1Mask)
    {
      s.getOffBoardMask(P).xorMask(num1Index,num1Mask);
      s.getOnBoardMask(PlayerTraits<P>::opponent).xorMask(num1Index,num1Mask);
      s.setPieceOf(num0,oldPiece);
      s.setPieceOf(num1,target);
      s.effects.xorEffect(s,newPtypeO,to,num0);
      s.effects.xorEffect(s,capturePtypeO,to,num1);
      s.setBoard(from,oldPiece);
      s.effects.xorBlockAt(s,from,oldPtypeO);
      s.setBoard(to,target);
      s.effects.xorBlockAt(s,to,newPtypeO);
      s.effects.xorBlockAt(s,to,capturePtypeO);
      s.effects.xorEffect(s,oldPtypeO,from,num0);
    }
    
  };
  
  template<Player P,typename BaseState>
  template <typename F>
  void ApplyDoUndoCaptureMove<P,NumSimpleEffect<BaseState> >::
  doUndoCaptureMove(state_t& s, Position from,Position to, Piece target, 
		    int promoteMask,F func)
  {
    Piece oldPiece;
    PtypeO oldPtypeO, capturePtypeO, newPtypeO;
    int num0, num1, num1Index;
    mask_t num1Mask;
    prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
	     capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask);

    s.changeTurn();
    const Ptype capturePtype=getPtype(target);
    if (capturePtype==PAWN)
      {
	s.clearPawn(PlayerTraits<P>::opponent,to);
	if (promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
	  {
	    s.clearPawn(P,from);
	    func(to);
	    s.setPawn(P,from);
	  }
	else
	  {
	    func(to);
	  }
	s.setPawn(PlayerTraits<P>::opponent,to);
      }
    else if (promoteMask!=0 && num0<PtypeTraits<PAWN>::indexLimit)
      {
	s.clearPawn(P,from);
	func(to);
	s.setPawn(P,from);
      }
    else
      {
	func(to);
      }
    s.changeTurn();

    epilogue(s, from, to, target, oldPiece, oldPtypeO, capturePtypeO, newPtypeO, 
	     num0, num1, num1Index,num1Mask);
  }

}
#endif // _NUM_SIMPLE_EFFECT_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
