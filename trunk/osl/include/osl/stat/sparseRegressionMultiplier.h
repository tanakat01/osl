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
    struct DoubleReader
    {
      virtual ~DoubleReader() {}
      virtual double read() = 0;
    };
    struct DoubleConstReader : public DoubleReader
    {
      const double value;
      explicit DoubleConstReader(double v) : value(v)
      {
      }
      double read()
      {
	return value;
      }
    };
    struct DoubleArrayReader : public DoubleReader
    {
      const double *array;
      size_t cur;
      explicit DoubleArrayReader(const double *a) : array(a), cur(0)
      {
      }
      double read()
      {
	return array[cur++];
      }
    };
    template <class Iter>
    struct DoubleIteratorReader : public DoubleReader
    {
      Iter it;
      explicit DoubleIteratorReader(Iter i) : it(i)
      {
      }
      double read()
      {
	return *it++;
      }
    };
    

    /**
     * incrementaly compute out=Ap
     * where A = X^tX
     */
    class SparseRegressionMultiplier : public MatrixMultiplier
    {
      /** 調整する重みの dimension.  訓練例の数は直接管理しない */
      size_t m_dimA;
    public:
      // CREATORS
      explicit SparseRegressionMultiplier(size_t dimA=0);
      ~SparseRegressionMultiplier();
      // MANIPULATORS
    protected:
      void init(size_t new_dimA) { m_dimA = new_dimA; }
    public:
      // ACCESSORS
      void prod(const double *p, double *out) const;
      size_t dim() const;
      /**
       * @return false if the end of sequence (the next call must return
       *   the beginning of the sequence)
       */
      virtual bool getVectorX(size_t& num_elements,
			      size_t *non_zero_indices, 
			      double *non_zero_values) const =0;
      virtual void newIteration() const;
    protected:
      /** partially compute X^tX*p and add to out where non_zero_{indices,values} reperesent one row in X */
      void addProduct(size_t non_zeros,
		      const size_t *non_zero_indices, 
		      const double *non_zero_values,
		      const double *p, double *out) const;
    public:
      /**
       * @param xty is b such that Ax=b to solve x
       * @param diag_inv used in order to make diagonal preconditioner of X^tX
       * @return #instances
       */
      size_t computeXtY(DoubleReader& y, double *xty, double *diag_inv) const;
    };    

    /**
     * 各feature の値が 1.0 に固定されているバージョン
     */
    class BinarySparseRegressionMultiplier : public MatrixMultiplier
    {
      size_t m_dimA;
    public:
      // CREATORS
      explicit BinarySparseRegressionMultiplier(size_t dimA);
      ~BinarySparseRegressionMultiplier();
      // MANIPULATORS
      // ACCESSORS
      void prod(const double *p, double *out) const;
      size_t dim() const;
      /**
       * @return false if the end of sequence (the next call must return
       *   the beginning of the sequence)
       */
      virtual bool getVectorX(size_t& num_elements,
			      size_t *non_zero_indices) const =0;
      virtual void newIteration() const;
      /** partially compute X^tX*p and add to out where non_zero_indices reperesent one row in X */
      void addProduct(size_t non_zeros,
		      const size_t *non_zero_indices, 
		      const double *p, double *out) const;
    };    
    
  } // namespace stat
} // namespace osl


#endif /* _STAT_SPARSEREGRESSIONMULTIPLIER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
