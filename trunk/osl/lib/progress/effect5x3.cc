/* effect5x3.cc
 */
#include "osl/progress/effect5x3.h"
#include "osl/progress/effect5x3Table.h"
#include "osl/pieceStand.h"
#include <iostream>
int osl::progress::
Effect5x3::makeProgress(Player defense, const NumEffectState& state,
			Position king)
{
  
  const Position center = Centering5x3::adjustCenter(king);

  const Player attack = alt(defense);

  const int min_x = center.x() - 2;
  const int max_x = center.x() + 2;
  const int min_y = center.y() - 1;
  const int max_y = center.y() + 1;

  // 利き
  int sum_effect = 0;

  for (int x=min_x; x<=max_x; ++x)
    {
      for (int y=min_y; y<=max_y; ++y)
	{
	  const Position target(x,y);
	  sum_effect += state.countEffect(attack, target);
	}
    }

  // 持駒
  int sum_pieces = 0;
  for (size_t i=0; i<PieceStand::order.size(); ++i) {
    const Ptype ptype = PieceStand::order[i];
    sum_pieces += state.countPiecesOnStand(attack, ptype)
      * Effect5x3_Table.piecesOnStand(ptype);
  }
  return sum_effect * 8 + sum_pieces;
}

namespace osl
{
  namespace progress
  {
    namespace
    {
      /**
       * 5x3領域にいくつ入るかを数える.
       * 8倍されたものを返す
       * @param checkPass(template) - passを有効にするかどうか
       * @param state - 盤面
       * @param pos - 利きの始まる場所
       * @param offset - 利きの方向に対応したoffset
       * @param minIndex - 5x3領域の始まるindex
       * @param maxIndex - 5x3領域の最後のindex
       * @param pass - ここの位置は空白として扱う
       */
      template<bool checkPass>
      inline int 
      countLongEffect(NumEffectState const& state,Position pos,
		      Offset offset, int minIndex,int maxIndex,
		      Position pass=Position::STAND())
      {
	int ret=0;
	pos+=offset;
	int j;
	for(j=1;j<minIndex;j++,pos+=offset){
	  if(!state.getPieceAt(pos).isEmpty() && (!checkPass || pos!=pass))
	    return 0;
	}
	for(;j<=maxIndex;j++,pos+=offset){
	  ret+=8;
	  if(!state.getPieceAt(pos).isEmpty() && (!checkPass || pos!=pass)){
	    return ret;
	  }
	}
	return ret;
      }

      /**
       * 5x3領域にいくつ入るかを数える.
       * 8倍されたものを返す
       * @param state - 盤面
       * @param pos - 利きの始まる場所
       * @param offset - 利きの方向に対応したoffset
       * @param minIndex - 5x3領域の始まるindex
       * @param maxIndex - 5x3領域の最後のindex
       * @param block - ここの位置は駒として扱う
       */
      inline int 
      countLongEffectAfter(NumEffectState const& state,Position pos,
			   Offset offset, int minIndex,int maxIndex,
			   Position block)
      {
	int ret=0;
	pos+=offset;
	int j;
	for(j=1;j<minIndex;j++,pos+=offset){
	  if(!state.getPieceAt(pos).isEmpty() || pos == block)
	    return 0;
	}
	for(;j<=maxIndex;j++,pos+=offset){
	  ret+=8;
	  if(!state.getPieceAt(pos).isEmpty() || pos == block){
	    return ret;
	  }
	}
	return ret;
      }
      /**
       * 盤面上の駒が5x3領域に与える影響.
       * @param state - 移動前の状態
       * @param ptypeO - 駒のタイプ
       * @param from - 駒の位置
       * @param kp - centering5x3後の玉の位置
       * @param pass - ここの位置は空白として扱う
       * @param pass - この位置はstateがなんであれ空白と見なす
       */
      template<bool checkPass>
      inline int onBoardEffect(const NumEffectState& state,
			       PtypeO ptypeO, Position from, 
			       Position kp, 
			       Position pass=Position::STAND())
      {
	Offset32 offset32(kp,from);
	// 短い利きによる数
	int ret=Effect5x3_Table.countShortEffect(ptypeO,offset32);
	// 長い利き
	LongEffect4 const& longEffect4=
	  Effect5x3_Table.getLongEffect(ptypeO,offset32);
	for(int i=0;i<4;i++){
	  Offset offset=longEffect4[i].offset;
	  if(offset.zero())break;
	  ret+=countLongEffect<checkPass>(state,from,offset,
					  longEffect4[i].minIndex,
					  longEffect4[i].maxIndex,pass);
	}
	return ret;
      }

