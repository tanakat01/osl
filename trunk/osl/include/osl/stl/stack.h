/* stack.h
 */
#ifndef STACK_H
#define STACK_H

#include "osl/stl/vector.h"
#include <stack>

namespace osl
{
  namespace stl
  {
    template <class T>
    struct stack : public std::stack<T, vector<T> >
    {
    };
  } // namespace stl
  using stl::stack;
} // namespace stl

#endif /* STACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
