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
  /**
   * Pは defense側
   */
  template<typename Liberty,typename State,Player P,Ptype T>
  class AddMaskAction{
    Liberty & liberty;
    State const& state;
    const Position target;
    const NearMask nearMask;
  public:
    AddMaskAction(Liberty& l,State const& s,Position t,NearMask n) 
      : liberty(l), state(s), target(t), nearMask(n)
    {
    }
    void operator()(Piece p){
#if 1
      const Position from=getPosition(p);
      const NearMask shortMask = liberty8Table.
	getShortMask<PlayerTraits<P>::opponent>(getPtype(p), from, target);
      liberty.andMask(shortMask);
      if(PtypeFuns<T>::hasLongMove &&
	 (T!=LANCE || !isPromoted(p))){
	LongEffect8 longEffect8=
	  liberty8Table.
	  getLongEffect<PlayerTraits<P>::opponent>(getPtype(p),
						   getPosition(p),
						   target);
	Offset offset=longEffect8.getOffset();
	if(offset==OFFSET_ZERO) return;
	// これが引き算で良いかどうかまだ気になる
	if(state.isEmptyBetween(from,target-makeBlackOffset<P>(offset))){
	  unsigned int nearMaskSpace=getNearMaskSpace(nearMask);
	  unsigned int mask0=longEffect8.getMask(0);
	  liberty.andMask( ~mask0);
	  if((mask0&nearMaskSpace)!=0){
	    unsigned int mask1=longEffect8.getMask(1);
	    liberty.andMask( ~mask1);
	    if( T!=BISHOP && (mask1&nearMaskSpace)!=0){
	      unsigned int mask2=longEffect8.getMask(2);
	      liberty.andMask( ~mask2);
	    }
	  }
	}
      }
      if(T==ROOK){
	LongEffect8 longEffect8=
	  liberty8Table.
	  getLongEffect2<PlayerTraits<P>::opponent>(getPosition(p),
						   target);
	unsigned int mask0=longEffect8.getMask(0);
	if(mask0==0) return;
	unsigned int nearMaskSpace=getNearMaskSpace(nearMask);
	liberty.andMask( ~mask0);
	if((mask0&nearMaskSpace)==0) return;
	unsigned int mask1=longEffect8.getMask(1);
	liberty.andMask( ~mask1);
      }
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
  class Liberty8
  {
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
    Liberty8(State const& state,Position target);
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

template<osl::Player P>
template<typename State>
osl::
Liberty8<P>::Liberty8(State const& state, Position target)
{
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

#endif /* _LIBERTY8_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
