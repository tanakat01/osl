/* MatrixMultiplier.h
 */
#ifndef _STAT_MATRIXMULTIPLIER_H
#define _STAT_MATRIXMULTIPLIER_H

#include <cstddef>

namespace osl
{
  namespace stat
  {
    class MatrixMultiplier
    {
    public:
      // CREATORS
      MatrixMultiplier();
      virtual ~MatrixMultiplier();
      // MANIPULATORS
      // ACCESSORS
      virtual void prod(const double *x, double *out) const=0;
      virtual size_t dim() const=0;
    };
  } // namespace stat
} // namespace osl

#endif /* _STAT_MATRIXMULTIPLIER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
