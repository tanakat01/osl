/* immediateCheckmate.tcc
 */
#ifndef _CHECKMATE_IMMEDIATE_CHECKMATE_TCC
#define _CHECKMATE_IMMEDIATE_CHECKMATE_TCC
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/immediateCheckmateTable.h"
#include "osl/move_classifier/kingOpenMove.h"
#include "osl/effect_util/effectUtil.h"
#include "osl/effect_util/additionalEffect.h"
#include "osl/directionTraits.h"
#include "osl/pieceTable.h"
#include "osl/misc/bitOp.h"
#include "osl/misc/mask.h"

using osl::effect::NumSimpleEffectUtil;
using osl::misc::BitOp;
using osl::misc::GeneralMask;
namespace osl
{
  namespace checkmate
  {
    namespace{
      /**
       * alt(P)の玉にDirの方向で迫るcanMoveMaskを計算する.
       * @param P(template) - 攻撃側のplayer
       * @param Dir(template) - 敵玉に迫る方向(shortの8方向)
       * @param state - 初期状態
       * @param target - alt(P)の玉があるpotision
       */
      template<Player P,Direction Dir>
      unsigned int hasEffectMask(NumEffectState const& state,Position target)
      {
	const Player altP=PlayerTraits<P>::opponent;
	Position pos=target-DirectionPlayerTraits<Dir,P>::offset();
	Piece p=state.getPieceAt(pos);
	if(p.canMoveOn<altP>()){ // 自分の駒か空白
	  if(!state.hasEffectBy(P,pos)) // 自分の利きがない
	    return 0x10100u<<static_cast<int>(Dir);
	  else if(p.isEmpty() &&
		  state.countEffect(altP,pos)<2){ // 相手の利きが少ない
	    // 香車の前の金のように，追加利きを入れないと弱い
	    if(state.countEffect(P,pos)>=2 ||
	       effect_util::AdditionalEffect::hasEffect(state,pos,P))
	      return 0x1010001u<<static_cast<int>(Dir);
	    else
	      return 0x10001u<<static_cast<int>(Dir);
	  }
	  else{
	    return 0x10000u<<static_cast<int>(Dir);
	  }
	}
	else if(!p.isEdge()){
	  if(state.countEffect(altP,pos)>=2) return 0;
	  if(state.countEffect(P,pos)>=2 ||
	     effect_util::AdditionalEffect::hasEffect(state,pos,P))
	    return 0x1000000u<<static_cast<int>(Dir);
	  else
	    return 0;
	}
	return 0u;
      }

