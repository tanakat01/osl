#include "osl/trace.h"
OSL_TRACE;

/* killerMoveTable.cc
 */
#include "osl/search/killerMoveTable.h"

osl::search::
KillerMoveTable::KillerMoveTable()
{
}

osl::search::
KillerMoveTable::~KillerMoveTable()
{
}

void osl::search::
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
