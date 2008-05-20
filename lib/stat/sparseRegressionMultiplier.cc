/* SparseRegressionMultiplier.cc
 */
#include "osl/stat/sparseRegressionMultiplier.h"
#include "osl/stl/vector.h"
#include <boost/scoped_array.hpp>
#include <boost/thread/thread.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/ptr_container/ptr_vector.hpp>
#include <algorithm>
#include <cmath>
#include <cassert>

// CREATORS
osl::stat::
SparseRegressionMultiplier::SparseRegressionMultiplier(unsigned int dimA,
						       double lambda,
						       unsigned int lambda_start)
  : m_dimA(dimA), m_lambda(lambda), m_lambda_start(lambda_start), split(0)
{
}

osl::stat::
SparseRegressionMultiplier::~SparseRegressionMultiplier()
{
}

// MANIPULATORS
// ACCESSORS
void osl::stat::
SparseRegressionMultiplier::newIteration() const
{
}

void osl::stat::
SparseRegressionMultiplier::prod(const double *x, double *out) const
{
  newIteration();
  if (m_lambda) {
    for (size_t i=0; i<m_lambda_start; ++i)
      out[i] = 0;
    for (size_t i=m_lambda_start; i<m_dimA; ++i)
      out[i] = m_lambda * x[i];
  }
  else {
    std::fill(&out[0], &out[m_dimA], 0.0);
  }

  boost::scoped_array<unsigned int> indices(new unsigned int[m_dimA]);
  boost::scoped_array<double> values(new double[m_dimA]);
  unsigned int non_zeros, instance_id;
  while (true)
  {
    const bool go_next = getVectorXWithID(instance_id, non_zeros, &indices[0], &values[0]);
    addProduct(non_zeros, &indices[0], &values[0], x, out);
    if (! go_next)
      break;
  }
}

struct osl::stat::SparseRegressionMultiplier::
ProdDiag
{
  const SparseRegressionMultiplier *multiplier;
  boost::mutex *mutex;
  volatile int *stop;
  const double *d, *x;
  double *out;
  ProdDiag(const SparseRegressionMultiplier *mult, boost::mutex *m, volatile int *s, 
	   const double *id, const double *ix, double *o)
    : multiplier(mult), mutex(m), stop(s), d(id), x(ix), out(o)
  {
  }
  void operator()()
  {
    boost::scoped_array<unsigned int> indices(new unsigned int[multiplier->dim()]);
    boost::scoped_array<double> values(new double[multiplier->dim()]);
    unsigned int non_zeros, instance_id;
    int processed = 0;
    while (true) {
      bool go_next;
      {
	boost::mutex::scoped_lock lk(*mutex);
	if (*stop)
	  break;
	go_next = multiplier->getVectorXWithID(instance_id, non_zeros, &indices[0], &values[0]);
	if (! go_next)
	  *stop = true;
      }
      ++processed;
      multiplier->addProductDiag(non_zeros, &indices[0], &values[0], d[instance_id], x, out);
      if (! go_next)
	break;
    }
  }
};

void osl::stat::
SparseRegressionMultiplier::prodDiag(const double *d, const double *x, double *out) const
{
  newIteration();
  if (m_lambda) {
    for (size_t i=0; i<m_lambda_start; ++i)
      out[i] = 0;
    for (size_t i=m_lambda_start; i<m_dimA; ++i)
      out[i] = m_lambda * x[i];
  }
  else {
    std::fill(&out[0], &out[m_dimA], 0.0);
  }

  if (split > 0) 
  {
    boost::mutex mutex;
    volatile int stop = false;
    boost::ptr_vector<boost::thread> threads;
    osl::vector<osl::vector<double> > work(split);
    for (int i=0; i<split; ++i) {
      work[i].resize(m_dimA, 0);
      threads.push_back(new boost::thread(ProdDiag(this, &mutex, &stop, d, x, &*work[i].begin())));
    }
    
    for (int i=0; i<split; ++i) {
      threads[i].join();
      assert(stop);
      for (size_t j=0; j<m_dimA; ++j)
	out[j] += work[i][j];
    }
    
    return;
  }
  boost::scoped_array<unsigned int> indices(new unsigned int[m_dimA]);
  boost::scoped_array<double> values(new double[m_dimA]);
  unsigned int non_zeros, instance_id;
  while (true) {
    const bool go_next = getVectorXWithID(instance_id, non_zeros, &indices[0], &values[0]);
    addProductDiag(non_zeros, &indices[0], &values[0], d[instance_id], x, out);
    if (! go_next)
      break;
  }
}