      template<Player P>
      bool blockingVerticalAttack(NumEffectState const& state,Position pos)
      {
	NumBitmapEffect effect=state.getEffect(pos);
	mask_t mask=effect.getMask(1);  // longは常に1
	mask&=(state.getOnBoardMask(P).getMask(1)<<8);
	if((mask&mask_t::makeDirect(PtypeFuns<LANCE>::indexMask<<8)).none()){
	  mask&=mask_t::makeDirect(PtypeFuns<ROOK>::indexMask<<8);
	  while(mask.any()){
	    int num=mask.takeOneBit()+NumSimpleEffectUtil::longToNumOffset;
	    Position from=state.getPieceOf(num).position();
	    assert(from.isOnBoard());
	    if(Board_Table.getLongDirection<P>(from,pos)==LONG_U)
	      goto found;
	  }
	  return false;
	found:;
	}
	const Offset offset=DirectionPlayerTraits<U,P>::offset();
	pos+=offset;
	const Player altP=PlayerTraits<P>::opponent;
	for(int i=0;i<3;i++,pos+=offset){
	  Piece p=state.getPieceAt(pos);
	  if(p.canMoveOn<altP>()){ // 自分の駒か空白
	    if(state.countEffect(P,pos)==1) return true;
	    if(!p.isEmpty()) return true;
	  }
	  else return false;
	}
	return false;
      }
      template<Player P>
      bool blockingDiagonalAttack(NumEffectState const& state,Position pos,Position target,
				  King8Info canMoveMask)
      {
	const Player altP=PlayerTraits<P>::opponent;
	// Uに相手の駒がある or 自分の利きが2つ以上
	Position to=target-DirectionPlayerTraits<U,P>::offset();
	if((canMoveMask.value&(0x10000<<U))==0) return false;
	NumBitmapEffect effect=state.getEffect(to);
	mask_t mask=effect.getMask(1);  // longは常に1
	mask&=(state.getOnBoardMask(P).getMask(1)<<8);
	mask&=mask_t::makeDirect(PtypeFuns<BISHOP>::indexMask<<8);
	while(mask.any()){
	  int num=mask.takeOneBit()+NumSimpleEffectUtil::longToNumOffset;
	  Position from=state.getPieceOf(num).position();
	  assert(from.isOnBoard());
	  Offset offset=Board_Table.getShortOffsetNotKnight(Offset32(from,to));
	  if(to+offset != pos) continue;
	  if(state.countEffect(P,to)==1) return true;
	  // Uがspaceだと絡んでくる
	  if(!state.getPieceAt(to).isEmpty()) continue;
	  Position pos1=to-offset;
	  // BISHOPの利き一つで止めていた
	  Piece p=state.getPieceAt(pos1);
	  if(p.canMoveOn<altP>() &&
	     state.countEffect(P,pos1)==1){
	    return true;
	  }
	}
	return false;
      }
      // KNIGHT
      // KNIGHTのdropは利きを遮ることはない
      template<Player P,bool onlyDrop,bool setBestMove>
      bool hasCheckmateDropKnight(NumEffectState const& state, Position target, 
				  King8Info canMoveMask,Move& bestMove)
      {
	const Player altP=PlayerTraits<P>::opponent;
	// 8近傍に移動できる時は桂馬の一手詰めはない
	if((canMoveMask.value&0xff00)!=0) return false;
	if(!state.hasPieceOnStand<P,KNIGHT>()) return false;
	Position pos=target-DirectionPlayerTraits<UUR,P>::offset();
	Piece p=state.getPieceAt(pos);
	if(p.isEmpty() && 
	   !state.hasEffectBy<altP>(pos) &&
	   !blockingVerticalAttack<P>(state,pos) &&
	   !blockingDiagonalAttack<P>(state,pos,target,canMoveMask)){
	  if(setBestMove)
	    bestMove=Move(pos,KNIGHT,P);
	  return true;
	}
	pos=target-DirectionPlayerTraits<UUL,P>::offset();
	p=state.getPieceAt(pos);
	if(p.isEmpty() && !state.hasEffectBy<altP>(pos) &&
	   !blockingVerticalAttack<P>(state,pos) &&
	   !blockingDiagonalAttack<P>(state,pos,target,canMoveMask)){
	  if(setBestMove)
	    bestMove=Move(pos,KNIGHT,P);
	  return true;
	}
	return false;
      }
    }

    template<Player P>
    const King8Info ImmediateCheckmate::
    calcCanMoveMask(NumEffectState const& state,Position target){
      unsigned int canMoveMask=hasEffectMask<P,UR>(state,target);
      canMoveMask|=hasEffectMask<P,R>(state,target);
      canMoveMask|=hasEffectMask<P,DR>(state,target);
      canMoveMask|=hasEffectMask<P,U>(state,target);
      canMoveMask|=hasEffectMask<P,D>(state,target);
      canMoveMask|=hasEffectMask<P,UL>(state,target);
      canMoveMask|=hasEffectMask<P,L>(state,target);
      canMoveMask|=hasEffectMask<P,DL>(state,target);
      return King8Info(canMoveMask);
    }

    /**
     * boardTableに移す.
     * p0, p1の間にtがあるかどうか.
     * (t,p0), (t,p1)のどちらかが8方向である時にのみ呼び出すこと
     */
    static inline bool isBetween(Position t,Position p0,Position p1)
    {
      Offset offset0=Board_Table.getShortOffsetNotKnight(Offset32(p0,t));
      Offset offset1=Board_Table.getShortOffsetNotKnight(Offset32(p1,t));
      assert(!offset0.zero() || !offset1.zero());
      return (-offset0)==offset1;
    }