      /**
       * 盤面上の駒が5x3領域に与える影響.
       * @param state - 移動後の状態
       * @param ptypeO - 駒のタイプ
       * @param from - 駒の位置
       * @param kp - centering5x3後の玉の位置
       * @param block - ここの位置は駒として扱う
       */
      inline int onBoardEffectAfter(const NumEffectState& state,
				    PtypeO ptypeO, Position from, 
				    Position kp, 
				    Position block)
      {
	Offset32 offset32(kp,from);
	// 短い利きによる数
	int ret=Effect5x3_Table.countShortEffect(ptypeO,offset32);
	// 長い利き
	LongEffect4 const& longEffect4=
	  Effect5x3_Table.getLongEffect(ptypeO,offset32);
	for(int i=0;i<4;i++){
	  Offset offset=longEffect4[i].offset;
	  if(offset.zero())break;
	  ret+=countLongEffectAfter(state,from,offset,
				    longEffect4[i].minIndex,
				    longEffect4[i].maxIndex,block);
	}
	return ret;
      }

      /**
       * blockにより5x3領域に与える影響の変化.
       * @param state - 移動前の状態
       * @param pl - このプレイヤーの利きが重要
       * @param from - 移動前の駒の位置
       * @param to - 移動後の駒の位置
       * @param kp - centering5x3後の玉の位置
       */
      inline int blockingEffect(NumEffectState const& state,Player pl,
				Position from, Position to, Position kp,
				mask_t removeMask=mask_t())
      {
	mask_t eFrom=
	  state.getOnBoardMask(pl).getMask(PtypeFuns<ROOK>::indexNum) &
	  (state.getEffect(from).getMask(PtypeFuns<ROOK>::indexNum)>>8);
	mask_t eTo=
	  state.getOnBoardMask(pl).getMask(PtypeFuns<ROOK>::indexNum) &
	  (state.getEffect(to).getMask(PtypeFuns<ROOK>::indexNum)>>8);
	mask_t e3=(eFrom|eTo)&
	  mask_t::makeDirect(
			     PtypeFuns<ROOK>::indexMask |
			     PtypeFuns<BISHOP>::indexMask |
			     PtypeFuns<LANCE>::indexMask
			     ) & ~removeMask;
	int ret=0;
	while(!e3.none()){
	  int num1=e3.takeOneBit();
	  int num=num1+((PtypeFuns<ROOK>::indexNum)<<5);
	  Piece p=state.getPieceOf(num);
	  assert(p.isPiece());
	  assert(p.owner()==pl);
	  Position longPos=p.position();
	  Direction dFrom=
	    Board_Table.getLongDirection<BLACK>(Offset32(from,longPos));
	  Direction dTo=
	    Board_Table.getLongDirection<BLACK>(Offset32(to,longPos));
	  if(dFrom==dTo){
	    assert(dFrom!=0);
	    Direction d=longToShort(dFrom);
	    LongEffect const& blockEffectFrom=
	      Effect5x3_Table.getBlockEffect(d,Offset32(kp,from));
	    Offset offsetFrom=blockEffectFrom.offset;
	    if(!offsetFrom.zero()){
	      ret+=countLongEffect<true>(state,from,offsetFrom,
					 blockEffectFrom.minIndex,
					 blockEffectFrom.maxIndex,to);
	    }
	    LongEffect const& blockEffectTo=
	      Effect5x3_Table.getBlockEffect(d,Offset32(kp,to));
	    Offset offsetTo=blockEffectTo.offset;
	    if(!offsetTo.zero()){
	      ret-=countLongEffect<true>(state,to,offsetTo,
					 blockEffectTo.minIndex,
					 blockEffectTo.maxIndex,from);
	    }
	  }
	  else {
	    if((eFrom.value()&((mask_int_t)1<<num1))!=0){
	      assert(dFrom!=0);
	      Direction d=longToShort(dFrom);
	      LongEffect const& blockEffectFrom=
		Effect5x3_Table.getBlockEffect(d,Offset32(kp,from));
	      Offset offsetFrom=blockEffectFrom.offset;
	      if(!offsetFrom.zero()){
		ret+=countLongEffect<false>(state,from,offsetFrom,
					    blockEffectFrom.minIndex,
					    blockEffectFrom.maxIndex);
	      }
	    }
	    if((eTo.value()&((mask_int_t)1<<num1))!=0){
	      assert(dTo!=0);
	      Direction d=longToShort(dTo);
	      LongEffect const& blockEffectTo=
		Effect5x3_Table.getBlockEffect(d,Offset32(kp,to));
	      Offset offsetTo=blockEffectTo.offset;
	      if(!offsetTo.zero()){
		ret-=countLongEffect<false>(state,to,offsetTo,
					    blockEffectTo.minIndex,
					    blockEffectTo.maxIndex);
	      }
	    }
	  }
	}
	return ret;
      }

