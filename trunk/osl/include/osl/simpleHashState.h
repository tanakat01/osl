/* simpleHashState.h
 */
#ifndef _SIMPLEHASHSTATE_H
#define _SIMPLEHASHSTATE_H

#include "osl/bitSimpleState.h"
#include "osl/hash.h"
#include "osl/hash.tcc"

namespace osl
{
  typedef HashState<BitSimpleState> SimpleHashState;
}


#endif /* _SIMPLEHASHSTATE_H */