    template<Player P,bool setBestMove>
    bool slowCheckDrop(NumEffectState const& state,Position target,
		       Ptype ptype,King8Info canMoveMask,Move& bestMove)
    {
      unsigned int dropMask=(canMoveMask.value&0xff)
	&Immediate_Checkmate_Table.ptypeDropMask(ptype,canMoveMask);
      // dropMaskが0ならここに来ない
      assert(dropMask!=0);
      while(dropMask!=0){
	int i=BitOp::takeOneBit(dropMask);
	Direction d=static_cast<Direction>(i);
	unsigned int blockingMask=Immediate_Checkmate_Table.blockingMask(ptype,d) &
	  (canMoveMask.value>>16);
	Position drop=target-Board_Table.getOffset<P>(d);
	if(blockingMask!=0){
	  NumBitmapEffect effect=state.getEffect(drop);
	  mask_t longEffect=effect.getMask(1)&NumSimpleEffectUtil::longEffectMask();
	  longEffect&=(state.getOnBoardMask(P).getMask(1)<<8);
	  if(longEffect.any()){
	    do{
	      int j=BitOp::takeOneBit(blockingMask);
	      Direction d1=static_cast<Direction>(j);
	      Position pos=target-Board_Table.getOffset<P>(d1);
	      NumBitmapEffect effect1=state.getEffect(pos);
	      if(effect1.countEffect(P)>1) continue;
	      mask_t longEffect1=effect1.getMask(1)&longEffect;
	      if(!longEffect1.any()) continue;
	      //
	      int num=longEffect1.takeOneBit()+NumSimpleEffectUtil::longToNumOffset;
	      if(isBetween(drop,state.getPieceOf(num).position(),pos))
		goto tryNext;
	    }while(blockingMask!=0);
	  }
	}
	// blockingMaskの点がすべてOKならOK
	if(setBestMove)
	  bestMove=Move(drop,ptype,P);
	return true;
      tryNext:;
      }
      return false;
    }
    // not KNIGHT
    template<Player P,bool setBestMove>
    bool ImmediateCheckmate::
    hasCheckmateDrop(NumEffectState const& state, Position target,
		     King8Info canMoveMask,Move& bestMove)
    {
      PieceMask standMask=state.standMask(P);
      PieceMask pieceMask=Immediate_Checkmate_Table.dropMask(canMoveMask)
	& standMask;
#if OSL_WORDSIZE == 64
      const int size=1;
#elif OSL_WORDSIZE == 32
      const int size=2;
#endif
      for(int i=0;i<size;i++){
	mask_t mask=pieceMask.getMask(i);
	while(mask.any()){
	  // 本当はクリアの手間を省くためにbsfだけのインタフェースが欲しい
	  int num=i*OSL_WORDSIZE+mask.takeOneBit();
	  Ptype ptype=Piece_Table.getPtypeOf(num);
	  // 
	  if(slowCheckDrop<P,setBestMove>(state,target,ptype,canMoveMask,bestMove)) return true;
	  mask&= ~Ptype_Table.getMaskLow(ptype);
	}
      }
      return false;
    }

    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateDrop(NumEffectState const& state)
    {
      assert(! EffectUtil::isKingInCheck(P, state));
      const Player altP=PlayerTraits<P>::opponent;
      const Position target=state.getKingPosition(altP);
      assert(target.isOnBoard());
      // 相手からの王手がかかっていない
      King8Info canMoveMask=calcCanMoveMask<P>(state,target);
      Move dummy;
      if(hasCheckmateDrop<P,false>(state,target,canMoveMask,dummy)) return true;
      return hasCheckmateDropKnight<P,true,false>(state,target,canMoveMask,dummy);
    }

    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateDrop(NumEffectState const& state,Move& bestMove)
    {
      const Player altP=PlayerTraits<P>::opponent;
      const Position target=state.getKingPosition(altP);
      assert(target.isOnBoard());
      King8Info canMoveMask=calcCanMoveMask<P>(state,target);
      if(hasCheckmateDrop<P,true>(state,target,canMoveMask,bestMove)) return true;
      return hasCheckmateDropKnight<P,true,true>(state,target,canMoveMask,bestMove);
    }
    template<Player P,bool setBestMove>
    bool ImmediateCheckmate::
    slowHasCheckmateMoveDirPiece(NumEffectState const& state, Position target,
				 King8Info canMoveMask,Direction d,Position pos,Piece p,Ptype ptype,Move& bestMove){
      const Player altP=PlayerTraits<P>::opponent;
      // ptypeがPROOKの時は，更なるチェックが必要
      if(ptype==PROOK){
	int dx=target.x()-pos.x();
	int dy=target.y()-pos.y();
	if(abs(dx)==1 && abs(dy)==1){
	  {
	    Position pos1=pos+Offset(dx,0);
	    if(!state.getPieceAt(pos1).isEmpty()){
	      Position pos2=pos+Offset(2*dx,0);
	      if(state.getPieceAt(pos2).template canMoveOn<altP>()){
		NumBitmapEffect effect2=state.getEffect(pos2);
		if(effect2.countEffect(P)==0 ||
		   (effect2.countEffect(P)==1 &&
		    effect2.test(p.number())))
		  return false;
	      }
	    }
	  }
	  {
	    Position pos1=pos+Offset(0,dy);
	    if(!state.getPieceAt(pos1).isEmpty()){
	      Position pos2=pos+Offset(0,2*dy);
	      if(state.getPieceAt(pos2).template canMoveOn<altP>()){
		NumBitmapEffect effect2=state.getEffect(pos2);
		if(effect2.countEffect(P)==0 ||
		   (effect2.countEffect(P)==1 &&
		    effect2.test(p.number())))
		  return false;

	      }
	    }
	  }
	}
      }
      // 元々2つの利きがあったマスが，
      // block & 自分の利きの除去で利きがなくなることはあるか?
      // -> ある．
      // +KA *  *
      //  *  A +KI
      //  * -OU B
      //  *  *  *
      // で金がAに移動して王手をかけると，Bの利きが2から0になる．
      mask_t mask=mask_t::makeDirect((canMoveMask.value>>16)&Immediate_Checkmate_Table.noEffectMask(ptype,d));
      if(mask.any()){
	int num=p.number();
	NumBitmapEffect effect2=state.getEffect(pos);
	mask_t longEffect2=effect2.getMask(1)&NumSimpleEffectUtil::longEffectMask();
	longEffect2&=(state.getOnBoardMask(P).getMask(1)<<8);
	do {
	  Direction d1=static_cast<Direction>(mask.takeOneBit());
	  Position pos1=target-Board_Table.getOffset<P>(d1);
	  NumBitmapEffect effect1=state.getEffect(pos1);
	  int count=effect1.countEffect(P);
	  // 自分の利きの除去
	  if(effect1.test(num)) count--;
	  if(count==0) return false;
	  // blockしている利きの除去
	  mask_t longEffect1=effect1.getMask(1)&longEffect2;
	  longEffect1 &= ~NumSimpleEffectUtil::makeLongMask(num);
	  while(longEffect1.any()){
	    int num1=longEffect1.takeOneBit()+NumSimpleEffectUtil::longToNumOffset;
	    if(isBetween(pos,state.getPieceOf(num1).position(),pos1))
	      count--;
	    if(count==0) return false;
	  }
	} while (mask.any());
      }
      // 自殺手でないことのチェックを入れる
      if(move_classifier::KingOpenMove<P>::isMember(state,ptype,p.position(),pos)) return false;
      if(setBestMove){
	bestMove=Move(p.position(),pos,ptype,
		      state.getPieceAt(pos).ptype(),
		      ptype!=p.ptype(),P);
      }
      return true;
    }

