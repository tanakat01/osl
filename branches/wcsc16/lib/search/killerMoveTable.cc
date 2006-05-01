/* killerMoveTable.cc
 */
#include "osl/search/killerMoveTable.h"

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
  for (size_t i=0; i<killer_moves.capacity(); ++i)
    killer_moves[i].clear();
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
