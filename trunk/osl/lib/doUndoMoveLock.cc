#include "osl/trace.h"
OSL_TRACE;

/* doUndoMoveLock.cc
 */
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"
#include "osl/pawnMaskState.h"

osl::DoUndoMoveLockCleanUp::~DoUndoMoveLockCleanUp()
{
}

osl::DoUndoMoveLock::~DoUndoMoveLock()
{
    state->changeTurn();
}

/* ------------------------------------------------------------------------- */
