#include "osl/addEffectTable.h"

namespace osl{
  /**
   * nearMaskLong, nearMaskPBISHOP, nearMaskPROOKも定義すべし
   */
  unsigned int nearMaskOf(Ptype ptype,Offset offsetForBlack,bool isPromote){
    unsigned int mask=0;
    /**
     * 自分が動いて元のマスに利きをつける手は生成しない
     */
    if(offsetForBlack==OFFSET_ZERO)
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
      Offset offset=offsetForBlack-directionTable.getOffsetForBlack(dir);
      if(static_cast<int>(offset)<-(8*BOARD_WIDTH+8) ||
	 static_cast<int>(offset)>(8*BOARD_WIDTH+8)) continue;
      EffectContent effectContent=ptypeTable.getEffect(newPtypeO(BLACK,ptype),offset);
#if 1
      if(hasEffect(effectContent)){
	/** 
	 * 一直線の利きの間が block されているものは除く 
	 * その場合は別のルーチンで処理する
	 */
	Direction dir1=directionTable.getLongDirection<BLACK>(offset);
	/** dir1がshortか，またはdirと方向の違うlong */
	if((ptypeTable.getMoveMask(ptype) &(1<<dir1))==0 ||
	   longToShort(dir1)!=dir){
	  mask |= dirToMask(dir);
	}
      }
#else
      if(hasEffect(effectContent) &&
	 (directEffect(effectContent) ||
	  effectOffset(effectContent)==offset)){
	mask |= dirToMask(dir);
      }
#endif
    }
    return mask;
  }
  /**
   * offsetForBlackは pos - from
   */
  void AddEffectTable::setNearMaskLong(Ptype ptype,Offset offsetForBlack){
    unsigned int maskLong=0,maskPBISHOP=0,maskPROOK=0;
    int offsetX=getX(offsetForBlack);
    int offsetY=getY(offsetForBlack);
#if 1
    if(ptype==PROOK && offsetX== -3 && offsetY == -1){
      maskLong=0;
    }
#endif
    for(int i=0;i<=SHORT_DIRECTION_MAX;i++){
      /* まずはその方向から利きがあるか? */
      Direction dir=static_cast<Direction>(i);
      Direction longDir=shortToLong(dir);
      if((ptypeTable.getMoveMask(ptype)&dirToMask(longDir))==0) continue;
      /* 次にそこに移動できるか */
      Offset offset1= directionTable.getOffsetForBlack(dir);
      int offsetX1=getX(offset1);
      int offsetY1=getY(offset1);
      for(size_t j=1;j<=8;j++){
	int x=offsetX-offsetX1*j;
	int y=offsetY-offsetY1*j;
	Offset offset2FromPos=newOffset(x-offsetX,y-offsetY);
	if(x<-8 || 8<x || y<-8 || 8<y) goto retry;
	Offset offset2=newOffset(x,y);
	Offset offset3=directionTable.getShortOffset(offset2);
	if(offset3==0) continue;
	Direction dir1=directionTable.getLongDirection<BLACK>(offset3);
	/** offset3がnon-nullでも桂馬のoffsetのことがある */
	if(dir1==longDir || 
	   longDir==directionTable.getLongDirection<BLACK>(-offset3))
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
	    offsetPROOK[static_cast<int>(offsetForBlack)+8*BOARD_WIDTH+8][i]=offset2FromPos;
	    break;
	  }
	  else{ /**  ptype==PBISHOP) */
	    if(j==1)
	      maskPBISHOP|=dirToMask(dir);
	    else
	      maskPBISHOP|=dirToMask(dir)<<16;
	    offsetPBISHOP[static_cast<int>(offsetForBlack)+8*BOARD_WIDTH+8][i]=offset2FromPos;
	    break;
	  }
	}
	else if((ptypeTable.getMoveMask(ptype)&dirToMask(dir1))!=0){
	  if(j==1)
	    maskLong|=dirToMask(dir);
	  else
	    maskLong|=dirToMask(dir)<<16;
	  offsetLong[ptype][static_cast<int>(offsetForBlack)+8*BOARD_WIDTH+8][i]=offset2FromPos;
	  break;
	}
      }
    retry:;
    }
    nearMaskLong[ptype][static_cast<int>(offsetForBlack)+8*BOARD_WIDTH+8]=maskLong;
    if(ptype==PBISHOP)
      nearMaskPBISHOP[static_cast<int>(offsetForBlack)+8*BOARD_WIDTH+8]=maskPBISHOP;
    else if(ptype==PROOK)
      nearMaskPROOK[static_cast<int>(offsetForBlack)+8*BOARD_WIDTH+8]=maskPROOK;
  }
  AddEffectTable::AddEffectTable(){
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
      for(int j=0;j<(8*BOARD_WIDTH+8)*2+1;j++){
	/** target - from */
	Offset o=static_cast<Offset>(j-(8*BOARD_WIDTH+8));
	nearMask[i][j]=nearMaskOf(ptype,o,false);
	if(canPromote(ptype))
	  nearMaskWithPromote[i][j]=nearMaskOf(ptype,o,true);
	if(ptypeTable.hasLongMove(ptype)){
	  setNearMaskLong(ptype,o);
	}
      }
    }
  }
  AddEffectTable addEffectTable;
}
