#ifndef _MOVE_GENERATOR_ADD_EFFECT8_TCC
#define _MOVE_GENERATOR_ADD_EFFECT8_TCC
#include "osl/move_generator/addEffect8.h"
#include "osl/move_generator/open.h"
#include "osl/move_generator/addEffect8Table.h"
#include "osl/misc/loki.h"

#include <iostream>

using namespace osl;

namespace osl
{
  namespace move_generator
  {
    namespace {
      /**
       * 短い利きを持つ駒のdropによる手生成.
       * @param P(template) - 手番のプレイヤー
       * @param T(template) - 置こうとする駒の種類(当然basic)
       * @param state - 盤面
       * @param target - 相手の玉のposition(redundantだが)
       * @param action - 手生成のcallback
       */
      template <Player P,Ptype T,class Action>
      void generateShortDrop(NumEffectState const& state,Position target,Action& action)
      {
	Position targetForP=target.positionForBlack(P);
	for(int i=0;;i++){
	  Position pos=Add_Effect8_Table.getDropPosition(T,targetForP,i);
	  if(pos.isPieceStand()) break;
	  pos=pos.positionForBlack<P>();
	  if(state.getPieceAt(pos).isEmpty() &&
	     (T!=PAWN || !state.isPawnMaskSet<P>(pos.x()))){
	    if((T==BISHOP || T==ROOK) && 
	       state.hasEffectBy<PlayerTraits<P>::opponent>(pos)) continue;
	    action.dropMove(pos,T,P);
	  }
	}
      }

      /**
       * 長い利きを持つ駒のdropによる手生成.
       * @param P(template) - 手番のプレイヤー
       * @param T(template) - 置こうとする駒の種類(当然basic)
       * @param state - 盤面
       * @param target - 相手の玉のposition(redundantだが)
       * @param action - 手生成のcallback
       */
      template <Player P,Ptype T,class Action>
      void generateLongDrop(NumEffectState const& state,Position target,Action& action)
      {
	assert(T==ROOK || T==BISHOP || T==LANCE);
	// 8近傍以内へのdropはshort扱いで作る．
	generateShortDrop<P,T,Action>(state,target,action);
	Position targetForP=target.positionForBlack(P);
	// 8近傍に駒がある時(王手にならない)に直接方向の利き
	for(int i=0;;i++){
	  Offset offset=Add_Effect8_Table.getLongDropDirect(T,targetForP,i);
	  if(offset.zero()) break;
	  offset=offset.blackOffset<P>();
	  Position pos=target+offset;
	  if(state.getPieceAt(pos).isEmpty()) continue;
	  pos+=offset;
	  int count=0;
	  for(;state.getPieceAt(pos).isEmpty();pos+=offset){
	    if(T==LANCE ||
	       (!state.hasEffectBy<PlayerTraits<P>::opponent>(pos) &&
		++count<=2))
	      action.dropMove(pos,T,P);
	  }
	}
	for(int i=0;;i++){
	  PO po=Add_Effect8_Table.getLongDropPosition(T,targetForP,i);
	  if(po.first.isPieceStand()) break;
	  Position pos=po.first.positionForBlack<P>();
	  Offset offset=po.second.blackOffset<P>();
	  assert(!offset.zero());
	  int count=0;
	  for(;state.getPieceAt(pos).isEmpty();pos+=offset){
	    if(T==LANCE ||
	       (!state.hasEffectBy<PlayerTraits<P>::opponent>(pos) &&
	       ++count<=2))
	      action.dropMove(pos,T,P);
	  }
	}
	if(T==BISHOP){
	  for(int i=0;;i++){
	    POO poo=Add_Effect8_Table.getLongDrop2Position(T,targetForP,i);
	    if(poo.first.isPieceStand()) break;
	    Position pos=poo.first.positionForBlack<P>();
	    if(state.getPieceAt(pos).isEmpty()){
	      int count=0;
	      if(!state.hasEffectBy<PlayerTraits<P>::opponent>(pos)){
		++count;
		action.dropMove(pos,T,P);
	      }
	      Offset offset1=poo.second.first.blackOffset<P>();
	      assert(!offset1.zero());
	      for(Position pos1=pos+offset1;
		  state.getPieceAt(pos1).isEmpty();pos1+=offset1){
		if(!state.hasEffectBy<PlayerTraits<P>::opponent>(pos1) &&
		   ++count<=2)
		  action.dropMove(pos1,T,P);
	      }
	      Offset offset2=poo.second.second.blackOffset<P>();
	      assert(!offset2.zero());
	      count=1;
	      for(Position pos1=pos+offset2;
		  state.getPieceAt(pos1).isEmpty();pos1+=offset2){
		if(!state.hasEffectBy<PlayerTraits<P>::opponent>(pos1) &&
		   ++count<=2)
		  action.dropMove(pos1,T,P);
	      }
	    }
	  }
	}
      }

