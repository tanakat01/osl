/* simpleHashState.h
 */
#ifndef _SIMPLEHASHSTATE_H
#define _SIMPLEHASHSTATE_H

#include "osl/pawnMaskState.h"
#include "osl/hash.h"
#include "osl/hash.tcc"

namespace osl
{
  typedef HashState<PawnMaskState> SimpleHashState;
}


#endif /* _SIMPLEHASHSTATE_H */
