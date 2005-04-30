/* ntesukiMove.h
 */
#ifndef _NTESUKIMOVE_H
#define _NTESUKIMOVE_H

#include "osl/move.h"
#include "osl/ntesuki/ntesukiExceptions.h"

namespace osl
{
  namespace ntesuki
  {
    /**
     * Move に ntesuki 探索に関する情報を加えたもの
     *
     * Pieceとpromotepをそろえる 
     * 下位から 
     * - from     : 8 bit
     * - to       : 8 bit
     * - dummy    : 2 bit
     * - promote? : 1 bit
     * - capture ptype    : 4 bit
     * - ptype    : 4 bit - promote moveの場合はpromote後のもの
     * - owner    : signed
     */
    class NtesukiMove
    {
      enum
      {
	CHECK_FLAG = 1,	/** If this move is a check move. */
      };

      osl::Move move;
      int flags;
    public:
      NtesukiMove() : move(Move::INVALID()), flags(0) {};
      NtesukiMove(osl::Move m) : move(m), flags(0) {};

      static NtesukiMove INVALID() { return NtesukiMove(Move::INVALID()); }
      void setCheck()
      {
	ntesuki_assert(!(flags & CHECK_FLAG));
	flags |= CHECK_FLAG;
      };

      bool isCheck() const
      {
	return 	(flags & CHECK_FLAG) == CHECK_FLAG;
      }

      bool isValid() const { return move.isValid(); }
      bool isInvalid() const { return move.isInvalid(); }
      bool isNormal() const { return move.isNormal(); }
      bool isPass() const { return move.isPass(); }

      Position to() const { return move.to(); }
      Move getMove() const { return move; }

      bool operator==(const NtesukiMove& rhs) const
      {
	return move == rhs.move;
      };
      bool operator!=(const NtesukiMove& rhs) const
      {
	return move != rhs.move;
      };
    };

    std::ostream& operator<<(std::ostream& os, const NtesukiMove& move);
  }// ntesuki
}// osl
#endif /* _NTESUKIMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
