/* doUndoMoveLock.cc
 */
#include "osl/apply_move/doUndoMoveLock.h"
#include "osl/apply_move/doUndoMoveLock.tcc"

osl::apply_move::
DoUndoMoveLockCleanUp::~DoUndoMoveLockCleanUp()
{
}

osl::apply_move::
DoUndoMoveLock::~DoUndoMoveLock()
{
    state->changeTurn();
}

/* ------------------------------------------------------------------------- */
