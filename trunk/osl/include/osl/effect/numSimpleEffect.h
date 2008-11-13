#ifndef _NUM_SIMPLE_EFFECT_H
#define _NUM_SIMPLE_EFFECT_H

#include "osl/effect/numBitmapEffect.h"
#include "osl/misc/carray.h"
#include "osl/container/boardMask.h"
#include "osl/apply_move/doUndoMoveLockForward.h"
#include "osl/apply_move/applyDoUndoXMove.h"
#include "osl/piece.h"

#include <boost/static_assert.hpp>

namespace osl 
{
  namespace state
  {
    class SimpleState;
  }
  namespace checkmate
  {
    class King8Info;
  }
  namespace effect
  {
    template<class State>
    class NumSimpleEffectTable;
    template<class State>
    bool operator==(const NumSimpleEffectTable<State>&,const NumSimpleEffectTable<State>&);
    template<class State>
    std::ostream& operator<<(std::ostream&, const NumSimpleEffectTable<State>&);

    /**
     * 局面全体の利きデータ.
     */
    template<class State>
    class NumSimpleEffectTable
    {
    protected:
      CArray<NumBitmapEffect, Position::SIZE> effects;
      CArray<BoardMask,2> changed_effects; // each player
      /** set of pieces whose effect changed by previous move */
      NumBitmapEffect changed_effect_pieces; 
    public:
      /**
       * ある位置からある方向に短い利きがある時に，その方向の利きを更新する.
       * @param P(template) - ある位置にある駒の所有者
       * @param T(template) - ある位置にある駒の種類
       * @param D(template) - 駒の所有者の立場から見た方向
       * @param OP(template) - 利きを足すか，減らすか
       * @param pos - 駒の位置
       * @param num - 駒番号
       */
      template<Player P,Ptype T,Direction Dir,NumBitmapEffect::Op OP,bool UC>
      void doEffectShort(Position pos,int num)
      {
	if ((PtypeTraits<T>::moveMask & DirectionTraits<Dir>::mask)!=0)
	  {
	    const Position target = pos+DirectionPlayerTraits<Dir,P>::offset();
	    if(UC){
	      int posIndex=BoardMask::index(pos);
	      changed_effects[P].set(posIndex+BoardMask::getIndexOffset<Dir,P>());
	    }
	    effects[target.index()].template opEqual<OP>(NumBitmapEffect::makeEffect<P>(num));
	  }
      }
      /**
       * ある位置からある方向に長い利きがある時に，その方向の利きを更新する.
       * @param P(template) - ある位置にある駒の所有者
       * @param T(template) - ある位置にある駒の種類
       * @param D(template) - 黒の立場から見た方向
       * @param OP(template) - 利きを足すか，減らすか
       * @param state - 盤面(動かした後)
       * @param pos - 駒の位置
       * @param num - 駒番号
       */
      template<Player P,Ptype T,Direction Dir,NumBitmapEffect::Op OP,bool UC>
      void doEffectLong(const State& state,Position pos,int num)
      {
	if ((PtypeTraits<T>::moveMask & DirectionTraits<DirectionPlayerTraits<Dir,P>::directionByBlack>::mask)!=0)
	  {

	    int posIndex;
	    if(UC){
	      posIndex=BoardMask::index(pos);
	    }
	    const Offset offset=DirectionPlayerTraits<Dir,BLACK>::offset();
	    assert(!offset.zero());
	    NumBitmapEffect effect=NumBitmapEffect::makeLongEffect<P>(num);

	    for (;;)
	      {
		pos=pos+offset;
		if(UC){
		  posIndex=posIndex+BoardMask::getIndexOffset<Dir,BLACK>();
		  changed_effects[P].set(posIndex);
		}
		effects[pos.index()].template opEqual<OP>(effect);
		// effect内にemptyを含むようにしたら短くなる
		if (! state.getPieceAt(pos).isEmpty()) break;
	      }
	  }
      }
      /**
       * ある種類の駒が持つ利きを更新する.
       * @param P(template) - ある位置にある駒の所有者
       * @param T(template) - ある位置にある駒の種類
       * @param OP(template) - 利きを足すか，減らすか
       * @param state - 盤面(動かした後)
       * @param pos - 駒の位置
       * @param num - 駒番号
       */
      template<Player P,Ptype T,NumBitmapEffect::Op OP,bool UC>
      void doEffectBy(const State& state,Position pos,int num);
      /**
       * ある種類の駒が持つ利きを更新する.
       * @param OP(template) - 利きを足すか，減らすか
       * @param state - 盤面(動かした後)
       * @param ptypeo - 駒の種類
       * @param pos - 駒の位置
       * @param num - 駒番号
       */
      template<NumBitmapEffect::Op OP,bool UC>
      void doEffect(const State& state,PtypeO ptypeo,Position pos,int num);