    template<Player P,bool setBestMove>
    bool ImmediateCheckmate::
    hasCheckmateMoveDirPiece(NumEffectState const& state, Position target,
			     King8Info canMoveMask,Direction d,Position pos,Piece p,Move& bestMove){
      const Player altP=PlayerTraits<P>::opponent;
      Position from=p.position();
      Ptype ptype=p.ptype();
      // 相手の利きが伸びてしまって移動後も利きがついてくる可能性
      {
	NumBitmapEffect effect=state.getEffect(from);
	mask_t longEffect=effect.getMask(1)&NumSimpleEffectUtil::longEffectMask();
	longEffect&=(state.getOnBoardMask(altP).getMask(1)<<8);
	while(longEffect.any()){
	  int num=longEffect.takeOneBit()+NumSimpleEffectUtil::longToNumOffset;
	  if(isBetween(from,state.getPieceOf(num).position(),pos))
	    return false;
	}
      }
      if(canPromote(ptype) &&
	 (from.canPromote<P>() || pos.canPromote<P>())){
	Ptype pptype=promote(ptype);
	if((((canMoveMask.value>>8)|0x100)&
	    Immediate_Checkmate_Table.noEffectMask(pptype,d))==0){
	  if(slowHasCheckmateMoveDirPiece<P,setBestMove>(state,target,canMoveMask,d,pos,p,pptype,bestMove)) return true;
	}
	if (ptype==PAWN || /*basic because canpromote*/isMajorBasic(ptype)) 
	  return false;
      }
      if((((canMoveMask.value>>8)|0x100)&
	  Immediate_Checkmate_Table.noEffectMask(ptype,d))==0){
	if(slowHasCheckmateMoveDirPiece<P,setBestMove>(state,target,canMoveMask,d,pos,p,ptype,bestMove)) return true;
      }
      return false;
    }

