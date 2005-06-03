/* trace.h
 */
#ifndef _TRACE_H
#define _TRACE_H

// #define OSL_STATIC_INITIALIZER_TRACE

#ifdef OSL_STATIC_INITIALIZER_TRACE
#  include <iostream>
#endif

namespace osl
{
namespace misc
{
  struct StaticInitializeTracer
  {
    StaticInitializeTracer(const char *filename);
  };
} // namespace misc
} // namespace osl

#define OSL_TRACE static osl::misc::StaticInitializeTracer tracer( __FILE__)

#endif /* _TRACE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
