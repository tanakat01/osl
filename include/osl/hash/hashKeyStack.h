/* hashKeyStack.h
 */
#ifndef HASH_HASHKEYSTACK_H
#define HASH_HASHKEYSTACK_H
#include "osl/hash/hashKey.h"
#include "osl/stl/vector.h"
namespace osl
{
  namespace hash
  {
    class HashKeyStack 
    {
      typedef vector<HashKey> vector_t;
      vector_t data;
    public:
      explicit HashKeyStack(size_t capacity=0);
      ~HashKeyStack();

      void push(const HashKey&);
      void pop() { data.pop_back(); }
      void clear() { data.clear(); }

      const HashKey& top(size_t n=0) const
      {
	assert(n < size());
	vector_t::const_reverse_iterator p=data.rbegin()+n;
	return *p;
      }
      bool empty() const { return data.empty(); }
      size_t size() const { return data.size(); }
    };
  } // namespace hash
  using hash::HashKeyStack;
} // namespace osl

#endif /* HASH_HASHKEYSTACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