void osl::stat::
SparseRegressionMultiplier::prodRaw(const double *x, double *out) const
{
  newIteration();		// umm
  boost::scoped_array<unsigned int> indices(new unsigned int[m_dimA]);
  boost::scoped_array<double> values(new double[m_dimA]);
  unsigned int non_zeros, instance_id;
  while (true) {
    const bool go_next = getVectorXWithID(instance_id, non_zeros, &indices[0], &values[0]);
    out[instance_id] = 0.0;
    for (unsigned int ip=0; ip<non_zeros; ++ip) {
      const unsigned int p = indices[ip];
      assert(p < m_dimA);
      const double vp = values[ip];
      out[instance_id] += x[p]*vp;
    }
    if (! go_next)
      break;
  }
}

unsigned int osl::stat::SparseRegressionMultiplier::
computeXtY(const double *y, double *xty, double *diag_inv) const
{
  boost::scoped_array<unsigned int> indices(new unsigned int[dim()]);
  boost::scoped_array<double> values(new double[dim()]);
	
  std::fill(&xty[0], &xty[dim()], 0.0);
  std::fill(&diag_inv[0], &diag_inv[dim()], m_lambda);

  unsigned int instance_id, non_zeros;
  while (true)
  {
    const bool go_next = getVectorXWithID(instance_id, non_zeros, &indices[0], &values[0]);
    for (unsigned int ip=0; ip<non_zeros; ++ip)
    {
      const unsigned int p = indices[ip];
      const double vp = values[ip];
#if 0
      if (p >= dim())
	std::cerr << p << " >= " << dim() << "\n";
#endif
      assert(p < dim());
      xty[p] += vp * y[instance_id];
      diag_inv[p] += vp*vp;
    }
    if (! go_next)
      break;
  }

  for (unsigned int i=0; i<dim(); ++i) {
    diag_inv[i] = (fabs(diag_inv[i]) > 1e-10) ? 1.0/diag_inv[i] : 1.0;	    
  }
  return instance_id;
}

unsigned int osl::stat::SparseRegressionMultiplier::
computeXtYDiag(const double *weight, const double *y, double *xty, double *diag_inv) const
{
  boost::scoped_array<unsigned int> indices(new unsigned int[dim()]);
  boost::scoped_array<double> values(new double[dim()]);
	
  std::fill(&xty[0], &xty[dim()], 0.0);
  std::fill(&diag_inv[0], &diag_inv[dim()], m_lambda);

  unsigned int instance_id, non_zeros;
  while (true) {
    const bool go_next = getVectorXWithID(instance_id, non_zeros, &indices[0], &values[0]);
    for (unsigned int ip=0; ip<non_zeros; ++ip) {
      const unsigned int p = indices[ip];
      const double vp = values[ip];
#if 0
      if (p >= dim())
	std::cerr << p << " >= " << dim() << "\n";
#endif
      assert(p < dim());
      xty[p] += vp * y[instance_id] * weight[instance_id];
      diag_inv[p] += vp*vp * weight[instance_id];
    }
    if (! go_next)
      break;
  }

  for (unsigned int i=0; i<dim(); ++i) {
    diag_inv[i] = (fabs(diag_inv[i]) > 1e-10) ? 1.0/diag_inv[i] : 1.0;	    
  }
  return instance_id;
}