    template<Player P,bool setBestMove>
    bool ImmediateCheckmate::
    hasCheckmateMoveDir(NumEffectState const& state, Position target,
			King8Info canMoveMask,Direction d,Move& bestMove){
      Position pos=target-Board_Table.getOffset<P>(d);
      PieceMask pieceMask=state.getOnBoardMask(P)&state.getEffect(pos);
      assert(pos.isOnBoard());
      assert(state.countEffect(P,pos)>=2 ||
	     effect_util::AdditionalEffect::hasEffect(state,pos,P));
      // 玉で王手をかけない
      pieceMask.reset(KingTraits<P>::index);
      for(int i=0;i<=PieceMask::numToIndex(40);i++){
	mask_t mask=pieceMask.getMask(i);
	while (mask.any()){
	  const int num=mask.takeOneBit()+i*32;
	  if(hasCheckmateMoveDirPiece<P,setBestMove>(state,target,canMoveMask,d,pos,state.getPieceOf(num),bestMove)) return true;
	}
      }
      return false;
    }

    // not KNIGHT
    template<Player P,bool setBestMove>
    bool ImmediateCheckmate::
    hasCheckmateMove(NumEffectState const& state, Position target,
		     King8Info canMoveMask,Move& bestMove)
    {
      assert(! EffectUtil::isKingInCheck(P, state));
      typedef GeneralMask<unsigned int> mask_t;
      mask_t mask2=mask_t::makeDirect(canMoveMask.value>>24);
      while(mask2.any()){
	Direction d=static_cast<Direction>(mask2.takeOneBit());
	if(hasCheckmateMoveDir<P,setBestMove>(state,target,canMoveMask,d,bestMove)) return true;
      }
      return false;
    }
    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateMove(NumEffectState const& state)
    {
      const Player altP=PlayerTraits<P>::opponent;
      const Position target=state.getKingPosition(altP);
      assert(target.isOnBoard());
      // 相手からの王手がかかっていない
      King8Info canMoveMask=calcCanMoveMask<P>(state,target);
      Move dummy;
      if(hasCheckmateMove<P,false>(state,target,canMoveMask,dummy)) return true;
      if(hasCheckmateDrop<P,false>(state,target,canMoveMask,dummy)) return true;
      return hasCheckmateDropKnight<P,false,false>(state,target,canMoveMask,dummy);
    }

    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateMove(NumEffectState const& state, King8Info canMoveMask,
		     Position target, Move& bestMove)
    {
      assert(! EffectUtil::isKingInCheck(P, state));
      assert(target.isOnBoard());

      if(hasCheckmateMove<P,true>(state,target,canMoveMask,bestMove)) return true;
      if(hasCheckmateDrop<P,true>(state,target,canMoveMask,bestMove)) return true;
      return hasCheckmateDropKnight<P,false,true>(state,target,canMoveMask,bestMove);
    }
    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateMove(NumEffectState const& state,Move& bestMove)
    {
      const Player altP=PlayerTraits<P>::opponent;
      const Position target=state.getKingPosition(altP);
      King8Info canMoveMask=calcCanMoveMask<P>(state,target);
      return hasCheckmateMove<P>(state, canMoveMask, target, bestMove);
    }
  } // checkmate
} // osl
#endif /* _CHECKMATE_IMMEDIATE_CHECKMATE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

