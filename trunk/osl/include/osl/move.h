#ifndef _MOVE_H
#define _MOVE_H
#include "osl/board.h"
#include "osl/player.h"
#include "osl/ptype.h"
#include <iosfwd>

/** move 関係でつかまえ所のないエラーがでるときに定義する */
// #define MOVE_DEBUG
#ifdef MOVE_DEBUG
#  include <cassert>
#  define move_assert(x) assert(x)
#else
#  define move_assert(x) 
#endif

namespace osl{
/**
 * 圧縮していない moveの表現 
 * Pieceとpromotepをそろえる 
 * 下位から 
 * - from     : 8 bit 
 * - to       : 8 bit 
 * - dummy    : 3 bit 
 * - promote? : 1 bit  
 * - capture ptype    : 4 bit 
 * - ptype    : 4 bit - promote moveの場合はpromote後のもの
 * - owner    : signed 
 */
  enum Move{
    MOVE_INVALID=0,
#if 0
    MOVE_MAX=0xffffffffu,
#else
    /** 32bit 確保するためのおまじない */
    MOVE_MIN=-0x7fffffff,
    /** 32bit 確保するためのおまじない */
    MOVE_MAX=0x7fffffff,
#endif
  };

/** 一局面辺りの合法手の最大値 
 * 重複して手を生成することがある場合は，600では不足かもしれない
 */
  const size_t MoveMax=600;

  inline Move newMove(Position from, Position to, Ptype ptype,
		      Ptype capturePtype, bool isPromoteMove,
		      Player player){
    move_assert(isValid(from));
    move_assert(isValid(to));
    move_assert(isValid(ptype));
    move_assert(isValid(capturePtype));
    move_assert(isValid(player));
    return static_cast<Move>(static_cast<unsigned int>(from)|
			     (static_cast<unsigned int>(to)<<8)|
			     (static_cast<unsigned int>(isPromoteMove)<<19)|
			     (static_cast<unsigned int>(capturePtype)<<20)|
			     (static_cast<unsigned int>(ptype)<<24)|
			     (static_cast<int>(player)<<28));
  }

  inline Move newDrop(Position to,Ptype ptype,Player player){
    move_assert(isValid(to));
    move_assert(isValid(ptype));
    move_assert(isValid(player));
    return newMove(OFFBOARD,to,ptype,PTYPE_EMPTY,false,player);
  }

  inline Position getFrom(Move move){
    const Position result = static_cast<Position>(static_cast<int>(move)&0xff);
    move_assert(isValid(result));
    return result;
  }

  inline Position getTo(Move move){
    const Position result = static_cast<Position>((static_cast<int>(move)>>8)&0xff);
    move_assert(isValid(result));
    return result;
  }

  inline int getPromoteMask(Move move){
    return (static_cast<int>(move)&(1<<19));
  }

  inline int promoteMask(bool isPromote){
    return isPromote<<19;
  }
  inline bool isPromote(Move move){
    return (static_cast<int>(move)&(1<<19))!=0;
  }
  inline Ptype getPtype(Move move){
    const Ptype result = static_cast<Ptype>((static_cast<int>(move)>>24)&0xf);
    move_assert(isValid(result));
    return result;
  }

/** 移動後のPtype, i.e., 成る手だった場合成った後 */
  inline PtypeO getPtypeO(Move move){
    const PtypeO result = static_cast<PtypeO>(static_cast<int>(move)>>24);
    move_assert(isValid(result));
    return result;
  }

/** 移動前のPtypeO, i.e., 成る手だった場合成る前 */
  inline PtypeO getOldPtypeO(Move move){
    const PtypeO result = static_cast<PtypeO>((static_cast<int>(move)>>24)+((static_cast<int>(move)>>(19-3))&8));
    move_assert(isValid(result));
    return result;
  }

/** 移動前のPtype, i.e., 成る手だった場合成る前 */
  inline Ptype getOldPtype(Move move){
    return getPtype(getOldPtypeO(move));
  }

  inline Ptype getCapturePtype(Move move){
    const Ptype result = static_cast<Ptype>((static_cast<int>(move)>>20)&0xf);
    move_assert(isValid(result));
    return result;
  }

  inline Player getPlayer(Move move){
    const Player result = static_cast<Player>(static_cast<int>(move)>>28);
    move_assert(isValid(result));
    return result;
  }

  inline Move noPromote(Move move){
    move_assert(isPromote(move) && isPromoted(getPtype(move)));
    return static_cast<Move>(static_cast<int>(move)^((1<<19)|(1<<27)));
  }

  inline Move addTo(Move move,Offset offset){
    return static_cast<Move>(static_cast<int>(move)+(static_cast<int>(offset)<<8));
  }

  inline void setCapturePtype(Move& move, Ptype capturePtype)
  {
    assert(move);
    unsigned int result = static_cast<unsigned int>(move);
    result &= ~(15 << 20);
    result += static_cast<unsigned int>(capturePtype) << 20;
    move = static_cast<Move>(result);
  }

  inline bool isValid(Move m)
  {
    const Position from = getFrom(m);
    if (! (isOffBoard(from) || isOnBoard(from)))
      return false;
    const Position to = getFrom(m);
    if (! (isOffBoard(to) || isOnBoard(to)))
      return false;
    return isValid(getPtype(m))
      && isValid(getCapturePtype(m))
      && getCapturePtype(m)!=KING
      && isValid(getPlayer(m));
  }

  inline bool operator<(Move lhs,Move rhs){
    return static_cast<int>(lhs) < static_cast<int>(rhs);
  }

  std::ostream& operator<<(std::ostream& os,const Move move);
  std::ostream& csaShow(std::ostream& os,const Move move);
}
#endif /* _MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
