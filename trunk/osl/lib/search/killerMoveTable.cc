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
  killer_moves.fill(Move::INVALID());
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
