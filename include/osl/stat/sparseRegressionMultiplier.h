/* SparseRegressionMultiplier.h
 */
#ifndef _STAT_SPARSEREGRESSIONMULTIPLIER_H
#define _STAT_SPARSEREGRESSIONMULTIPLIER_H

#include "osl/stat/matrixMultiplier.h"
#include <cstddef>

namespace osl
{
  namespace stat
  {
    /**
     * incrementaly compute out=Ap
     * where A = X^tX
     */
    class SparseRegressionMultiplier : public MatrixMultiplier
    {
      size_t m_dimA, m_dimX;
    public:
      // CREATORS
      SparseRegressionMultiplier(size_t dimA, size_t dimX);
      ~SparseRegressionMultiplier();
      // MANIPULATORS
      // ACCESSORS
      void prod(const double *p, double *out) const;
      size_t dim() const;
      size_t dimX() const { return m_dimX; }
      /**
       * @return number of non-zero-elements
       */
      virtual size_t getVectorX(size_t *non_zero_indices, 
				double *non_zero_values) const =0;
      virtual void newIteration() const;
      /** partially compute X^tX*p and add to out where non_zero_{indices,values} reperesent one row in X */
      void addProduct(size_t non_zeros,
		      const size_t *non_zero_indices, 
		      const double *non_zero_values,
		      const double *p, double *out) const;
    };    
    
  } // namespace stat
} // namespace osl


#endif /* _STAT_SPARSEREGRESSIONMULTIPLIER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
