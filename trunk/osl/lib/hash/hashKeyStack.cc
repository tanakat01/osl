/* hashKeyStack.cc
 */
#include "osl/hash/hashKeyStack.h"

osl::hash::
HashKeyStack::HashKeyStack()
{
}

osl::hash::
HashKeyStack::~HashKeyStack()
{
}

void osl::hash::
HashKeyStack::push(const HashKey& key)
{
  base_t::push(key);
}

void osl::hash::
HashKeyStack::pop()
{
  base_t::pop();
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
