/* checkMoveList.h
 */
#ifndef _CHECK_MOVELIST_H
#define _CHECK_MOVELIST_H

#include "osl/checkmate/checkMove.h"
#include "osl/stl/vector.h"
#include <cassert>
#include <iosfwd>

namespace osl
{
  namespace checkmate
  {
    // TODO: 自作すべき
    typedef vector<CheckMove> CheckMoveListBase;
    /** 
     * 詰将棋で使う指手
     */
    class CheckMoveList : public CheckMoveListBase
    {
    public:
      const CheckMove* find(Move move) const;
      CheckMove* find(Move move);
      void dump(std::ostream&) const;
    };

    std::ostream& operator<<(std::ostream&, const CheckMoveList&);
  } // namespace checkmate
} // namespace osl

#endif /* _CHECK_MOVELIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