      /**
       * dropの際のblockによる5x3領域に与える影響の変化.
       * @param state - 移動前の状態
       * @param pl - このプレイヤーの利きが重要
       * @param to - drop後の駒の位置
       * @param kp - centering5x3後の玉の位置
       */
      inline int blockingEffect(NumEffectState const& state,Player pl,
				Position to, Position kp, 
				mask_t removeMask=mask_t())
      {
	mask_t e1=state.getOnBoardMask(pl).getMask(PtypeFuns<ROOK>::indexNum);
	// (>> 8) => long effect (see numBitmapEffect.h)
	mask_t e2=state.getEffect(to).getMask(PtypeFuns<ROOK>::indexNum)>>8;
	mask_t e3=e1 & e2 &mask_t::makeDirect(
					      PtypeFuns<ROOK>::indexMask |
					      PtypeFuns<BISHOP>::indexMask |
					      PtypeFuns<LANCE>::indexMask
					      ) &
	  ~removeMask;
	// e3: {piece p|p is owned by pl, p has effect to to, p not in removeMask}
	int ret=0;
	while(!e3.none()){
	  int num=e3.takeOneBit()+((PtypeFuns<ROOK>::indexNum)<<5);
	  Piece p=state.getPieceOf(num);
	  assert(p.isPiece());
	  assert(p.owner()==pl);
	  Position longPos=p.position();
	  Direction d=Board_Table.getLongDirection<BLACK>(Offset32(to,longPos));
	  assert(isLong(d));
	  d=longToShort(d);
	  LongEffect const& blockEffect=
	    Effect5x3_Table.getBlockEffect(d,Offset32(kp,to));
	  Offset offset=blockEffect.offset;
	  if(offset.zero()) continue;
	  ret-=countLongEffect<false>(state,to,offset,blockEffect.minIndex,
				      blockEffect.maxIndex);
	}
	return ret;
      }
    }
  }
}

void osl::progress::
Effect5x3::doSimpleMove(const NumEffectState& state,
			Position from, Position to,  int promote_mask)
{
  Player pl0=state.getTurn();
  Player pl1=alt(pl0);
  Position kp0=Centering5x3::adjustCenter(state.getKingPosition(pl0));
  Position kp1=Centering5x3::adjustCenter(state.getKingPosition(pl1));
  Piece p=state.getPieceAt(from);
  PtypeO ptypeO0=p.ptypeO();
  PtypeO ptypeO1=promoteWithMask(ptypeO0,promote_mask);
  if(getPtype(ptypeO0)==KING &&
     Centering5x3::adjustCenter(from)!=Centering5x3::adjustCenter(to)){
    progresses[playerToIndex(pl0)]=makeProgress(pl0,state,to);
    assert(kp0==Centering5x3::adjustCenter(from));
    kp0=Centering5x3::adjustCenter(to);
  }
  // 元の地点の利きの合計(長い利き，短い利き)
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]-=
    onBoardEffect<false>(state,ptypeO0,from,kp1);
  // 移動後の地点の利きの合計(長い利き，短い利き)
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]+=
    onBoardEffect<true>(state,ptypeO1,to,kp1,from);
  // ブロックした駒の差分
  // 両方の5x3について
  PieceMask pieceMask;
  // 自分自身をブロックしたつもりになることをやめる
  pieceMask.set(p.number());
  mask_t removeMask=pieceMask.getMask(PtypeFuns<ROOK>::indexNum);
  int val=blockingEffect(state,pl0,from,to,kp1,removeMask);
  progresses[playerToIndex(pl1)]+=val;
  progresses[playerToIndex(pl0)]+=blockingEffect(state,pl1,from,to,kp0);
}

