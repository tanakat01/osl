/* killerMoveTable.cc
 */
#include "osl/search/killerMoveTable.h"
#include <boost/foreach.hpp>

osl::search::
KillerMoveTable::KillerMoveTable()
{
  clear();
}

osl::search::
KillerMoveTable::~KillerMoveTable()
{
}

void osl::search::
KillerMoveTable::clear()
{
  BOOST_FOREACH(LRUMoves& l, killer_moves)
    l.clear();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
