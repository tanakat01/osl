/* stack.h
 */
#ifndef STACK_H
#define STACK_H

#include "osl/stl/vector.h"
#include <stack>

namespace osl
{
  template <class T>
  struct stack : public std::stack<T, vector<T> >
  {
  };

} // namespace osl

#endif /* STACK_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