void osl::stat::
SparseRegressionMultiplier::addProduct(unsigned int non_zeros,
				       const unsigned int *indices, 
				       const double *values,
				       const double *x, double *out) const
{
  assert(non_zeros <= m_dimA);
  for (unsigned int ip=0; ip<non_zeros; ++ip)
  {
    const unsigned int p = indices[ip];
    assert(p < m_dimA);
    const double vp = values[ip];
    const double xpvp = x[p]*vp;
    out[p] += xpvp*vp;
    for (unsigned int iq=ip+1; iq<non_zeros; ++iq)
    {
      const unsigned int q = indices[iq];
      const double vq = values[iq];
      assert(q < m_dimA);
      out[p] += x[q]*vp*vq;
      out[q] += xpvp*vq;
    }
  }
}

void osl::stat::
SparseRegressionMultiplier::
addProductDiag(unsigned int non_zeros, const unsigned int *indices, 
	       const double *values,
	       const double d, const double *x, double *out) const
{
  assert(non_zeros <= m_dimA);
  for (unsigned int ip=0; ip<non_zeros; ++ip)
  {
    const unsigned int p = indices[ip];
    assert(p < m_dimA);
    const double vp = values[ip];
    const double xpvp = x[p]*vp;
    out[p] += d*xpvp*vp;
    for (unsigned int iq=ip+1; iq<non_zeros; ++iq)
    {
      const unsigned int q = indices[iq];
      const double vq = values[iq];
      assert(q < m_dimA);
      out[p] += d*x[q]*vp*vq;
      out[q] += d*xpvp*vq;
    }
  }
}

unsigned int osl::stat::
SparseRegressionMultiplier::dim() const
{
  return m_dimA;
}

/* ------------------------------------------------------------------------- */
// CREATORS
osl::stat::
SparseRegressionMultiplierSeq::SparseRegressionMultiplierSeq(unsigned int dimA,
							     double lambda,
							     unsigned int lambda_start)
  : SparseRegressionMultiplier(dimA, lambda, lambda_start),
    current_id(0)
{
}

osl::stat::
SparseRegressionMultiplierSeq::~SparseRegressionMultiplierSeq()
{
}

bool osl::stat::
SparseRegressionMultiplierSeq::getVectorXWithID(unsigned int& instance_id,
						unsigned int& num_elements,
						unsigned int *non_zero_indices, 
						double *non_zero_values) const
{
  instance_id = current_id++;
  bool go_next = getVectorX(num_elements, non_zero_indices, non_zero_values);
  if (! go_next)
    current_id = 0;
  return go_next;
}

/* ------------------------------------------------------------------------- */
// CREATORS
osl::stat::
BinarySparseRegressionMultiplier::
BinarySparseRegressionMultiplier(unsigned int dimA, double lambda)
  : m_dimA(dimA), m_lambda(lambda)
{
}

osl::stat::
BinarySparseRegressionMultiplier::~BinarySparseRegressionMultiplier()
{
}

// MANIPULATORS
// ACCESSORS
void osl::stat::
BinarySparseRegressionMultiplier::newIteration() const
{
}

void osl::stat::
BinarySparseRegressionMultiplier::prod(const double *x, double *out) const
{
  newIteration();
  if (m_lambda) {
    for (size_t i=0; i<m_dimA; ++i) {
      out[i] = m_lambda * x[i];
    }
  }
  else {
    std::fill(&out[0], &out[m_dimA], 0.0);
  }

  boost::scoped_array<unsigned int> indices(new unsigned int[m_dimA]);
  unsigned int non_zeros;
  while (true)
  {
    const bool go_next = getVectorX(non_zeros, &indices[0]);
    addProduct(non_zeros, &indices[0], x, out);
    if (! go_next)
      break;
  }
}

void osl::stat::
BinarySparseRegressionMultiplier::addProduct(unsigned int non_zeros,
					     const unsigned int *indices, 
					     const double *x, double *out) const
{
  assert(non_zeros <= m_dimA);
  for (unsigned int ip=0; ip<non_zeros; ++ip)
  {
    const unsigned int p = indices[ip];
    // assert(p < m_dimA);
    out[p] += x[p];
    for (unsigned int iq=ip+1; iq<non_zeros; ++iq)
    {
      const unsigned int q = indices[iq];
      // assert(q < m_dimA);
      out[p] += x[q];
      out[q] += x[p];
    }
  }
}

unsigned int osl::stat::
BinarySparseRegressionMultiplier::dim() const
{
  return m_dimA;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
