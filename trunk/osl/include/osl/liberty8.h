/* liberty8.h
 */
#ifndef _LIBERTY8_H
#define _LIBERTY8_H

#include "osl/direction.h"
#include "osl/piece.h"
#include "osl/ptypeList.h"
#include "osl/nearMask.h"
#include "osl/liberty8Table.h"
#include <iosfwd>
namespace osl{
  template<typename Liberty,typename State,Player P,Ptype T>
  class AddMaskAction{
    Liberty & liberty;
    State const& state;
    const Position target;
    const NearMask nearMask;
  public:
    AddMaskAction(Liberty& liberty,State const& state,Position target,NearMask nearMask) :liberty(liberty),state(state),target(target),nearMask(nearMask){}
    void operator()(Piece p){
#if 0
      // longの場合は
      if(PtypeFuns<T>::hasLongMove){
      }
      // shortの場合は
      else 
	liberty.andMask(liberty8Table.getShortMask<P>(getPtype(p),
						  getPosition(p),target));
#else
      /**
       * 遅いけれどもほとんど動くバージョン
       */
      for(int i=0;i<8;i++){
	Direction dir=static_cast<Direction>(i);
	Position to=target-directionTable.getOffset<P>(dir);
	if(isOnBoard(to) && 
	   state.hasEffectTo(p,to))
	  liberty.andMask(~(1<<i));
      }
      if(state.hasEffectTo(p,target)){
	Direction longDirection=
	  directionTable.getLongDirection<P>(target,getPosition(p));
	// 駒がある方向に長い利きをもっていて
	// かつ逆方向に短い利きを持っていることはないので，
	// これで良いことにする
	if(ptypeTable.getMoveMask(getPtype(p))&dirToMask(longDirection)){
	  //	  std::cout << "before=" << liberty << "," << longDirection << std::endl;
	  liberty.andMask(~(1<<longToShort(longDirection)));
	  //	  std::cout << "after=" << liberty << std::endl;
	}
      }
#endif      
    }
  };

  /**
   * 駒の8近傍の自由度(取られずに動ける)
   * canMoveTo位の名前の方がよいか？
   * 使われるのは, 王手を逃れる場合だけでなく,
   * 自殺手のチェック(別ルーチンの方が良い?)
   * それだったら王限定でも良いかも
   */
  template<Player P>
  class Liberty8{
    /**
     * Pからみて, Direction Dに敵の利きがある時に
     * DirectionTraits<D>::mask のビットが立っている
     * longと shortは区別しない
     * 自分自身によってブロックされている場合は利きがあることにする
     */
    NearMask mask;
    
    template<typename State,Ptype T>
    void addMaskPtype(State const& state,Position target,NearMask nearMask){
      typedef AddMaskAction<Liberty8<P>,State,P,T> action_t;
      action_t action(*this,state,target,nearMask);
      state.template
	forEachOnBoard<PlayerTraits<P>::opponent,T,action_t>(action);
    }

    template<typename State,typename U>
    void addMask(State const& state,Position target,NearMask nearMask,U);

    template<typename State>
    void addMask(State const& state,Position target,NearMask nearMask,ptl::NullPtype){}

    template<typename State,Ptype T,typename Tail>
    void addMask(State const& state,Position target,NearMask nearMask,ptl::PtypeList<T,Tail>){
      addMaskPtype<State,T>(state,target,nearMask);
      addMask(state,target,nearMask,Tail());
    }

  public:
    template<typename State>
    Liberty8(State const& state,Position target){
      /**
       * targetには必ず P 側の駒があるべき
       */
      assert(isOnBoardBy<P>(state.getPieceAt(target)));
      /**
       * 10近傍の駒の有無を記録
       * 本当は8近傍で良いのだが
       */
      NearMask nearMask=getNearMask<State,P>(state,target);
      /**
       * 下位8ビットのみで良い
       */
      mask=nearMask&0xff;
      addMask(state,target,nearMask,ptl::PtypeListIsBasic());
    }
    void andMask(NearMask m){
      mask&=m;
    }
    NearMask getMask() const{
      return mask;
    }
    /**
     * 8 bit のテーブルを使って速く計算できるが
     */
    int count() const{
      int ret=0;
      for(int i=0;i<8;i++)
	if(((mask>>i)&1)!=0) ret++;
      return ret;
    }
  };
  template<Player P>
  std::ostream& operator<<(std::ostream& os,Liberty8<P> const& liberty);
}
#endif /* _LIBERTY8_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
