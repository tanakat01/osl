/* checkMoveList.h
 */
#ifndef _CHECK_MOVELIST_H
#define _CHECK_MOVELIST_H

#include "osl/checkmate/checkMove.h"
#include <vector>
#include <cassert>

namespace osl
{
  namespace checkmate
  {
    // TODO: 自作すべき
    typedef std::vector<CheckMove> CheckMoveListBase;
    /** 
     * 詰将棋で使う指手
     */
    class CheckMoveList : public CheckMoveListBase
    {
    public:
#if 0
      CheckMoveList()
      {
	reserve(128);
      }
#endif
    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECK_MOVELIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
