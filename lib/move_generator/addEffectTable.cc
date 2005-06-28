#include "osl/move_generator/addEffectTable.h"
#include "osl/ptypeTable.h"
#include "osl/boardTable.h"

namespace osl
{
  /**
   * nearMaskLong, nearMaskPBISHOP, nearMaskPROOKも定義すべし
   */
  static const NearMask nearMaskOf(Ptype ptype,int dx, int dy,bool isPromote){
    unsigned int mask=0;
    /**
     * 自分が動いて元のマスに利きをつける手は生成しない
     */
    if (dx==0 && dy==0)
      return NearMask::makeDirect(mask);
    for (int i=0;i<=SHORT_DIRECTION_MAX;i++){
      /* まずはその方向から利きがあるか? */
      Direction dir=static_cast<Direction>(i);
      /** longの利きも可にするのはやめた */
      if ((Ptype_Table.getMoveMask(isPromote ? promote(ptype) : ptype)&
	  dirToMask(dir))==0) continue;
      /* 次にそこに移動できるか */
      /* offsetForBlack = target - piece */
      /* Direction_Table.offsetForBlack = target - middle */
      /* offset = middle-piece */
      int dx1=dx-Board_Table.getDxForBlack(dir);
      int dy1=dy-Board_Table.getDyForBlack(dir);
      if (dx1<-8 || 8<dx1 || dy1<-8 || 8<dy1) continue;
      const Offset32 offset32(dx1,dy1);
      const EffectContent effect
	=Ptype_Table.getEffect(newPtypeO(BLACK,ptype),offset32);
      if (effect.hasEffect()){
	/** 
	 * 一直線の利きの間が block されているものは除く 
	 * その場合は別のルーチンで処理する
	 */
	Direction dir1=Board_Table.getLongDirection<BLACK>(offset32);
	/** dir1がshortか，またはdirと方向の違うlong */
	if ((Ptype_Table.getMoveMask(ptype) &(1<<dir1))==0 ||
	   longToShort(dir1)!=dir){
	  mask |= dirToMask(dir);
	}
      }
    }
    return NearMask::makeDirect(mask);
  }
namespace move_generator
{
  /**
   * offsetForBlackは pos - from
   */
  void AddEffectTable::setNearMaskLong(Ptype ptype,int offsetX, int offsetY){
    /**
     * 自分が動いて元のマスに利きをつける手は生成しない
     */
    if (offsetX==0 && offsetY==0)
      return;
    Offset32 offset32ForBlack(offsetX,offsetY);
    /**
     * 既に短い利きがある時は手を生成しない．
     */
    const EffectContent
      effect=Ptype_Table.getEffect(newPtypeO(BLACK,ptype),
					  offset32ForBlack);
    if (effect.hasUnblockableEffect()) return;
    unsigned int maskLong=0,maskPBISHOP=0,maskPROOK=0;
    for (int i=0;i<=SHORT_DIRECTION_MAX;i++){
      /* まずはその方向から利きがあるか? */
      Direction dir=static_cast<Direction>(i);
      Direction longDir=shortToLong(dir);
      if ((Ptype_Table.getMoveMask(ptype)&dirToMask(longDir))==0) continue;
      /* 次にそこに移動できるか */
      int offsetX1=Board_Table.getDxForBlack(dir);
      int offsetY1=Board_Table.getDyForBlack(dir);
      for (size_t j=1;j<=8;j++){
	int x=offsetX-offsetX1*j;
	int y=offsetY-offsetY1*j;
	Offset offset2FromPos=newOffset(x-offsetX,y-offsetY);
	if (x<-8 || 8<x || y<-8 || 8<y) goto retry;
	Offset offset2=newOffset(x,y);
	Offset offset3=Board_Table.getShortOffset(Offset32(x,y));
	if (offset3.zero()) continue;
	Direction dir1=Board_Table.getLongDirection<BLACK>(Offset32(x,y));
	/** offset3がnon-nullでも桂馬のoffsetのことがある */
	if (dir1==longDir || 
	   longDir==Board_Table.getLongDirection<BLACK>(Offset32(-x,-y)))
	  goto retry;
	if (isShort(dir1)) continue;
	if (offset2==offset3 &&
	   (Ptype_Table.getMoveMask(ptype)&dirToMask(longToShort(dir1)))!=0){
	  assert(ptype==PROOK || ptype==PBISHOP);
	  if (ptype==PROOK){
	    if (j==1)
	      maskPROOK|=dirToMask(dir);
	    else
	      maskPROOK|=dirToMask(dir)<<16;
	    offsetPROOK[offset32ForBlack.index()][i]=offset2FromPos;
	    break;
	  }
	  else{ /**  ptype==PBISHOP) */
	    if (j==1)
	      maskPBISHOP|=dirToMask(dir);
	    else
	      maskPBISHOP|=dirToMask(dir)<<16;
	    offsetPBISHOP[offset32ForBlack.index()][i]=offset2FromPos;
	    break;
	  }
	}
	else if ((Ptype_Table.getMoveMask(ptype)&dirToMask(dir1))!=0){
	  if (j==1)
	    maskLong|=dirToMask(dir);
	  else
	    maskLong|=dirToMask(dir)<<16;
	  offsetLong[ptype][offset32ForBlack.index()][i]=offset2FromPos;
	  break;
	}
      }
    retry:;
    }
    nearMaskLong[ptype][offset32ForBlack.index()]=NearMask::makeDirect(maskLong);
    if (ptype==PBISHOP)
      nearMaskPBISHOP[offset32ForBlack.index()]=NearMask::makeDirect(maskPBISHOP);
    else if (ptype==PROOK)
      nearMaskPROOK[offset32ForBlack.index()]=NearMask::makeDirect(maskPROOK);
  }
  AddEffectTable::AddEffectTable()
  {
    nearMaskPBISHOP.fill();
    offsetPBISHOP.fill();
    nearMaskPROOK.fill();
    offsetPROOK.fill();
    for (int i=PTYPE_MAX;i>=PTYPE_PIECE_MIN;i--){
      Ptype ptype=static_cast<Ptype>(i);
      nearMask[i].fill();
      nearMaskWithPromote[i].fill();
      nearMaskLong[i].fill();
      offsetLong[i].fill();
      for (int dx= -8;dx<=8;dx++){
	for (int dy= -8;dy<=8;dy++){
	  Offset32 offset32(dx,dy);
	  int index=offset32.index();
	  nearMask[i][index]=nearMaskOf(ptype,dx,dy,false);
	  if (canPromote(ptype))
	    nearMaskWithPromote[i][index]=nearMaskOf(ptype,dx,dy,true);
	  if (Ptype_Table.hasLongMove(ptype)){
	    setNearMaskLong(ptype,dx,dy);
	  }
	}
      }
    }
  }
} // namespace move_generator
} // namespace osl

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
