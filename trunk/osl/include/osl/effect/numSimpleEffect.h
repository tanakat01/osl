#ifndef _NUM_SIMPLE_EFFECT_H
#define _NUM_SIMPLE_EFFECT_H

#include "osl/effect/numBitmapEffect.h"
#include "osl/misc/carray.h"
#include "osl/apply_move/doUndoMoveLockForward.h"
#include "osl/apply_move/applyDoUndoXMove.h"
#include "osl/ptype.h"
#include "osl/piece.h"

#include <boost/static_assert.hpp>

namespace osl 
{
  namespace state
  {
    class SimpleState;
  }
  namespace effect
  {
  template<class State>
  class NumSimpleEffectTable;
  template<class State>
  bool operator==(const NumSimpleEffectTable<State>&,const NumSimpleEffectTable<State>&);
  template<class State>
  std::ostream& operator<<(std::ostream&, const NumSimpleEffectTable<State>&);


  struct NumSimpleEffectUtil
  {
    static const mask_t longEffectMask() {
#if OSL_WORDSIZE == 64
      return mask_t::makeDirect(0xff0000000000uLL);
#elif OSL_WORDSIZE == 32
      return mask_t::makeDirect(0xff00u);
#endif  
    }
#if OSL_WORDSIZE == 64
    static const int longToNumOffset=-8;
#elif OSL_WORDSIZE == 32
    static const int longToNumOffset=32-8;
#endif
    static const mask_t makeLongMask(int num)
    {
      return mask_t::makeDirect(0x101) << PieceMask::numToOffset(num);
    }
  };
  /**
   * 局面全体の利きデータ.
   */
  template<class State>
  class NumSimpleEffectTable
  {
  protected:
    CArray<NumBitmapEffect, Position::SIZE> effects;
  public:
    template<Player P,Ptype T,Direction Dir>
    void xorEffectShort(Position pos,int num)
    {
      if ((PtypeTraits<T>::moveMask & DirectionTraits<Dir>::mask)!=0)
      {
	const Position target = pos+DirectionPlayerTraits<Dir,P>::offset();
	effects[target.index()].flip(num);
      }
    }
    /** このDirectionは黒にとってのdirection */
    template<Player P,Ptype T,Direction Dir>
    void xorEffectLong(const State& state,Position pos,int num)
    {
      if ((PtypeTraits<T>::moveMask & DirectionTraits<DirectionPlayerTraits<Dir,P>::directionByBlack>::mask)!=0)
      {

	Offset offset=DirectionPlayerTraits<Dir,BLACK>::offset();
	assert(!offset.zero());

	mask_t longMask=NumSimpleEffectUtil::makeLongMask(num);
	for (;;)
	{
	  pos=pos+offset;
	  effects[pos.index()].xorMask(1,longMask);
	  if (! state.getPieceAt(pos).isEmpty()) break;
	}
      }
    }
    template<Player P,Ptype T>
    void xorEffectBy(const State& state,Position pos,int num);
    void xorEffect(const State& state,PtypeO ptypeo,Position pos,int num);
    void xorEffect(const State& state,Piece p)
    {
      xorEffect(state,p.ptypeO(),p.position(),p.number());
    }
    void init(const State& state);
    NumSimpleEffectTable(const State& state)
    {
      init(state);
    }
    const NumBitmapEffect getEffect(Position pos) const
    {
      return effects[pos.index()];
    }
    /**
     * posに駒を設置/削除して長い利きをブロック/延長する際の利きデータの更新.
     * xorなのでposに元々駒があって，取り除く時にも呼び出せる．
     * @param state - 局面の状態 posに駒を置く前でも後でもよい
     * @param pos - 変化する位置
     */
    void xorBlockAt(const State& state,Position pos);
    friend bool operator== <>(const NumSimpleEffectTable& et1,const NumSimpleEffectTable& et2);
  };

  template<class State>
  inline bool operator!=(const NumSimpleEffectTable<State>& et1,const NumSimpleEffectTable<State>& et2)
  {
    return !(et1==et2);
  }

  template<class State>
  class NumSimpleEffect;
  template<class State>
  bool operator==(const NumSimpleEffect<State>& st1, const NumSimpleEffect<State>& st2);

