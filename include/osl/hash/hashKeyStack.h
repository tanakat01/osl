/* hashKeyStack.h
 */
#ifndef HASH_HASHKEYSTACK_H
#define HASH_HASHKEYSTACK_H
#include "osl/hash/hashKey.h"
#include "osl/stl/stack.h"
namespace osl
{
  namespace hash
  {
    class HashKeyStack : public stack<HashKey>
    {
      typedef stack<HashKey> base_t;
    public:
      HashKeyStack();
      ~HashKeyStack();

      void push(const HashKey&);
      void pop();
    };
  } // namespace hash
  using hash::HashKeyStack;
} // namespace osl

#endif /* HASH_HASHKEYSTACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
