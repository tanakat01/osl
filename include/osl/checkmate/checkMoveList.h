/* checkMoveList.h
 */
#ifndef _CHECK_MOVELIST_H
#define _CHECK_MOVELIST_H

#include "osl/checkmate/checkMove.h"
#include <list>
#include <cassert>

namespace osl
{
  namespace checkmate
  {
    /** 
     * µÍ¾­´ý¤Ç»È¤¦»Ø¼ê
     */
    // typedef std::vector<CheckMove> CheckMoveListBase;
    typedef std::list<CheckMove> CheckMoveListBase;
    class CheckMoveList : public CheckMoveListBase
    {
    public:
    };
  } // namespace checkmate
} // namespace osl

#endif /* _CHECK_MOVELIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