void osl::progress::
Effect5x3::doDropMove(const NumEffectState& state,Position to,Ptype ptype)
{
  Player pl0=state.getTurn();
  Player pl1=alt(pl0);
  Position kp0=Centering5x3::adjustCenter(state.getKingPosition(pl0));
  Position kp1=Centering5x3::adjustCenter(state.getKingPosition(pl1));
  PtypeO ptypeO=newPtypeO(pl0,ptype);
  // 移動後の地点の利きの合計(長い利き，短い利き)
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]+=onBoardEffect<false>(state,ptypeO,to,kp1);
  // ブロックした駒の差分
  // 両方の5x3について
  progresses[playerToIndex(pl1)]+=blockingEffect(state,pl0,to,kp1);
  progresses[playerToIndex(pl0)]+=blockingEffect(state,pl1,to,kp0);
  // 手放した駒による差分
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]-=Effect5x3_Table.piecesOnStand(ptype);
}

void osl::progress::
Effect5x3::doCaptureMove(const NumEffectState& state,
			 Position from, Position to, 
			 Piece victim,int promote_mask)
{
  Player pl0=state.getTurn();
  Player pl1=alt(pl0);
  Position kp0=Centering5x3::adjustCenter(state.getKingPosition(pl0));
  Position kp1=Centering5x3::adjustCenter(state.getKingPosition(pl1));
  Piece p=state.getPieceAt(from);
  PtypeO ptypeO0=p.ptypeO();
  PtypeO ptypeO1=promoteWithMask(ptypeO0,promote_mask);
  if(getPtype(ptypeO0)==KING &&
    Centering5x3::adjustCenter(from)!=Centering5x3::adjustCenter(to)){
    progresses[playerToIndex(pl0)]=makeProgress(pl0,state,to);
    assert(kp0==Centering5x3::adjustCenter(from));
    kp0=Centering5x3::adjustCenter(to);
  }
  // 元の地点の利きの合計(長い利き，短い利き)
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]-=onBoardEffect<false>(state,ptypeO0,from,kp1);
  // 移動後の地点の利きの合計(長い利き，短い利き)
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]+=onBoardEffect<true>(state,ptypeO1,to,kp1,from);
  // captureした駒の利きの合計(長い利き, 短い利き)
  // 自玉の5x3について
  progresses[playerToIndex(pl0)]-=onBoardEffect<false>(state,victim.ptypeO(),to,kp0);
  // ブロックしていた駒による利きは除く
  // ブロックを解いた駒の差分
  // 両方の5x3について
  progresses[playerToIndex(pl1)]-=blockingEffect(state,pl0,from,kp1);
  PieceMask pieceMask;
  pieceMask.set(state.getPieceAt(to).number());
  mask_t removeMask=pieceMask.getMask(PtypeFuns<ROOK>::indexNum);
  progresses[playerToIndex(pl0)]-=blockingEffect(state,pl1,from,kp0,removeMask);
  // captureした駒による差分
  // 相手玉の5x3について
  progresses[playerToIndex(pl1)]+=Effect5x3_Table.piecesOnStand(unpromote(victim.ptype()));
}

