/* ntesukiMove.h
 */
#ifndef _NTESUKIMOVE_H
#define _NTESUKIMOVE_H

#include "osl/move.h"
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
     * - dummy    : 3 bit
     * - promote? : 1 bit
     * - capture ptype    : 4 bit
     * - ptype    : 4 bit - promote moveの場合はpromote後のもの
     * - owner    : signed
     */
    class NtesukiMove :public osl::Move
    {
    public:
      NtesukiMove() : osl::Move(Move::INVALID()){};
      NtesukiMove(osl::Move m) : osl::Move(m) {};
    };
  }// ntesuki
}// osl
#endif /* _NTESUKIMOVE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
