#ifndef _MOVE_H
#define _MOVE_H
#include "osl/player.h"
#include "osl/ptype.h"
#include "osl/position.h"
#include <iosfwd>

/** move 関係でつかまえ所のないエラーがでるときに定義する */
// #define MOVE_DEBUG
#ifdef MOVE_DEBUG
#  include <cassert>
#  define move_assert(x) assert(x)
#else
#  define move_assert(x) 
#endif

namespace osl
{
  /**
   * 圧縮していない moveの表現 .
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
  class Move
  {
    int move;
    explicit Move(int value) : move(value)
    {
    }
  public:
    int intValue() const { return move; }
    /** 一局面辺りの合法手の最大値 
     * 重複して手を生成することがある場合は，600では不足かもしれない
     */
    static const unsigned int MaxUniqMoves=600;
  private:
    void init(Position from, Position to, Ptype ptype,
	      Ptype capture_ptype, bool is_promote, Player player)
    {
      move = (from.uintValue()
	      | (to.uintValue() <<8)
	      | (static_cast<unsigned int>(is_promote)<<19)
	      | (static_cast<unsigned int>(capture_ptype)<<20)
	      | (static_cast<unsigned int>(ptype)<<24)
	      | (static_cast<int>(player)<<28));
    }
  public:
    Move() : move(0)
    {
    }
    static const Move makeDirect(int value) { return Move(value); }
    static const Move PASS() { return Move(0); }
    /**
     * 移動
     */
    Move(Position from, Position to, Ptype ptype,
	 Ptype capture_ptype, bool is_promote, Player player)
    {
      move_assert(from.isValid());
      move_assert(to.isOnBoard());
      move_assert(isValid(ptype));
      move_assert(isValid(capture_ptype));
      move_assert(isValid(player));
      init(from, to, ptype, capture_ptype, is_promote, player);
    }
    /**
     * drop
     */
    Move(Position to, Ptype ptype, Player player)
    {
      move_assert(to.isOnBoard());
      move_assert(isValid(ptype));
      move_assert(isValid(player));
      init(Position::STAND(), to, ptype, PTYPE_EMPTY, false, player);
    }

    const Position from() const 
    {
      const Position result = Position::makeDirect(move & 0xff);
      move_assert(result.isValid());
      return result;
    }
    const Position to() const {
      const Position result = Position::makeDirect((move >> 8) & 0xff);
      move_assert(result.isValid());
      return result;
    }
    int promoteMask() const {
      return (static_cast<int>(move)&(1<<19));
    }
    static int promoteMask(bool is_promote) {
      return is_promote<<19;
    }
    bool isPromote() const { return (move & (1<<19)); }
    bool isDrop() const { return from().isPieceStand(); }
      
    Ptype ptype() const {
      const Ptype result = static_cast<Ptype>((move >> 24) & 0xf);
      move_assert(isValid(result));
      return result;
    }
    /** 移動後のPtype, i.e., 成る手だった場合成った後 */
    PtypeO ptypeO() const {
      const PtypeO result = static_cast<PtypeO>(move >> 24);
      move_assert(isValid(result));
      return result;
    }
    /** 移動前のPtypeO, i.e., 成る手だった場合成る前 */
    PtypeO oldPtypeO() const {
      const PtypeO result = static_cast<PtypeO>((move>>24)+((move >> (19-3))&8));
      move_assert(isValid(result));
      return result;
    }
    /** 移動前のPtype, i.e., 成る手だった場合成る前 */
    Ptype oldPtype() const { return getPtype(oldPtypeO()); }
    Ptype capturePtype() const {
      const Ptype result = static_cast<Ptype>((move>>20)&0xf);
      move_assert(isValid(result));
      return result;
    }

    Player player() const {
      const Player result = static_cast<Player>(move>>28);
      move_assert(isValid(result));
      return result;
    }

    const Move noPromote() const {
      move_assert(move.isPromote() && isPromoted(move.ptype()));
      return Move(move^((1<<19)|(1<<27)));
    }
    void setCapturePtype(Ptype capture_ptype)
    {
      assert(move);
      unsigned int result = static_cast<unsigned int>(move);
      result &= ~(15 << 20);
      result += static_cast<unsigned int>(capture_ptype) << 20;
      move = result;
    }

    bool isValid() const;
    bool isPass() const { return move == PASS().move; }
    bool isValidOrPass() const { return isPass() || isValid(); }
  };


  inline bool operator<(Move lhs, Move rhs)
  {
    return lhs.intValue() < rhs.intValue();
  }
  inline bool operator==(Move lhs, Move rhs)
  {
    return lhs.intValue() == rhs.intValue();
  }
  inline bool operator!=(Move lhs, Move rhs)
  {
    return ! (lhs == rhs);
  }

  std::ostream& operator<<(std::ostream& os, Move move);
}
#endif /* _MOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