void osl::progress::
Effect5x3::update(const NumEffectState& new_state, Move last_move)
{
  Player pl1=new_state.getTurn();	// new turn
  Player pl0=alt(pl1);		// old turn, moved
  Position kp0=Centering5x3::adjustCenter(new_state.getKingPosition(pl0)); // moved k
  Position kp1=Centering5x3::adjustCenter(new_state.getKingPosition(pl1)); // alt k
  const Position from = last_move.from();
  const Position to = last_move.to();
  if (last_move.isDrop()) {
    PtypeO ptypeO=last_move.ptypeO();
    // 移動後の地点の利きの合計(長い利き，短い利き)
    // 相手玉の5x3について
    progresses[playerToIndex(pl1)]+=onBoardEffect<false>(new_state,ptypeO,to,kp1);
    // ブロックした駒の差分
    // 両方の5x3について
    progresses[playerToIndex(pl1)]+=blockingEffect(new_state,pl0,to,kp1);
    progresses[playerToIndex(pl0)]+=blockingEffect(new_state,pl1,to,kp0);
    // 手放した駒による差分
    // 相手玉の5x3について
    progresses[playerToIndex(pl1)]-=Effect5x3_Table.piecesOnStand(last_move.ptype());
  }
  else {
    // not drop
    Piece p=new_state.getPieceAt(to);
    PtypeO ptypeO0=last_move.oldPtypeO();
    PtypeO ptypeO1=last_move.ptypeO();
    const bool king_moved = getPtype(ptypeO0)==KING &&
      Centering5x3::adjustCenter(from)!=Centering5x3::adjustCenter(to);
    if (king_moved) {
      progresses[playerToIndex(pl0)]=makeProgress(pl0,new_state,to);
      assert(kp0==Centering5x3::adjustCenter(to));
    }
    if (last_move.capturePtype() != PTYPE_EMPTY) {      
      // 元の地点の利きの合計(長い利き，短い利き)
      // 相手玉の5x3について
      progresses[playerToIndex(pl1)]-=onBoardEffect<false>(new_state,ptypeO0,from,kp1);	// to niha koma ga atta
      // 移動後の地点の利きの合計(長い利き，短い利き)
      // 相手玉の5x3について
      progresses[playerToIndex(pl1)]+=onBoardEffect<false>(new_state,ptypeO1,to,kp1);
      // captureした駒の利きの合計(長い利き, 短い利き)
      // 自玉の5x3について
      if (! king_moved)
	progresses[playerToIndex(pl0)]-=onBoardEffectAfter(new_state,last_move.capturePtypeO(),to,kp0, from);
      // ブロックしていた駒による利きは除く
      // ブロックを解いた駒の差分
      // 両方の5x3について ayashii
      PieceMask pieceMask;
      pieceMask.set(new_state.getPieceAt(to).number());
      mask_t removeMask=pieceMask.getMask(PtypeFuns<ROOK>::indexNum);
      if (! king_moved)
	progresses[playerToIndex(pl0)]-=blockingEffect(new_state,pl1,from,kp0,removeMask);
      progresses[playerToIndex(pl1)]-=blockingEffect(new_state,pl0,from,kp1,removeMask);
      // captureした駒による差分
      // 相手玉の5x3について
      progresses[playerToIndex(pl1)]+=Effect5x3_Table.piecesOnStand(unpromote(last_move.capturePtype()));
    }
    else {
      // 元の地点の利きの合計(長い利き，短い利き)
      // 相手玉の5x3について
      progresses[playerToIndex(pl1)]-=
	onBoardEffect<true>(new_state,ptypeO0,from,kp1,to);
      // 移動後の地点の利きの合計(長い利き，短い利き)
      // 相手玉の5x3について
      progresses[playerToIndex(pl1)]+=
	onBoardEffect<false>(new_state,ptypeO1,to,kp1);
      // ブロックした駒の差分
      // 両方の5x3について
      PieceMask pieceMask;
      // 自分自身をブロックしたつもりになることをやめる
      pieceMask.set(p.number());
      mask_t removeMask=pieceMask.getMask(PtypeFuns<ROOK>::indexNum);
      int val=blockingEffect(new_state,pl0,from,to,kp1,removeMask);
      progresses[playerToIndex(pl1)]+=val;
      if (! king_moved)
	progresses[playerToIndex(pl0)]+=blockingEffect(new_state,pl1,from,to,kp0);
    }
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
