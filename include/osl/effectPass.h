#ifndef _EFFECT_PASS_H
#define _EFFECT_PASS_H
#include "direction.h"
#include "ptype.h"
#include "piece.h"
#include "board.h"
#include <iomanip>
namespace osl{
  // 黒の効き
  // ビット 0-7は各方向のパスが抜けるかどうか?
  // ビット 8-15は各方向のパスを1つのばすかどうか
  // 白の効き
  // ビット 16-23は各方向(黒から見た)のパスが抜けるかどうか?
  // ビット 24-31は各方向(黒から見た)のパスを1つのばすかどうか
  enum EffectPass{
    EFFECT_PASS__MIN=0,
    EFFECT_PASS_EMPTY=0x00ff00ff,
    EFFECT_PASS__MAX=0xffffffff
  };
  
  class PtypeOToEffectPass{
  protected:
    EffectPass masks[PTYPEO_SIZE];
  public:
    PtypeOToEffectPass(){
      init();
    }
    void init(){
      std::fill(&masks[0],&masks[PTYPEO_SIZE],static_cast<EffectPass>(0));
      masks[PTYPEO_EMPTY-PTYPEO_MIN]=EFFECT_PASS_EMPTY;
      ptypeTable.init();
      for(int pl= -1;pl<=0;pl++){
	Player player=static_cast<Player>(pl);
	int plIndex=playerToIndex(player);
	for(int i=static_cast<int>(PPAWN);i<=static_cast<int>(RUKE);i++){
	  Ptype ptype=static_cast<Ptype>(i);
	  PtypeO ptypeO=newPtypeO(player,ptype);
#if 0
	  if(ptype==KING){
	    // 相手の効きが1個貫いていると仮定すると都合が良い
	    masks[static_cast<int>(ptypeO)-PTYPEO_MIN]=static_cast<EffectPass>(0xff00ff00);
	  }
	  else
#endif
	    {
	    int mask=ptypeTable.getMoveMask(ptype);
	    if(pl==-1){ /* 白の時は方向を反転する */
	      int newMask=0;
	      for(int i=0;i<8;i++){
		if((mask&(1<<i))!=0)
		  newMask|=(1<<(7-i));
		if((mask&(1<<(i+LONG_UL)))!=0)
		  newMask|=(1<<(LONG_UL+7-i));
	      }
	      mask=newMask;
	    }
	    std::cout << "mask of " << ptypeO << "=" << std::setbase(16) << mask << std::endl << std::setbase(10);
	    masks[static_cast<int>(ptypeO)-PTYPEO_MIN]=
	      static_cast<EffectPass>((((mask>>LONG_UL)&0xff)|((mask&0xff)<<8))<<(16*plIndex));
	  }
	}
      }
    }
    EffectPass getEffectPass(PtypeO ptypeo) const{
      assert(PTYPEO_MIN<=ptypeo && ptypeo<=PTYPEO_MAX);
      return masks[ptypeo-PTYPEO_MIN];
    }
  };
  extern PtypeOToEffectPass ptypeOToEffectPass;
  
}
#endif // _EFFECT_PASS_H