  /**
   * 利きを持つ局面
   * - effects (NumSimpleEffectTable) 利き
   * - onBoardMask (PieceMask) 盤上にある駒
   */
  template<class State>
  class NumSimpleEffect: public State
  {
  public:
    /** 継承したクラスから effect を実装した先祖を取り出すために使用する */
    typedef NumSimpleEffect<State> effect_state_t;
  private:
    NumSimpleEffectTable<typename State::simple_state_t> effects;
    CArray<PieceMask,2> onBoardMask;

    friend bool operator==<>(const NumSimpleEffect& st1,
			     const NumSimpleEffect& st2);
    typedef NumSimpleEffect state_t;
    friend class apply_move::ApplyDoUndoSimpleMove<BLACK,NumSimpleEffect>;
    friend class apply_move::ApplyDoUndoCaptureMove<BLACK,NumSimpleEffect>;
    friend class apply_move::ApplyDoUndoDropMove<BLACK,NumSimpleEffect>;
    friend class apply_move::ApplyDoUndoSimpleMove<WHITE,NumSimpleEffect>;
    friend class apply_move::ApplyDoUndoCaptureMove<WHITE,NumSimpleEffect>;
    friend class apply_move::ApplyDoUndoDropMove<WHITE,NumSimpleEffect>;
    PieceMask& getOnBoardMask(Player p) {
      return onBoardMask[playerToIndex(p)];
    }
  public:
    const PieceMask& getOnBoardMask(Player p) const {
      return onBoardMask[playerToIndex(p)];
    }
    bool isOnBoardNum(int num) const
    {
      return getOnBoardMask(BLACK).test(num) ||
	getOnBoardMask(WHITE).test(num);
    }

    Piece getPieceOf(int num) const
    {
      return State::getPieceOf(num);
    }
    /** T は isBasic でなくても動くが unpromote(T) の結果と同じ.
     * 64bit版も問題ないはず
     */ 
    template<Player P,Ptype T,typename F>
    void forEachOnBoard(F& func) const {
      mask_t onMask=getOnBoardMask(P).getMask(PtypeFuns<T>::indexNum) 
	& mask_t::makeDirect(PtypeFuns<T>::indexMask);
    
      while (onMask.any())
      {
	int num=onMask.takeOneBit()+((PtypeFuns<T>::indexNum)<<5);
	Piece p = getPieceOf(num);
	func(p);
      }
    }

