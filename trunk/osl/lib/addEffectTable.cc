#include "osl/addEffectTable.h"

namespace osl{
  /**
   * nearMaskLong, nearMaskPBISHOP, nearMaskPROOKも定義すべし
   */
  static unsigned int nearMaskOf(Ptype ptype,int dx, int dy,bool isPromote){
    unsigned int mask=0;
    /**
     * 自分が動いて元のマスに利きをつける手は生成しない
     */
    if(dx==0 && dy==0)
      return mask;
    for(int i=0;i<=SHORT_DIRECTION_MAX;i++){
      /* まずはその方向から利きがあるか? */
      Direction dir=static_cast<Direction>(i);
      /** longの利きも可にするのはやめた */
      if((ptypeTable.getMoveMask(isPromote ? promote(ptype) : ptype)&
	  dirToMask(dir))==0) continue;
      /* 次にそこに移動できるか */
      /* offsetForBlack = target - piece */
      /* directionTable.offsetForBlack = target - middle */
      /* offset = middle-piece */
      int dx1=dx-directionTable.getDxForBlack(dir);
      int dy1=dy-directionTable.getDyForBlack(dir);
      if(dx1<-8 || 8<dx1 || dy1<-8 || 8<dy1) continue;
      Offset32 offset32=newOffset32(dx1,dy1);
      EffectContent effectContent=ptypeTable.getEffect(newPtypeO(BLACK,ptype),offset32);
      if(hasEffect(effectContent)){
	/** 
	 * 一直線の利きの間が block されているものは除く 
	 * その場合は別のルーチンで処理する
	 */
	Direction dir1=directionTable.getLongDirection<BLACK>(offset32);
	/** dir1がshortか，またはdirと方向の違うlong */
	if((ptypeTable.getMoveMask(ptype) &(1<<dir1))==0 ||
	   longToShort(dir1)!=dir){
	  mask |= dirToMask(dir);
	}
      }
    }
    return mask;
  }
  /**
   * offsetForBlackは pos - from
   */
  void AddEffectTable::setNearMaskLong(Ptype ptype,int offsetX, int offsetY){
    /**
     * 自分が動いて元のマスに利きをつける手は生成しない
     */
    if(offsetX==0 && offsetY==0)
      return;
    Offset32 offset32ForBlack=newOffset32(offsetX,offsetY);
    /**
     * 既に短い利きがある時は手を生成しない．
     */
    EffectContent effectContent=ptypeTable.getEffect(newPtypeO(BLACK,ptype),
						     offset32ForBlack);
    if (hasDirectEffect(effectContent)) return;
    unsigned int maskLong=0,maskPBISHOP=0,maskPROOK=0;
    for(int i=0;i<=SHORT_DIRECTION_MAX;i++){
      /* まずはその方向から利きがあるか? */
      Direction dir=static_cast<Direction>(i);
      Direction longDir=shortToLong(dir);
      if((ptypeTable.getMoveMask(ptype)&dirToMask(longDir))==0) continue;
      /* 次にそこに移動できるか */
      int offsetX1=directionTable.getDxForBlack(dir);
      int offsetY1=directionTable.getDyForBlack(dir);
      for(size_t j=1;j<=8;j++){
	int x=offsetX-offsetX1*j;
	int y=offsetY-offsetY1*j;
	Offset offset2FromPos=newOffset(x-offsetX,y-offsetY);
	if(x<-8 || 8<x || y<-8 || 8<y) goto retry;
	Offset offset2=newOffset(x,y);
	Offset offset3=directionTable.getShortOffset(newOffset32(x,y));
	if(offset3==0) continue;
	Direction dir1=directionTable.getLongDirection<BLACK>(newOffset32(x,y));
	/** offset3がnon-nullでも桂馬のoffsetのことがある */
	if(dir1==longDir || 
	   longDir==directionTable.getLongDirection<BLACK>(newOffset32(-x,-y)))
	  goto retry;
	if(isShort(dir1)) continue;
	if(offset2==offset3 &&
	   (ptypeTable.getMoveMask(ptype)&dirToMask(longToShort(dir1)))!=0){
	  assert(ptype==PROOK || ptype==PBISHOP);
	  if(ptype==PROOK){
	    if(j==1)
	      maskPROOK|=dirToMask(dir);
	    else
	      maskPROOK|=dirToMask(dir)<<16;
	    offsetPROOK[offset32ForBlack-OFFSET32_MIN][i]=offset2FromPos;
	    break;
	  }
	  else{ /**  ptype==PBISHOP) */
	    if(j==1)
	      maskPBISHOP|=dirToMask(dir);
	    else
	      maskPBISHOP|=dirToMask(dir)<<16;
	    offsetPBISHOP[offset32ForBlack-OFFSET32_MIN][i]=offset2FromPos;
	    break;
	  }
	}
	else if((ptypeTable.getMoveMask(ptype)&dirToMask(dir1))!=0){
	  if(j==1)
	    maskLong|=dirToMask(dir);
	  else
	    maskLong|=dirToMask(dir)<<16;
	  offsetLong[ptype][offset32ForBlack-OFFSET32_MIN][i]=offset2FromPos;
	  break;
	}
      }
    retry:;
    }
    nearMaskLong[ptype][offset32ForBlack-OFFSET32_MIN]=maskLong;
    if(ptype==PBISHOP)
      nearMaskPBISHOP[offset32ForBlack-OFFSET32_MIN]=maskPBISHOP;
    else if(ptype==PROOK)
      nearMaskPROOK[offset32ForBlack-OFFSET32_MIN]=maskPROOK;
  }
  AddEffectTable::AddEffectTable(){
    /**
     * 中で使うテーブルを初期化
     */
    directionTable.init();
    /** 
     * まずはクリア
     * carrayでは不要? */
    nearMaskPBISHOP.clear();
    offsetPBISHOP.clear();
    nearMaskPROOK.clear();
    offsetPROOK.clear();
    for(int i=PTYPE_MAX;i>=PTYPE_PIECE_MIN;i--){
      Ptype ptype=static_cast<Ptype>(i);
      nearMask[i].clear();
      nearMaskWithPromote[i].clear();
      nearMaskLong[i].clear();
      offsetLong[i].clear();
      for(int dx= -8;dx<=8;dx++){
	for(int dy= -8;dy<=8;dy++){
	  Offset32 offset32=newOffset32(dx,dy);
	  int index=offset32-OFFSET32_MIN;
	  nearMask[i][index]=nearMaskOf(ptype,dx,dy,false);
	  if(canPromote(ptype))
	    nearMaskWithPromote[i][index]=nearMaskOf(ptype,dx,dy,true);
	  if(ptypeTable.hasLongMove(ptype)){
	    setNearMaskLong(ptype,dx,dy);
	  }
	}
      }
    }
  }
  DirectionTable directionTable;
  AddEffectTable addEffectTable;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
