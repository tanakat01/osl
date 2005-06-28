/* searchMoveList.h
 */
#ifndef SEARCH_SEARCHMOVELIST_H
#define SEARCH_SEARCHMOVELIST_H

#include "osl/search/searchMove.h"
#include "osl/stl/slist.h"

namespace osl
{
  namespace search
  {
    struct SearchMoveList : public slist<SearchMove>
    {
    };
  } // namespace search
} // namespace osl

#endif /* SEARCH_SEARCHMOVELIST_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