    explicit NumSimpleEffect(const state::SimpleState& st);
    NumBitmapEffect getEffect(Position pos) const
    {
      return effects.getEffect(pos);
    }
    bool isConsistent(bool showError) const;
    // move methods
    void doSimpleMove(Position from, Position to, int promoteMask);
    void doDropMove(Position to,Ptype ptype);
    void doCaptureMove(Position from, Position to, Piece target,int promoteMask);
    /**
     * あるマスにあるDirectionでの長い利きがあるかどうか.
     * 64bit版対応済み
     */
    template<Direction Dir,Player P>
    bool hasEffectDir(Position to) const {
      BOOST_STATIC_ASSERT( (DirectionTraits<Dir>::isLong) );
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask_t mask1=onBoardMask.getMask(1);
      mask1 &= ((PtypeDirectionTraits<LANCE,Dir>::canMove 
		 ? mask_t::makeDirect(PtypeFuns<LANCE>::indexMask) 
		 : mask_t::makeDirect(0)) 
		| (PtypeDirectionTraits<BISHOP,Dir>::canMove 
		   ?  mask_t::makeDirect(PtypeFuns<BISHOP>::indexMask) 
		   :  mask_t::makeDirect(0))
		| (PtypeDirectionTraits<ROOK,Dir>::canMove 
		   ? mask_t::makeDirect(PtypeFuns<ROOK>::indexMask)
		   : mask_t::makeDirect(0)));
      mask1 <<= 8;
      // 短い利きを排除
      mask1&=getEffect(to).getMask(1)& NumSimpleEffectUtil::longEffectMask();
      while (mask1.any())
      {
	int num=mask1.takeOneBit()+NumSimpleEffectUtil::longToNumOffset;
	Position from = getPieceOf(num).position();
	Direction dir=Board_Table.getLongDirection<BLACK>(Offset32(to,from));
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
      assert(target.isOnBoard());
      return !(getOnBoardMask(player)&getEffect(target)).none();
    }


    /** 
     * @param player 攻撃側
     * @param piece 攻撃側の駒
     * @param target 対象のマス
     */
    bool hasEffectNotBy(Player player,Piece piece,Position target) const {
      assert(piece.owner()==player);
      PieceMask onBoardMask=getOnBoardMask(player);
      int num=piece.number();
      onBoardMask.reset(num);
      return (onBoardMask&getEffect(target)).any();
    }
    /** 
     * 二つ以上の駒から利きがある.
     * そもそも利きがあない場合も呼ばれる
     * @param player 攻撃側
     * @param target 対象のマス
     */
    bool hasMultipleEffectBy(Player player,Position target) const 
    {
      PieceMask effectMask=getOnBoardMask(player)&getEffect(target);
      return effectMask.hasMultipleBit();
    }

    /** 
     * 駒attack が target に利きを持つか
     * @param target 対象のマス
     */
    bool hasEffectByPiece(Piece attack, Position target) const 
    {
      assert(target.isOnBoard());
      return getEffect(target).test(attack.number());
    }
    /**
     * 利きの数を2まで数える
     * @return 0,1,2 (2の場合は2以上)
     */
    int countEffect2(Player player,Position target) const 
    {
      assert(target.isOnBoard());
      const PieceMask pieces
	= getOnBoardMask(player) & getEffect(target);
      return pieces.countBit2();
    }
    /**
     * 利きの数を数える. 余り速くない．
     * targetが盤をはみ出してはいけない
     */
    int countEffect(Player player,Position target) const 
    {
      assert(target.isOnBoard());
      const PieceMask pieces
	= getOnBoardMask(player) & getEffect(target);
      return pieces.countBit();
    }
  private:
    int countKingEffect(Player P, PieceMask pieces) const 
    {
      if (pieces.test(PtypeTable::getKingIndex(P)))
	return pieces.countBit2();
      return pieces.none() ? 0 : 2;
    }
  public:
    /**
     * 玉の利きの有無とそれ以外の駒の利きを2まで数える
     * @return 0 なにも利きなし, 1 玉の利きのみ, 2 それ以外の利きが1つ以上あり
     */
    int countKingEffect(Player P, Position target) const 
    {
      assert(target.isOnBoard());
      const PieceMask pieces
	= getOnBoardMask(P) & getEffect(target);
      return countKingEffect(P, pieces);
    }
    int countKingEffect(Player P, Position target, PieceMask dont_use) const 
    {
      assert(target.isOnBoard());
      PieceMask pieces = getOnBoardMask(P);
      pieces ^= dont_use;
      return countKingEffect(P, pieces & getEffect(target));
    }
    /**
     * 利きがある時に1つだけpieceを返す．
     * ない時はPiece::EMPTY()を返す
     * @param P(template) 攻撃側
     * @param p ターゲットの位置
     */
    template<Player P> 
    Piece hasEffectPiece(Position p) const
    {
      assert(p.isOnBoard());
#if OSL_WORDSIZE == 64
      const PieceMask pieceMask=getOnBoardMask(P)&getEffect(p);
      if (pieceMask.none()) return Piece::EMPTY();
      return getPieceOf(pieceMask.getMask(0).bsf());
#elif OSL_WORDSIZE == 32
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask_t mask0=onBoardMask.getMask(0);
      NumBitmapEffect effect=getEffect(p);
      mask0&=effect.getMask(0);
      if (mask0.any())
      {
	return getPieceOf(mask0.bsf());
      }
      else{
	mask_t mask1=effect.getMask(1);
	mask1|=(mask1>>8);
	mask1&=onBoardMask.getMask(1);
	if (mask1.any())
	{
	  int num=mask1.bsf()+32;
	  assert(32<=num && num<=39);
	  return getPieceOf(num);
	}
	else{
	  return Piece::EMPTY();
	}
      }
#endif
    }
    Piece hasEffectPiece(Player pl,Position pos) const
    {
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
      mask&=mask_t::makeDirect(PtypeFuns<Type>::indexMask);
      const PieceMask& onBoardMask=getOnBoardMask(P);
      mask&=onBoardMask.getMask(PtypeFuns<Type>::indexNum);
      while (mask.any())
      {
	int num=mask.takeOneBit()+(PtypeFuns<Type>::indexNum<<5);
	action.template doActionPtype<P,Type>(getPieceOf(num),pos);
      }
    }

    /** 
     * pos にある駒を取る move を生成して action の member を呼び出す.
     * @param action たとえば AlwayMoveAction
     */
    template<Player P,class Action>
    void forEachEffect(Position pos,Action & action) const
    {
      const PieceMask pieceMask=getOnBoardMask(P)&getEffect(pos);
#if OSL_WORDSIZE == 64
      mask_t mask=pieceMask.getMask(0);
      while (mask.any())
      {
	const int num=mask.takeOneBit();
	action.template doAction<P>(getPieceOf(num),pos);
      }
#elif OSL_WORDSIZE == 32
      mask_t mask0=pieceMask.getMask(0);
      while (mask0.any())
      {
	const int num=mask0.takeOneBit();
	action.template doAction<P>(getPieceOf(num),pos);
      }
      mask_t mask1=pieceMask.getMask(1);
      while (mask1.any())
      {
	const int num=mask1.takeOneBit()+32;
	action.template doAction<P>(getPieceOf(num),pos);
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
      pieceMask.reset(piece.number());
      PieceMask effectMask=(PieceMask)getEffect(pos);
      pieceMask=(pieceMask&effectMask);
#if OSL_WORDSIZE == 64
      mask_t mask=pieceMask.getMask(0);
      while (mask.any())
      {
	int num=mask.takeOneBit();
	action.template doAction<P>(getPieceOf(num),pos);
      }
#elif OSL_WORDSIZE == 32
      mask_t mask0=pieceMask.getMask(0);
      while (mask0.any())
      {
	int num=mask0.takeOneBit();
	action.template doAction<P>(getPieceOf(num),pos);
      }
      mask_t mask1=pieceMask.getMask(1);
      while (mask1.any())
      {
	int num=mask1.takeOneBit()+32;
	action.template doAction<P>(getPieceOf(num),pos);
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
     * attackerPieceがtargetPositionに利きを持つかどうか.
     * targetPositionは空白でも良い
     * @param attackerPiece 攻撃駒
     * @param targetPosition
     */
    bool hasEffectTo(Piece attackerPiece,Position targetPosition) const
    {
      assert(attackerPiece.isPiece() && targetPosition.isOnBoard());
      return getEffect(targetPosition).test(attackerPiece.number());
    }

    template<Player P>
    bool hasEffectBy(Position target) const {
      Piece attackerPiece;
      return hasEffectBy<P>(target, attackerPiece);
    }
    
    bool hasEffectBy(Player P, Position target,Piece& attackerPiece) const 
    {
      if (P == BLACK)
	return hasEffectBy<BLACK>(target, attackerPiece);
      else
	return hasEffectBy<WHITE>(target, attackerPiece);
    }
    /**
     * @param P(template) - 利きをつけている側のプレイヤ
     * @param target - 利きをつけられた場所
     * @param attackerPiece - multiple attackの場合はPiece::EMPTY()
     *        そうでないなら利きをつけている駒を返す
     */
    template<Player P>
    bool hasEffectBy(Position target,Piece& attackerPiece) const {
      attackerPiece=Piece::EMPTY();
      const PieceMask& pieceMask=getOnBoardMask(P)&getEffect(target);
#if OSL_WORDSIZE == 64
      mask_t mask=pieceMask.getMask(0);
      if (mask.none()) return false;
      /**
       * mask|=0x8000000000000000ll;
       * if((mask&(mask-1))!=0x8000000000000000ll) なら1つのif文で済む
       */
      if (mask.hasMultipleBit())
	return true;
      int num=mask.bsf();
      attackerPiece=getPieceOf(num);
      return true;
#elif OSL_WORDSIZE == 32
      mask_t mask0=pieceMask.getMask(0);
      mask_t mask1=pieceMask.getMask(1);
      if (mask0.any())
      {
	if (mask1.any())
	  return true;
	int num=mask0.bsf();
	if (mask0 == PieceMask::numToMask(num))
	  attackerPiece=getPieceOf(num);
	return true;
      }
      else if (mask1.any())
      {
	int num=mask1.bsf();
	if (mask1==PieceMask::numToMask(num))
	  attackerPiece=getPieceOf(num+32);
	return true;
      }
      else 
	return false;
#endif
    }
    /**
     * 一手前の手が王手かどうか
     * 一つの駒による王手の場合はattckPieceにその駒を入れる
     * 複数の駒による王手の場合はPiece::EMPTY()を入れる
     * @param P(template) - 現在の手番(したがって, 前回のmoveはalt(P))
     */
    template<Player P>
    bool lastMoveIsCheck(Move /*last_move*/,  Piece& attack_piece) const
    {
      return hasEffectBy<PlayerTraits<P>::opponent>
	(getPieceOf(KingTraits<P>::index).position(),attack_piece);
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
			 const NumSimpleEffect<State>& s2)
  {
    return !(s1==s2);
  }  
} // namespace effect
  using effect::NumSimpleEffect;

  namespace apply_move
  {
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
      Piece newPiece=oldPiece.promoteWithMask(promoteMask);
      newPiece+=(to-from);
      num=oldPiece.number();

      oldPtypeO=oldPiece.ptypeO();
      newPtypeO=newPiece.ptypeO();
      // 自分自身の効きを外す
      s.setPieceOf(num,newPiece);
      s.effects.xorEffect(s,oldPtypeO,from,num);
      // 自分自身がブロックしていたpromoteの延長
      // あるいは自分自身のブロック
      s.setBoard(to,newPiece);
      s.effects.xorBlockAt(s,to);
      s.setBoard(from,Piece::EMPTY());
      s.effects.xorBlockAt(s,from);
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
      s.effects.xorBlockAt(s,from);
      s.setBoard(to,Piece::EMPTY());
      s.effects.xorBlockAt(s,to);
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
			       Position to, Ptype ptype,F& func);
    static 
    void prologue(state_t& s, Position to, Ptype ptype,
		  Piece& oldPiece, int& num, PtypeO& ptypeO, 
		  int& numIndex, mask_t& numMask)
    {
#if OSL_WORDSIZE == 64
      numIndex=0;
#elif OSL_WORDSIZE == 32
      numIndex=Ptype_Table.getIndex(ptype);
#endif
      const mask_t ownMochigoma=
	s.standMask(P).getMask(numIndex) & Ptype_Table.getMaskLow(ptype);
      assert(ownMochigoma.any());
      numMask=ownMochigoma.lowestBit();
      int numLow = ownMochigoma.bsf();
      num = numLow|(numIndex<<5);
      oldPiece=s.getPieceOf(num);
      Piece newPiece=oldPiece;
      newPiece+=to-Position::STAND();
      ptypeO=newPiece.ptypeO();
      s.setPieceOf(num,newPiece);
      s.effects.xorEffect(s,ptypeO,to,num);
      s.setBoard(to,newPiece);
      s.effects.xorBlockAt(s,to);
      s.standMask(P).xorMask(numIndex,numMask);
      s.getOnBoardMask(P).xorMask(numIndex,numMask);
    }

    static 
    void epilogue(state_t& s, Position to, Piece oldPiece, 
		  int num, PtypeO ptypeO, int numIndex, mask_t numMask)
    {
      s.standMask(P).xorMask(numIndex,numMask);
      s.getOnBoardMask(P).xorMask(numIndex,numMask);
      s.setBoard(to,Piece::EMPTY());
      s.effects.xorEffect(s,ptypeO,to,num);
      s.effects.xorBlockAt(s,to);
      s.setPieceOf(num,oldPiece);
    }
  };
  
  template<Player P,typename BaseState>
  template <typename F>
  void ApplyDoUndoDropMove<P,NumSimpleEffect<BaseState> >::
  doUndoDropMove(state_t& s, 
		 Position to, Ptype ptype,F& func)
  {
    Piece oldPiece;
    PtypeO ptypeO;
    int num, numIndex;
    mask_t numMask;
    prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numMask);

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
    epilogue(s, to, oldPiece, num, ptypeO, numIndex, numMask);
    
  }

  template<Player P,typename BaseState>
  struct ApplyDoUndoCaptureMove<P,NumSimpleEffect<BaseState> >
  {
    typedef NumSimpleEffect<BaseState> state_t;
    template <typename F>
    static void doUndoCaptureMove(state_t& s, Position from,Position to, 
				  Piece target, int promoteMask,F& func);
    static
    void prologue(state_t& s, Position from, Position to, Piece target, 
		  int promoteMask,
		  Piece& oldPiece, PtypeO& oldPtypeO, PtypeO& capturePtypeO, 
		  PtypeO& newPtypeO, int& num0, int& num1, 
		  int& num1Index, mask_t& num1Mask)
    {
      num1=target.number();
      num1Index=PieceMask::numToIndex(num1);
      num1Mask=PieceMask::numToMask(num1);
      s.getOnBoardMask(PlayerTraits<P>::opponent).xorMask(num1Index,num1Mask);
      s.standMask(P).xorMask(num1Index,num1Mask);
      oldPiece=s.getPieceAt(from);
      Piece newPiece=oldPiece.promoteWithMask(promoteMask);
      newPiece+=(to-from);
      num0=oldPiece.number();
      s.setPieceOf(num0,newPiece);
      s.setPieceOf(num1,target.captured());
      
      oldPtypeO=oldPiece.ptypeO();
      newPtypeO=newPiece.ptypeO();
      capturePtypeO=target.ptypeO();
      s.effects.xorEffect(s,capturePtypeO,to,num1);
      s.effects.xorEffect(s,oldPtypeO,from,num0);
      s.setBoard(to,newPiece);
      s.effects.xorBlockAt(s,to);
      s.effects.xorBlockAt(s,to);
      s.setBoard(from,Piece::EMPTY());
      s.effects.xorBlockAt(s,from);
      s.effects.xorEffect(s,newPtypeO,to,num0);
    }
    static
    void epilogue(state_t& s, Position from, Position to, Piece target, 
		  Piece oldPiece, PtypeO oldPtypeO, PtypeO capturePtypeO, 
		  PtypeO newPtypeO, int num0, int num1, 
		  int num1Index, mask_t num1Mask)
    {
      s.standMask(P).xorMask(num1Index,num1Mask);
      s.getOnBoardMask(PlayerTraits<P>::opponent).xorMask(num1Index,num1Mask);
      s.setPieceOf(num0,oldPiece);
      s.setPieceOf(num1,target);
      s.effects.xorEffect(s,newPtypeO,to,num0);
      s.effects.xorEffect(s,capturePtypeO,to,num1);
      s.setBoard(from,oldPiece);
      s.effects.xorBlockAt(s,from);
      s.setBoard(to,target);
      s.effects.xorBlockAt(s,to);
      s.effects.xorBlockAt(s,to);
      s.effects.xorEffect(s,oldPtypeO,from,num0);
    }
    
  };
  
  template<Player P,typename BaseState>
  template <typename F>
  void ApplyDoUndoCaptureMove<P,NumSimpleEffect<BaseState> >::
  doUndoCaptureMove(state_t& s, Position from,Position to, Piece target, 
		    int promoteMask,F& func)
  {
    Piece oldPiece;
    PtypeO oldPtypeO, capturePtypeO, newPtypeO;
    int num0, num1, num1Index;
    mask_t num1Mask;
    prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
	     capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask);

    s.changeTurn();
    const Ptype capturePtype=target.ptype();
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

  template <class BaseState>
  class DoUndoMoveLockSimple<NumSimpleEffect<BaseState> >;
  template <class BaseState>
  class DoUndoMoveLockDrop<NumSimpleEffect<BaseState> >;
  template <class BaseState>
  class DoUndoMoveLockCapture<NumSimpleEffect<BaseState> >;
    
  } // namespace apply_move

} // namespace osl
#endif // _NUM_SIMPLE_EFFECT_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
