/* simpleHashState.h
 */
#ifndef _SIMPLEHASHSTATE_H
#define _SIMPLEHASHSTATE_H

#include "osl/bitSimpleState.h"
#include "osl/hash.h"

namespace osl
{
  typedef HashState<BitSimpleState,HashKey> SimpleHashState;
}


#endif /* _SIMPLEHASHSTATE_H */
