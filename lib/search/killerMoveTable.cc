/* killerMoveTable.cc
 */
#include "osl/search/killerMoveTable.h"

osl::
KillerMoveTable::KillerMoveTable()
{
}

osl::
KillerMoveTable::~KillerMoveTable()
{
}

void osl::
KillerMoveTable::clear()
{
  for (int i=0; i<KillerMoveMax; ++i)
  {
    killerMoves[i] = MoveLogProb();
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
