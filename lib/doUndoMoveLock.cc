/* doUndoMoveLock.cc
 */
#include "osl/doUndoMoveLock.h"
#include "osl/doUndoMoveLock.tcc"
#include "osl/bitSimpleState.h"

osl::DoUndoMoveLockCleanUp::~DoUndoMoveLockCleanUp()
{
}

osl::DoUndoMoveLock::~DoUndoMoveLock()
{
    state.setTurn(alt(state.getTurn()));
}

/* ------------------------------------------------------------------------- */