      /**
       * unblockableな動きでunblockableな利きをつける手生成.
       * @param P(template) - 攻撃側のプレイヤー
       * @param T(template) - 攻撃側の駒の種類
       * @param isPromote(template) - 成っての攻撃(成れるかは内部でチェック)
       * @param state - 局面
       * @param from - 攻撃しようとする駒の位置
       * @param target - 攻撃しようとするマス
       */
      template <Player P,Ptype T,class Action,bool isPromote>
      void generateShortMove(NumEffectState const& state,Piece attacker,Position target, Action& action)
      {
	Position from=attacker.position();
	Offset32 o32=Offset32(from,target).blackOffset32<P>();
	for(int i=0;;i++){
	  Offset o=Add_Effect8_Table.getShortMoveOffset(isPromote,T,o32,i);
	  if(o.zero()) break;
	  Position pos=target+o.blackOffset<P>();
	  if(!pos.isOnBoard()) continue;
	  if(isPromote &&
	     !from.canPromote<P>() &&
	     !pos.canPromote<P>()) continue;
	  if(!isPromote && 
	     (T==PAWN ? pos.canPromote<P>() :
	      (PtypeTraits<T>::isBasic 
	       && !PtypePlayerTraits<T,P>::canDropTo(pos))))
	    continue;
	  Piece p=state.getPieceAt(pos);
	  if(p.template canMoveOn<P>()){
	    action.unknownMove(from,pos,p,
			       (isPromote ? PtypeFuns<T>::promotePtype : T),
			       isPromote,P);
	  }
	}
      }