      /**
       * ある駒が持つ利きを更新する.
       * @param OP(template) - 利きを足すか，減らすか
       * @param state - 盤面(動かした後)
       * @param p - 駒
       */
      template<NumBitmapEffect::Op OP,bool UC>
      void doEffect(const State& state,Piece p)
      {
	doEffect<OP,UC>(state,p.ptypeO(),p.position(),p.number());
      }
      /**
       * 盤面のデータを元に初期化する.
       * @param state - 盤面
       */
      void init(const State& state);
      /**
       * コンストラクタ.
       */
      NumSimpleEffectTable(const State& state)
      {
	init(state);
      }
      /**
       * ある位置の利きデータを取り出す.
       * @param pos - 位置
       */
      const NumBitmapEffect getEffect(Position pos) const
      {
	return effects[pos.index()];
      }
      /**
       * posに駒を設置/削除して長い利きをブロック/延長する際の利きデータの更新.
       * @param OP(template) - 利きを足すか，減らすか
       * @param state - 局面の状態 posに駒を置く前でも後でもよい
       * @param pos - 変化する位置
       */
      template<NumBitmapEffect::Op OP,bool UC>
      void doBlockAt(const State& state,Position pos);
      friend bool operator== <>(const NumSimpleEffectTable& et1,const NumSimpleEffectTable& et2);
      /*
       *
       */
      const BoardMask changedEffects(Player pl) const{
	return changed_effects[pl];
      }
      const NumBitmapEffect changedPieces() const {
	return changed_effect_pieces;
      }
      void setChangedPieces(NumBitmapEffect const& effect) {
	changed_effect_pieces |= effect;
      }
      void clearChangedEffects(){
	changed_effects[0].clear();
	changed_effects[1].clear();
	changed_effect_pieces.resetAll();
      }
      void invalidateChangedEffects(){
	changed_effects[0].invalidate();
	changed_effects[1].invalidate();
	changed_effect_pieces.setAll();
      }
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
      /** 成駒一覧 */
      PieceMask promoted;
      mutable CArray<PieceMask,2> pin_cache;
      mutable CArray<bool,2> valid_pin;
      mutable CArray<unsigned int,2> king8info_cache;
      mutable CArray<bool,2> valid_king8info;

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
	return onBoardMask[p];
      }
    public:
      const PieceMask& getOnBoardMask(Player p) const {
	return onBoardMask[p];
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
      ~NumSimpleEffect();
      
      NumBitmapEffect getEffect(Position pos) const
      {
	return effects.getEffect(pos);
      }
      const BoardMask changedEffects(Player pl) const{
	assert(! effects.changedEffects(pl).isInvalid());
	return effects.changedEffects(pl);
      }
      const BoardMask changedEffects() const{
	BoardMask ret = changedEffects(BLACK);
	return ret |= changedEffects(WHITE);
      }
      const NumBitmapEffect changedPieces() const{
	return effects.changedPieces();
      }
      template <Ptype PTYPE> bool longEffectChanged() const 
      {
	return changedPieces().template hasLong<PTYPE>();
      }
      template <Ptype PTYPE> bool anyEffectChanged() const 
      {
	return changedPieces().template hasAny<PTYPE>();
      }
      const PieceMask& pin(Player king) const
      {
	if (! valid_pin[king])
	  makePin(king);
	return pin_cache[king];
      }
      bool hasValidPin(Player king) const { return valid_pin[king]; }
      const checkmate::King8Info king8Info(Player king) const;
      const PieceMask promotedPieces() const { return promoted; }
    private:
      void makePin(Player king) const;
    public:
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
	mask1&=getEffect(to).getMask(1)& NumBitmapEffect::longEffectMask();
	while (mask1.any())
	  {
	    int num=mask1.takeOneBit()+NumBitmapEffect::longToNumOffset;
	    Position from = getPieceOf(num).position();
	    Direction dir=Board_Table.getLongDirection<BLACK>(Offset32(to,from));
	    if (dir==DirectionPlayerTraits<Dir,P>::directionByBlack)
	      return true;
	  }
	return false;
      }
      /**
       * あるマスにPTYPEの長い利きがあるかどうか.
       */
      template <Ptype PTYPE>
      bool hasEffectLong(Player P, Position to) const {
	BOOST_STATIC_ASSERT( (PTYPE == LANCE || PTYPE == BISHOP || PTYPE == ROOK) );
	const PieceMask& onBoardMask=getOnBoardMask(P);
	mask_t mask1=onBoardMask.getMask(1);
	mask1 &= mask_t::makeDirect(PtypeFuns<PTYPE>::indexMask);
	mask1 <<= 8;
	// 短い利きを排除
	mask1&=getEffect(to).getMask(1)& NumBitmapEffect::longEffectMask();
	return mask1.any();
      }
      /** 
       * 対象とするマスにあるプレイヤーの利きがあるかどうか.
       * @param player 攻撃側
       * @param target 対象のマス
       */
      bool hasEffectBy(Player player,Position target) const {
	assert(target.isOnBoard());
	mask_t mask=getEffect(target).getMask(1);
	mask&=NumBitmapEffect::playerEffectMask(player);
	return !mask.none();
      }


