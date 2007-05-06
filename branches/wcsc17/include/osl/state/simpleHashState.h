/* simpleHashState.h
 */
#ifndef _SIMPLEHASHSTATE_H
#define _SIMPLEHASHSTATE_H

#include "osl/state/pawnMaskState.h"
#include "osl/hash/hashState.h"
#include "osl/hash/hashState.tcc"

namespace osl
{
namespace state
{
  typedef hash::HashState<PawnMaskState> SimpleHashState;
} // namespace state
  using state::SimpleHashState;
} // namespace osl


#endif /* _SIMPLEHASHSTATE_H */