      /**
       * 長い利きも持つ駒の手生成.
       * @param P(template) - 攻撃側のプレイヤー
       * @param T(template) - 攻撃側の駒の種類
       * @param isPromote(template) - 成っての攻撃(成れるかは内部でチェック)
       * @param state - 局面
       * @param attacker - 攻撃しようとする駒
       * @param from - 攻撃しようとする駒の位置
       * @param target - 攻撃しようとするマス
       */
      template <Player P,Ptype T,class Action,bool canPromote>
      void generateLongMove(NumEffectState const& state,Piece attacker,
			    Position target, Action& action)
      {
	Position from=attacker.position();
	Offset32 o32=Offset32(from,target).blackOffset32<P>();
	// 間の敵の駒を取る
	OffsetPair op=Add_Effect8_Table.getBetweenOffset(T,o32);
	if(!op.first.zero()){
	  Position pos=target+op.first.blackOffset<P>();
	  Offset offset=op.second.blackOffset<P>();
	  if(pos.isOnBoard()){
	    Position pos1=pos-offset;
	    Piece p;
	    for(;(p=state.getPieceAt(pos1)).isEmpty();pos1-=offset);
	    if(state.hasEffectByPiece(attacker,pos1)){
	      if(p.canMoveOn<P>()){  // emptyではないので，相手の駒
		// ROOK, BISHOPは成らないで利きが付くときは成っても付く
		if(pos+offset!=target || // 王手は避ける
		   !state.getPieceAt(pos).isEmpty()){
		  if(canPromote && T!=LANCE && 
		     (from.canPromote<P>() || pos1.canPromote<P>())){
		    action.unknownMove(from,pos1,state.getPieceAt(pos1),
				       PtypeFuns<T>::promotePtype,true,P);
		  }
		  else if (T!=LANCE || PtypePlayerTraits<KNIGHT,P>::canDropTo(pos1))
		    action.unknownMove(from,pos1,state.getPieceAt(pos1),T,false,P);
		}
	      }
	      else{
		Open<P>::generate
		  (state,from,p,action,pos,
		   longToShort(Board_Table.getLongDirection<BLACK>(Offset32(pos,from).blackOffset32<P>())));
	      }
	    }
	  }
	}
	// 移動後に短い利きで迫る
	// promoteなし
	for(int i=0;;i++){
	  Offset o=Add_Effect8_Table.getShortMoveOffset(false,T,o32,i);
	  if(o.zero()) break;
	  Position pos=target+o.blackOffset<P>();
	  if(pos.isOnBoard() && 
	     (T==LANCE || !canPromote || 
	      (!from.canPromote<P>() && (!pos.canPromote<P>()))) &&
	     state.getPieceAt(pos).template canMoveOn<P>() &&
	     state.hasEffectByPiece(attacker,pos) &&
	     // 2段目に成らずに香車が動くことはない
	     (T!=LANCE || PtypePlayerTraits<KNIGHT,P>::canDropTo(pos))
	     ){
	    action.unknownMove(from,pos,state.getPieceAt(pos),
			       T,false,P);
	  }
	}
	// promoteの可能性
	for(int i=0;;i++){
	  Offset o=Add_Effect8_Table.getShortMoveOffset(true,T,o32,i);
	  if(o.zero()) break;
	  Position pos=target+o.blackOffset<P>();
	  if(pos.isOnBoard() && state.getPieceAt(pos).template canMoveOn<P>() &&
	     (from.canPromote<P>() || pos.canPromote<P>()) &&
	     state.hasEffectByPiece(attacker,pos)
	     ){
	    action.unknownMove(from,pos,state.getPieceAt(pos),
			       PtypeFuns<T>::promotePtype,true,P);
	  }
	}
	// 移動後に長い利きで迫る
	if(T!=LANCE){
	  for(int i=0;;i++){
	    OffsetPair op=Add_Effect8_Table.getLongMoveOffset(T,o32,i);
	    if(op.first.zero()) break;
	    Position pos1=target+op.first.blackOffset<P>();
	    Position pos2=target+op.second.blackOffset<P>();
	    if(pos1.isOnBoard() && pos2.isOnBoard() &&
	       state.getPieceAt(pos1).template canMoveOn<P>() &&
	       state.hasEffectByPiece(attacker,pos1) &&
	       state.isEmptyBetween(pos1,pos2)){
	      if(canPromote && 
		 (from.canPromote<P>() || pos1.canPromote<P>())){
		action.unknownMove(from,pos1,state.getPieceAt(pos1),
				   PtypeFuns<T>::promotePtype,true,P);
	      }
	      else action.unknownMove(from,pos1,state.getPieceAt(pos1),T,false,P);
	    }
	  }
	}
      }

      /**
       * promote可能な足の短い駒による利きの生成用 Functor
       */
      template <Player P,Ptype T,class Action>
      class ShortPieceAction
      {
	NumEffectState const& state;
	Position target;
	Action& action;
      public:
	ShortPieceAction(NumEffectState const& s,Position p,Action& a)
	  :state(s),target(p),action(a)
	{}
	/**
	 * forEachOnBoardから呼ばれる
	 */
	void operator()(Piece p)
	{
	  if (p.isPromotedNotKingGold())
	    {
	      generateShortMove<P,PtypeFuns<T>::promotePtype,Action,false>(state,p,target,action);
	    }
	  else
	    {
	      generateShortMove<P,T,Action,true>(state,p,target,action);
	      generateShortMove<P,T,Action,false>(state,p,target,action);
	    }  
	}
      };

      /**
       * Goldによる利きの生成用 Functor
       */
      template <Player P,class Action>
      class GoldAction
      {
	NumEffectState const& state;
	Position target;
	Action& action;
      public:
	GoldAction(NumEffectState const& s,Position p,Action& a)
	  :state(s),target(p),action(a)
	{}
	/**
	 * forEachOnBoardから呼ばれる
	 */
	void operator()(Piece p)
	{
	  generateShortMove<P,GOLD,Action,false>(state,p,target,action);
	}
      };

