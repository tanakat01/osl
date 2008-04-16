/* SparseRegressionMultiplier.h
 */
#ifndef _STAT_SPARSEREGRESSIONMULTIPLIER_H
#define _STAT_SPARSEREGRESSIONMULTIPLIER_H

#include "osl/stat/matrixMultiplier.h"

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
      /** 調整する重みの dimension.  訓練例の数は直接管理しない */
      unsigned int m_dimA;
      /** regularization term */
      double m_lambda;
      unsigned int m_lambda_start;
      int split;
    public:
      // CREATORS
      explicit SparseRegressionMultiplier(unsigned int dimA=0, double lambda=0.0, unsigned int lambda_start=0);
      ~SparseRegressionMultiplier();
      // MANIPULATORS
      void setSplit(int num_cpus=0) { split = num_cpus; }
    protected:
      void init(unsigned int new_dimA) { m_dimA = new_dimA; }
    public:
      // ACCESSORS
      /** return X^tX * p */
      void prod(const double *p, double *out) const;
      /** return X^t D X * p, where D is a diagonal matrix */
      void prodDiag(const double *d, const double *p, double *out) const;
      /** return X * q */
      void prodRaw(const double *q, double *out) const;
      unsigned int dim() const;
      /**
       * @return false if the end of sequence (the next call must return
       *   the beginning of the sequence)
       */
      virtual bool getVectorXWithID(unsigned int& instance_id,
				    unsigned int& num_elements,
				    unsigned int *non_zero_indices, 
				    double *non_zero_values) const =0;
      virtual void newIteration() const;
    protected:
      /** partially compute X^tX*p and add to out where non_zero_{indices,values} reperesent one row in X */
      void addProduct(unsigned int non_zeros,
		      const unsigned int *non_zero_indices, 
		      const double *non_zero_values,
		      const double *p, double *out) const;
      void addProductDiag(unsigned int non_zeros,
			  const unsigned int *non_zero_indices, 
			  const double *non_zero_values,
			  const double d, const double *p, double *out) const;
    public:
      /**
       * @param xty is b such that Ax=b to solve x
       * @param diag_inv used in order to make diagonal preconditioner of X^tX
       * @return #instances
       */
      virtual unsigned int computeXtY(const double *y, double *xty, double *diag_inv) const;
      virtual unsigned int computeXtYDiag(const double *weight, const double *y, double *xty, double *diag_inv) const;

      struct ProdDiag;
      struct ProdDiagShared;
    };    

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
    struct DoubleReferenceReader : public DoubleReader
    {
      const double& value;
      explicit DoubleReferenceReader(double& v) : value(v)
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
      unsigned int cur;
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

    /** getVectorX() が順番通りに読み込むと仮定したもの*/
    class SparseRegressionMultiplierSeq : public SparseRegressionMultiplier
    {
      mutable unsigned int current_id;
    public:
      // CREATORS
      explicit SparseRegressionMultiplierSeq(unsigned int dimA=0, double lambda=0.0, unsigned int lambda_start=0);
      ~SparseRegressionMultiplierSeq();
      // MANIPULATORS
    public:
      bool getVectorXWithID(unsigned int& instance_id,
			    unsigned int& num_elements,
			    unsigned int *non_zero_indices, 
			    double *non_zero_values) const;
      virtual bool getVectorX(unsigned int& num_elements,
			      unsigned int *non_zero_indices, 
			      double *non_zero_values) const =0;
    public:
#if 0
      /**
       * @param xty is b such that Ax=b to solve x
       * @param diag_inv used in order to make diagonal preconditioner of X^tX
       * @return #instances
       */
      virtual unsigned int computeXtY(DoubleReader& y, double *xty, double *diag_inv) const;
      virtual unsigned int computeXtYDiag(const double *weight, DoubleReader& y, double *xty, double *diag_inv) const;
#endif
    };    

    /**
     * 各feature の値が 1.0 に固定されているバージョン
     */
    class BinarySparseRegressionMultiplier : public MatrixMultiplier
    {
      unsigned int m_dimA;
      double m_lambda;
    public:
      // CREATORS
      explicit BinarySparseRegressionMultiplier(unsigned int dimA,
						double lambda=0.0);
      ~BinarySparseRegressionMultiplier();
      // MANIPULATORS
      // ACCESSORS
      void prod(const double *p, double *out) const;
      unsigned int dim() const;
      /**
       * @return false if the end of sequence (the next call must return
       *   the beginning of the sequence)
       */
      virtual bool getVectorX(unsigned int& num_elements,
			      unsigned int *non_zero_indices) const =0;
      virtual void newIteration() const;
      /** partially compute X^tX*p and add to out where non_zero_indices reperesent one row in X */
      void addProduct(unsigned int non_zeros,
		      const unsigned int *non_zero_indices, 
		      const double *p, double *out) const;
    };    
    
  } // namespace stat
} // namespace osl


#endif /* _STAT_SPARSEREGRESSIONMULTIPLIER_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