      /** 
       * 対象とするマスにあるプレイヤーの(ただしある駒以外)利きがあるかどうか.
       * 指定した駒の利きがあることが前提.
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
       * そもそも利きがない場合も呼ばれる
       * @param player 攻撃側
       * @param target 対象のマス
       */
      bool hasMultipleEffectBy(Player player,Position target) const 
      {
	mask_t mask=getEffect(target).getMask(1);
	mask&=NumBitmapEffect::playerEffectMask(player);
	return NumBitmapEffect::playerEffect(player).getMask(1) < mask;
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
       * target に ptype の利きがあるか? 成不成を区別しない
       */
      template <Ptype PTYPE>
      bool hasEffectByPtype(Player attack, Position target) const
      {
	mask_t mask=getEffect(target).getMask(PtypeFuns<PTYPE>::indexNum);
	mask&=mask_t::makeDirect(PtypeFuns<PTYPE>::indexMask);
	const PieceMask& onBoardMask=getOnBoardMask(attack);
	mask&=onBoardMask.getMask(PtypeFuns<PTYPE>::indexNum);
	return mask.any();
      }
      /**
       * target に ptype の利きがあるか? 成不成を区別
       */
      template <Ptype PTYPE>
      bool hasEffectByPtypeStrict(Player attack, Position target) const
      {
	mask_t mask=getEffect(target).getMask(PtypeFuns<PTYPE>::indexNum);
	mask&=mask_t::makeDirect(PtypeFuns<PtypeFuns<PTYPE>::basicType>::indexMask);
	const PieceMask& onBoardMask=getOnBoardMask(attack);
	mask&=onBoardMask.getMask(PtypeFuns<PTYPE>::indexNum);
	if (isPromoted(PTYPE)) 
	  mask &= promoted.getMask(PtypeFuns<PTYPE>::indexNum);
	else
	  mask &= ~(promoted.getMask(PtypeFuns<PTYPE>::indexNum));
	return mask.any();
      }
      /** return a piece s.t. owner == attack, ptype == PTYPE, has effect on target.  return Piece::EMPTY() otherwise */
      template <Ptype PTYPE>
      const Piece effectPtype(Player attack, Position target) const
      {
	mask_t mask=getEffect(target).getMask(PtypeFuns<PTYPE>::indexNum);
	mask&=mask_t::makeDirect(PtypeFuns<PTYPE>::indexMask);
	const PieceMask& onBoardMask=getOnBoardMask(attack);
	mask&=onBoardMask.getMask(PtypeFuns<PTYPE>::indexNum);
	if (mask.none())
	  return Piece::EMPTY();
	return getPieceOf(mask.takeOneBit()+PtypeFuns<PTYPE>::indexNum*32);
      }

      /**
       * 利きの数を2まで数える
       * @return 0,1,2 (2の場合は2以上)
       */
      int countEffect2(Player player,Position target) const 
      {
	assert(target.isOnBoard());
	return std::min(2,countEffect(player,target));
      }
      /**
       * 利きの数を数える. 
       * targetが盤をはみ出してはいけない
       */
      int countEffect(Player player,Position target) const 
      {
	assert(target.isOnBoard());
	return getEffect(target).countEffect(player);
      }
      /**
       * 利きの数を数える. 
       * targetが盤をはみ出してはいけない
       * @param pins この駒の利きは数えない
       */
      int countEffect(Player player,Position target, PieceMask pins) const 
      {
	assert(target.isOnBoard());
	const NumBitmapEffect effect = getEffect(target);
	const int all = effect.countEffect(player);
	pins &= effect;
	return all - pins.countBit();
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
       * @param action たとえば AlwaysMoveAction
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
       * pos にある駒を取る move を生成して action の member を呼び出す.
       * @param pin 無視する駒
       * @param action たとえば AlwaysMoveAction
       */
      template<Player P,class Action>
      void forEachEffect(Position pos,Action & action,const PieceMask& pin) const
      {
	PieceMask pieceMask=getOnBoardMask(P)&getEffect(pos);
	pieceMask &= ~pin;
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

      /** 
       * 対象とするマスにあるプレイヤーの利きがあるかどうか.
       * @param player 攻撃側
       * @param target 対象のマス
       */
      template<Player P>
      bool hasEffectBy(Position target) const {
	assert(target.isOnBoard());
	mask_t mask=getEffect(target).getMask(1);
	mask&=NumBitmapEffect::playerEffectMask<P>();
	return !mask.none();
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
      bool isValidMoveByRule(Move move,bool showError) const;
      /**
       * 合法手かどうかを簡単に検査する．局面に依存するチェックのみ．
       * ルール上指せない手である可能性がある場合は，isValidMove を用いる．
       *
       * Pをtemplate引数にできると少しは速くなりそう
       * 局面に依存する検査でも，玉の素抜きや王手を防いでいるか，
       * 千日手，打歩詰かどうかは検査しない．
       * @param showError(template) - falseを返す時には何か表示する.
       * @param move - 手
       */
      template <bool show_error>
      bool isAlmostValidMove(Move move) const;
      bool isAlmostValidMove(Move move,bool show_error=true) const;

    private:
      template<Player P,Ptype Type,class Action,Direction Dir>
      void forEachEffectOfPieceDir(Position, Action&, Int2Type<false>) const {}
      template<Player P,Ptype Type,class Action,Direction Dir>
      void forEachEffectOfPieceDir(Position piecePosition,Action & action,Int2Type<true>) const {
	const Offset offset=DirectionPlayerTraits<Dir,P>::offset();
	action.template doAction<P>(this->getPieceAt(piecePosition),piecePosition+offset);
      }

      template<Player P,Ptype Type,class Action,Direction Dir>
      void forEachEffectOfPieceDir(Position piecePosition,Action & action) const {
	forEachEffectOfPieceDir<P,Type,Action,Dir>(piecePosition,action,Int2Type<(PtypeTraits<Type>::moveMask & DirectionTraits<Dir>::mask)!=0>());
      }
      template<Player P,Ptype Type,class Action,Direction Dir>
      void forEachEffectOfPieceLongDir(Position, Action&, Int2Type<false>) const {}
      template<Player P,Ptype Type,class Action,Direction Dir>
      void forEachEffectOfPieceLongDir(Position piecePosition,Action & action,Int2Type<true>) const {
	Piece piece=this->getPieceAt(piecePosition);
	const Offset offset=DirectionPlayerTraits<Dir,P>::offset();
	assert(offset.intValue() != 35);
	Position pos=piecePosition+offset;
	for (;this->getPieceAt(pos).isEmpty();pos+=offset)
	  action.template doAction<P>(piece,pos);
	action.template doAction<P>(piece,pos);
      }

      template<Player P,Ptype Type,class Action,Direction Dir>
      void forEachEffectOfPieceLongDir(Position piecePosition,Action & action) const {
	forEachEffectOfPieceLongDir<P,Type,Action,Dir>(piecePosition,action,Int2Type<(PtypeTraits<Type>::moveMask & DirectionTraits<Dir>::mask)!=0>());
      }
    public:
      /**
       * piecePositionにある駒によって利きを受けるすべてのposition
       * (空白含む)について
       * actionを実行する
       *
       * SimpleState より移植: ImmediateAddSupportがなければ消せる
       */
      template<Player P,Ptype Type,class Action>
      void forEachEffectOfPiece(Position piecePosition,Action & action) const;
      template<class Action>
      void forEachEffectOfPiece(Piece piece,Action & action) const;

      /**
       * attackerにptypeoの駒がいると仮定した場合にtargetに利きがあるかどうか
       * を stateをupdateしないで確かめる.
       * targetPositionは空白でも良い
       * 盤上の駒を動かす事を検討しているときはに，
       * 自分自身の陰に入って利かないと見なされることがある
       */
      bool hasEffectFromTo(PtypeO ptypeo,Position attacker,
			   Position target) const
      {
	Offset32 offset32=Offset32(target,attacker);
	EffectContent effect=Ptype_Table.getEffect(ptypeo,offset32);
	if (! effect.hasEffect()) 
	  return false;
	if (effect.hasUnblockableEffect())
	  return true;
	assert(Board_Table.getShortOffset(offset32) == effect.offset());
	return this->isEmptyBetween(attacker,target,effect.offset());
      }
      /**
       * @param P(template) - 攻撃側
       * @param pos - 対象のマス
       * @param action - 実行するもの
       */
      template<Player P,class Action,bool checkDone,class PositionCheck>
      void forEachEffectWithCheck(Position pos,Action & action,PositionCheck const& positionCheck) const;
      /**
       * 
       */
      template<Player P>
      bool hasEffectByWithRemove(Position target,Position removed) const;
    
      bool hasEffectByWithRemove(Player player, Position target,Position removed) const{
	if (player==BLACK)
	  return hasEffectByWithRemove<BLACK>(target,removed);
	else
	  return hasEffectByWithRemove<WHITE>(target,removed);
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
  using effect::NumBitmapEffect;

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
		    PtypeO& oldPtypeO, PtypeO& new_ptypeo,
		    CArray<PieceMask,2>& pin_backup,
		    CArray<bool,2>& valid_pin_backup,
		    PieceMask& promoted_backup)
      {
	pin_backup = s.pin_cache;
	valid_pin_backup = s.valid_pin;

	oldPiece=s.getPieceAt(from);
	Piece newPiece=oldPiece.promoteWithMask(promoteMask);
	newPiece+=(to-from);
	num=oldPiece.number();

	oldPtypeO=oldPiece.ptypeO();
	new_ptypeo=newPiece.ptypeO();
	// 自分自身の効きを外す
	s.setPieceOf(num,newPiece);
	s.effects.clearChangedEffects();
	s.effects.template doEffect<NumBitmapEffect::Sub,true>(s,oldPtypeO,from,num);
	// 自分自身がブロックしていたpromote?の延長
	// あるいは自分自身のブロック
	s.setBoard(to,newPiece);
	s.effects.template doBlockAt<NumBitmapEffect::Sub,true>(s,to);
	s.setBoard(from,Piece::EMPTY());
	s.effects.template doBlockAt<NumBitmapEffect::Add,true>(s,from);
	s.effects.template doEffect<NumBitmapEffect::Add,true>(s,new_ptypeo,to,num);

	const CArray<Position,2> kings = {{ 
	    s.getKingPosition(P), s.getKingPosition(alt(P))
	  }};
	if (oldPtypeO == newPtypeO(P,KING)
	    || ! Board_Table.getShortOffsetNotKnight(Offset32(kings[0], to)).zero()
	    || ! Board_Table.getShortOffsetNotKnight(Offset32(kings[0], from)).zero())
	  s.valid_pin[P] = false;
	if (! Board_Table.getShortOffsetNotKnight(Offset32(kings[1], to)).zero()
	    || ! Board_Table.getShortOffsetNotKnight(Offset32(kings[1], from)).zero())
	  s.valid_pin[alt(P)] = false;
	s.valid_king8info[P] = s.valid_king8info[alt(P)] = false;
	promoted_backup = s.promoted;
	if (promoteMask)
	  s.promoted.set(num);
      }
      static 
      void epilogue(state_t& s, Position from, Position to, Piece oldPiece, 
		    int num, PtypeO oldPtypeO, PtypeO newPtypeO,
		    const CArray<PieceMask,2>& pin_backup,
		    const CArray<bool,2>& valid_pin_backup,
		    const PieceMask& promoted_backup)
      {
	s.setPieceOf(num,oldPiece);
	s.effects.template doEffect<NumBitmapEffect::Sub,false>(s,newPtypeO,to,num);
	s.setBoard(from,oldPiece);
	s.effects.template doBlockAt<NumBitmapEffect::Sub,false>(s,from);
	s.setBoard(to,Piece::EMPTY());
	s.effects.template doBlockAt<NumBitmapEffect::Add,false>(s,to);
	s.effects.template doEffect<NumBitmapEffect::Add,false>(s,oldPtypeO,from,num);
	s.effects.invalidateChangedEffects();
	s.valid_king8info[P] = s.valid_king8info[alt(P)] = false;
	s.pin_cache = pin_backup;
	s.valid_pin = valid_pin_backup;
	s.promoted = promoted_backup;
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
      CArray<PieceMask,2> pin_backup;
      CArray<bool,2> valid_pin_backup;
      PieceMask promoted_backup;
      prologue(s, from, to, promoteMask, oldPiece, num, oldPtypeO, newPtypeO, 
	       pin_backup, valid_pin_backup, promoted_backup);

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

      epilogue(s, from, to, oldPiece, num, oldPtypeO, newPtypeO, pin_backup, valid_pin_backup, promoted_backup);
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
		    int& numIndex, mask_t& numMask,
		    CArray<PieceMask,2>& pin_backup,
		    CArray<bool,2>& valid_pin_backup)
      {
	pin_backup = s.pin_cache;
	valid_pin_backup = s.valid_pin;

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
	s.effects.clearChangedEffects();
	s.effects.template doEffect<NumBitmapEffect::Add,true>(s,ptypeO,to,num);
	s.setBoard(to,newPiece);
	s.effects.template doBlockAt<NumBitmapEffect::Sub,true>(s,to);
	s.standMask(P).xorMask(numIndex,numMask);
	s.getOnBoardMask(P).xorMask(numIndex,numMask);
	const CArray<Position,2> kings = {{ 
	    s.getKingPosition(P), s.getKingPosition(alt(P))
	  }};
	if (! Board_Table.getShortOffsetNotKnight(Offset32(kings[0], to)).zero())
	  s.valid_pin[P] = false;
	if (! Board_Table.getShortOffsetNotKnight(Offset32(kings[1], to)).zero())
	  s.valid_pin[alt(P)] = false;
	s.valid_king8info[P] = s.valid_king8info[alt(P)] = false;
      }

      static 
      void epilogue(state_t& s, Position to, Piece oldPiece, 
		    int num, PtypeO ptypeO, int numIndex, mask_t numMask,
		    const CArray<PieceMask,2>& pin_backup,
		    const CArray<bool,2>& valid_pin_backup)
      {
	s.standMask(P).xorMask(numIndex,numMask);
	s.getOnBoardMask(P).xorMask(numIndex,numMask);
	s.setBoard(to,Piece::EMPTY());
	s.effects.template doEffect<NumBitmapEffect::Sub,false>(s,ptypeO,to,num);
	s.effects.template doBlockAt<NumBitmapEffect::Add,false>(s,to);
	s.setPieceOf(num,oldPiece);
	s.effects.invalidateChangedEffects();
	s.valid_king8info[P] = s.valid_king8info[alt(P)] = false;
	s.pin_cache = pin_backup;
	s.valid_pin = valid_pin_backup;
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
      CArray<PieceMask,2> pin_backup;
      CArray<bool,2> valid_pin_backup;
      prologue(s, to, ptype, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);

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
      epilogue(s, to, oldPiece, num, ptypeO, numIndex, numMask, pin_backup, valid_pin_backup);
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
		    PtypeO& new_ptypeo, int& num0, int& num1, 
		    int& num1Index, mask_t& num1Mask,
		    CArray<PieceMask,2>& pin_backup,
		    CArray<bool,2>& valid_pin_backup,
		    PieceMask& promoted_backup)
      {
	pin_backup = s.pin_cache;
	valid_pin_backup = s.valid_pin;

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
	new_ptypeo=newPiece.ptypeO();
	capturePtypeO=target.ptypeO();
	s.effects.clearChangedEffects();
	s.effects.setChangedPieces(s.getEffect(to));
	s.effects.template doEffect<NumBitmapEffect::Sub,true>(s,capturePtypeO,to,num1);
	s.effects.template doEffect<NumBitmapEffect::Sub,true>(s,oldPtypeO,from,num0);
	s.setBoard(to,newPiece);
	s.setBoard(from,Piece::EMPTY());
	s.effects.template doBlockAt<NumBitmapEffect::Add,true>(s,from);
	s.effects.template doEffect<NumBitmapEffect::Add,true>(s,new_ptypeo,to,num0);

	const CArray<Position,2> kings = {{ 
	    s.getKingPosition(P), s.getKingPosition(alt(P))
	  }};
	if (oldPtypeO == newPtypeO(P,KING)
	    || ! Board_Table.getShortOffsetNotKnight(Offset32(kings[0], to)).zero()
	    || ! Board_Table.getShortOffsetNotKnight(Offset32(kings[0], from)).zero())
	  s.valid_pin[P] = false;
	if (! Board_Table.getShortOffsetNotKnight(Offset32(kings[1], to)).zero()
	    || ! Board_Table.getShortOffsetNotKnight(Offset32(kings[1], from)).zero())
	  s.valid_pin[alt(P)] = false;
	s.valid_king8info[P] = s.valid_king8info[alt(P)] = false;
	promoted_backup = s.promoted;
	s.promoted.reset(num1);
	if (promoteMask)
	  s.promoted.set(num0);
      }
      static
      void epilogue(state_t& s, Position from, Position to, Piece target, 
		    Piece oldPiece, PtypeO oldPtypeO, PtypeO capturePtypeO, 
		    PtypeO newPtypeO, int num0, int num1, 
		    int num1Index, mask_t num1Mask,
		    const CArray<PieceMask,2>& pin_backup,
		    const CArray<bool,2>& valid_pin_backup,
		    const PieceMask& promoted_backup)
      {
	s.standMask(P).xorMask(num1Index,num1Mask);
	s.getOnBoardMask(PlayerTraits<P>::opponent).xorMask(num1Index,num1Mask);
	s.setPieceOf(num0,oldPiece);
	s.setPieceOf(num1,target);
	s.effects.template doEffect<NumBitmapEffect::Sub,false>(s,newPtypeO,to,num0);
	s.effects.template doEffect<NumBitmapEffect::Add,false>(s,capturePtypeO,to,num1);
	s.setBoard(from,oldPiece);
	s.effects.template doBlockAt<NumBitmapEffect::Sub,false>(s,from);
	s.setBoard(to,target);
	s.effects.template doEffect<NumBitmapEffect::Add,false>(s,oldPtypeO,from,num0);
	s.effects.invalidateChangedEffects();
	s.valid_king8info[P] = s.valid_king8info[alt(P)] = false;
	s.pin_cache = pin_backup;
	s.valid_pin = valid_pin_backup;
	s.promoted = promoted_backup;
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
      CArray<PieceMask,2> pin_backup;
      CArray<bool,2> valid_pin_backup;
      PieceMask promoted_backup;
      prologue(s, from, to, target, promoteMask, oldPiece, oldPtypeO, 
	       capturePtypeO, newPtypeO, num0, num1, num1Index,num1Mask, 
	       pin_backup, valid_pin_backup, promoted_backup);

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
	       num0, num1, num1Index,num1Mask, pin_backup, valid_pin_backup, promoted_backup);
    }

    template <class BaseState>
    class DoUndoMoveLockSimple<NumSimpleEffect<BaseState> >;
    template <class BaseState>
    class DoUndoMoveLockDrop<NumSimpleEffect<BaseState> >;
    template <class BaseState>
    class DoUndoMoveLockCapture<NumSimpleEffect<BaseState> >;
    
  } // namespace apply_move

} // namespace osl

template <class State>
template <class Action>
void osl::NumSimpleEffect<State>::
forEachEffectOfPiece(Piece piece,Action & action) const 
{
  Position piecePosition = piece.position();
  switch (piece.ptypeO()) {
  case NEW_PTYPEO(WHITE,PAWN): forEachEffectOfPiece<WHITE,PAWN,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,LANCE): forEachEffectOfPiece<WHITE,LANCE,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,KNIGHT): forEachEffectOfPiece<WHITE,KNIGHT,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,SILVER): forEachEffectOfPiece<WHITE,SILVER,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,PPAWN): forEachEffectOfPiece<WHITE,PPAWN,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,PLANCE): forEachEffectOfPiece<WHITE,PLANCE,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,PKNIGHT): forEachEffectOfPiece<WHITE,PKNIGHT,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,PSILVER): forEachEffectOfPiece<WHITE,PSILVER,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,GOLD): forEachEffectOfPiece<WHITE,GOLD,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,BISHOP): forEachEffectOfPiece<WHITE,BISHOP,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,PBISHOP): forEachEffectOfPiece<WHITE,PBISHOP,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,ROOK): forEachEffectOfPiece<WHITE,ROOK,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,PROOK): forEachEffectOfPiece<WHITE,PROOK,Action>(piecePosition,action); break;
  case NEW_PTYPEO(WHITE,KING): forEachEffectOfPiece<WHITE,KING,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PAWN): forEachEffectOfPiece<BLACK,PAWN,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,LANCE): forEachEffectOfPiece<BLACK,LANCE,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,KNIGHT): forEachEffectOfPiece<BLACK,KNIGHT,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,SILVER): forEachEffectOfPiece<BLACK,SILVER,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PPAWN): forEachEffectOfPiece<BLACK,PPAWN,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PLANCE): forEachEffectOfPiece<BLACK,PLANCE,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PKNIGHT): forEachEffectOfPiece<BLACK,PKNIGHT,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PSILVER): forEachEffectOfPiece<BLACK,PSILVER,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,GOLD): forEachEffectOfPiece<BLACK,GOLD,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,BISHOP): forEachEffectOfPiece<BLACK,BISHOP,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PBISHOP): forEachEffectOfPiece<BLACK,PBISHOP,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,ROOK): forEachEffectOfPiece<BLACK,ROOK,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,PROOK): forEachEffectOfPiece<BLACK,PROOK,Action>(piecePosition,action); break;
  case NEW_PTYPEO(BLACK,KING): forEachEffectOfPiece<BLACK,KING,Action>(piecePosition,action); break;
  default: assert(0);
  }
}

template<class State>
template <osl::Player P, osl::Ptype Type, class Action>
void osl::NumSimpleEffect<State>::
forEachEffectOfPiece(Position piecePosition,Action & action) const 
{
  forEachEffectOfPieceDir<P,Type,Action,UL>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,U>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,UR>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,L>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,R>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,DL>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,D>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,DR>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,UUL>(piecePosition,action);
  forEachEffectOfPieceDir<P,Type,Action,UUR>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_UL>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_U>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_UR>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_L>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_R>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_DL>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_D>(piecePosition,action);
  forEachEffectOfPieceLongDir<P,Type,Action,LONG_DR>(piecePosition,action);
}

#endif // _NUM_SIMPLE_EFFECT_H
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