      /**
       * promote可能な足の長い駒による利きの生成用 Functor
       */
      template <Player P,Ptype T,class Action>
      class LongPieceAction
      {
	NumEffectState const& state;
	Position target;
	Action& action;
      public:
	LongPieceAction(NumEffectState const& s,Position p,Action& a)
	  :state(s),target(p),action(a)
	{}
	/**
	 * forEachOnBoardから呼ばれる
	 */
	void operator()(Piece p)
	{
	  Position from=p.position();
	  if (p.isPromotedNotKingGold())
	    {
	      if (T==LANCE)
		generateShortMove<P,PtypeFuns<T>::promotePtype,Action,false>(state,p,target,action);
	      else
		generateLongMove<P,PtypeFuns<T>::promotePtype,Action,false>(state,p,target,action);
	    }
	  else
	    {
	      generateLongMove<P,T,Action,true>(state,p,target,action);
	    }  
	}
      };

      template<Player P,Ptype T,class Action>
      void generateShort(const NumEffectState& state,Position target,
			 Action& action)
      {
	BOOST_STATIC_ASSERT((PtypeTraits<T>::isBasic));
	BOOST_STATIC_ASSERT((PtypeTraits<T>::canPromote));
	typedef ShortPieceAction<P,T,Action> action_t;
	action_t gkAction(state,target,action);
	state.template forEachOnBoard<P,T,action_t>(gkAction);
	/** drop move */
	if (state.template hasPieceOnStand<P,T>()){
	  generateShortDrop<P,T,Action>(state,target,action);
	}
      }

      template<Player P,Ptype T,class Action>
      void generateLong(const NumEffectState& state,Position target,
			Action& action)
      {
	BOOST_STATIC_ASSERT((PtypeTraits<T>::isBasic));
	BOOST_STATIC_ASSERT((PtypeTraits<T>::canPromote));
	typedef LongPieceAction<P,T,Action> action_t;
	action_t gkAction(state,target,action);
	state.template forEachOnBoard<P,T,action_t>(gkAction);
      }

      template<Player P,class Action>
      void generateGold(const NumEffectState& state,Position target,
			Action& action)
      {
	typedef GoldAction<P,Action> action_t;
	action_t gkAction(state,target,action);
	state.template forEachOnBoard<P,GOLD,action_t>(gkAction);
	/** drop move */
	if (state.template hasPieceOnStand<P,GOLD>()){
	  generateShortDrop<P,GOLD,Action>(state,target,action);
	}
      }
    }

    template<Player P>
    template<class Action>
    void AddEffect8<P>::
    generateBigDrop(const NumEffectState& state,Action& action)
    {
      Position target=state.getKingPosition<PlayerTraits<P>::opponent>();
      if (state.template hasPieceOnStand<P,BISHOP>()){
	generateLongDrop<P,BISHOP,Action>(state,target,action);
      }
      if (state.template hasPieceOnStand<P,ROOK>()){
	generateLongDrop<P,ROOK,Action>(state,target,action);
      }
    }

    template<Player P>
    template<class Action>
    void AddEffect8<P>::
    generateNotBigDrop(const NumEffectState& state,Action& action)
    {
      Position target=state.getKingPosition<PlayerTraits<P>::opponent>();
      generateShort<P,PAWN,Action>(state,target,action);
      generateLong<P,LANCE,Action>(state,target,action);
      if (state.template hasPieceOnStand<P,LANCE>()){
	generateLongDrop<P,LANCE,Action>(state,target,action);
      }
      generateShort<P,KNIGHT,Action>(state,target,action);
      generateShort<P,SILVER,Action>(state,target,action);
      generateGold<P,Action>(state,target,action);
      // no king move
      generateLong<P,BISHOP,Action>(state,target,action);
      generateLong<P,ROOK,Action>(state,target,action);
    }

    template<Player P>
    template<class Action>
    void AddEffect8<P>::
    generate(const NumEffectState& state,Action& action)
    {
      generateNotBigDrop(state,action);
      generateBigDrop(state,action);
    }
  }
}
#endif /* _MOVE_GENERATOR_ADD_EFFECT8_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
