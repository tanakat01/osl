/* performanceLog.h
 */
#ifndef OSL_PERFORMANCELOG_H
#define OSL_PERFORMANCELOG_H

#include "osl/move.h"

/**
 * mtdfstat, alphabetastat 用の記録の親クラス
 * 
 */
namespace osl
{
  namespace misc
  {
    namespace log
    {
  struct PerformanceLog
  {
    virtual ~PerformanceLog() {}
    virtual void record(const char *name, Move correctMove,
			Move result, unsigned int nodes,
			unsigned long long clocks,
			int depth) = 0;
  };
    }
  }
} // namespace osl


#endif /* OSL_PERFORMANCELOG_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
