/* immediateCheckmate.tcc
 */
#ifndef _CHECKMATE_IMMEDIATE_CHECKMATE_TCC
#define _CHECKMATE_IMMEDIATE_CHECKMATE_TCC
#include "osl/checkmate/immediateCheckmate.h"
#include "osl/checkmate/immediateCheckmateTable.h"
#include "osl/directionTraits.h"
#include "osl/pieceTable.h"
#include "osl/misc/bitOp.h"
#include <iomanip>

using osl::effect::NumSimpleEffectUtil;
using osl::misc::BitOp;
namespace osl
{
  namespace checkmate
  {
    namespace{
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
	    return 0x10001u<<static_cast<int>(Dir);
	  }
	  else{
	    return 0x10000u<<static_cast<int>(Dir);
	  }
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
      bool blockingDiagonalAttack(NumEffectState const& state,Position pos,Position target,unsigned int canMoveMask)
      {
	const Player altP=PlayerTraits<P>::opponent;
	// Uに相手の駒がある or 自分の利きが2つ以上
	Position to=target-DirectionPlayerTraits<U,P>::offset();
	if((canMoveMask&(0x10000<<U))==0) return false;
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
      template<Player P,bool setBestMove>
      bool hasCheckmateDropKnight(NumEffectState const& state, Position target, unsigned int canMoveMask,Move& bestMove)
      {
	const Player altP=PlayerTraits<P>::opponent;
	// 8近傍に移動できる時は桂馬の一手詰めはない
	if((canMoveMask&0xff00)!=0) return false;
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
    unsigned int ImmediateCheckmate::
    calcCanMoveMask(NumEffectState const& state,Position target){
      unsigned int canMoveMask=hasEffectMask<P,UR>(state,target);
      canMoveMask|=hasEffectMask<P,R>(state,target);
      canMoveMask|=hasEffectMask<P,DR>(state,target);
      canMoveMask|=hasEffectMask<P,U>(state,target);
      canMoveMask|=hasEffectMask<P,D>(state,target);
      canMoveMask|=hasEffectMask<P,UL>(state,target);
      canMoveMask|=hasEffectMask<P,L>(state,target);
      canMoveMask|=hasEffectMask<P,DL>(state,target);
      return canMoveMask;
    }

    /**
     * this, p0, p1がthisが間にあるかどうか.
     */
    static inline bool isBetween(Position t,Position p0,Position p1)
    {
      Offset offset0=Board_Table.getShortOffsetNotKnight(Offset32(p0,t));
      Offset offset1=Board_Table.getShortOffsetNotKnight(Offset32(p1,t));
      return (-offset0)==offset1;
    }

    template<Player P,bool setBestMove>
    bool slowCheckDrop(NumEffectState const& state,Position target,
		       Ptype ptype,unsigned int canMoveMask,Move& bestMove)
    {
      unsigned int dropMask=(canMoveMask&0xff)&Immediate_Checkmate_Table.ptypeDropMask(ptype,canMoveMask);
      // dropMaskが0ならここに来ない
      assert(dropMask!=0);
      while(dropMask!=0){
	int i=BitOp::takeOneBit(dropMask);
	Direction d=static_cast<Direction>(i);
	unsigned int blockingMask=Immediate_Checkmate_Table.blockingMask(ptype,d) &
	  (canMoveMask>>16);
	Position drop=target-Board_Table.getOffset<P>(d);
	if(blockingMask!=0){
	  NumBitmapEffect effect=state.getEffect(drop);
	  mask_t longEffect=effect.getMask(1)&NumSimpleEffectUtil::longEffectMask();
	  longEffect&=(state.getOnBoardMask(P).getMask(1)<<8);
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
    hasCheckmateDrop(NumEffectState const& state, Position target,unsigned int canMoveMask,Move& bestMove)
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
	  mask&= ~Ptype_Table.getMaskLow(ptype);
	  // 
	  if(slowCheckDrop<P,setBestMove>(state,target,ptype,canMoveMask,bestMove)) return true;
	}
      }
      return false;
    }

    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateDrop(NumEffectState const& state)
    {
      const Player altP=PlayerTraits<P>::opponent;
      const Position target=state.getKingPosition(altP);
      assert(target.isOnBoard());
      // 相手からの王手がかかっていない
      unsigned int canMoveMask=calcCanMoveMask<P>(state,target);
      Move dummy;
      if(hasCheckmateDrop<P,false>(state,target,canMoveMask,dummy)) return true;
      return hasCheckmateDropKnight<P,false>(state,target,canMoveMask,dummy);
    }

    template<Player P>
    bool ImmediateCheckmate::
    hasCheckmateDrop(NumEffectState const& state,Move& bestMove)
    {
      const Player altP=PlayerTraits<P>::opponent;
      const Position target=state.getKingPosition(altP);
      assert(target.isOnBoard());
      // 相手からの王手がかかっていない
      unsigned int canMoveMask=calcCanMoveMask<P>(state,target);
      if(hasCheckmateDrop<P,true>(state,target,canMoveMask,bestMove)) return true;
      return hasCheckmateDropKnight<P,true>(state,target,canMoveMask,bestMove);
    }
  } // checkmate
} // osl
#endif /* _CHECKMATE_IMMEDIATE_CHECKMATE_TCC */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:

