/* SparseRegressionMultiplier.cc
 */
#include "osl/stat/sparseRegressionMultiplier.h"
#include <boost/scoped_array.hpp>
#include <algorithm>
#include <cassert>

// CREATORS
osl::stat::
SparseRegressionMultiplier::SparseRegressionMultiplier(size_t dimA)
  : m_dimA(dimA)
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
  std::fill(&out[0], &out[m_dimA], 0.0);

  boost::scoped_array<size_t> indices(new size_t[m_dimA]);
  boost::scoped_array<double> values(new double[m_dimA]);
  size_t non_zeros;
  while (true)
  {
    const bool go_next = getVectorX(non_zeros, &indices[0], &values[0]);
    addProduct(non_zeros, &indices[0], &values[0], x, out);
    if (! go_next)
      break;
  }
}

size_t osl::stat::SparseRegressionMultiplier::
computeXtY(DoubleReader& y, double *xty, double *diag_inv) const
{
  boost::scoped_array<size_t> indices(new size_t[dim()]);
  boost::scoped_array<double> values(new double[dim()]);
	
  std::fill(&xty[0], &xty[dim()], 0.0);
  std::fill(&diag_inv[0], &diag_inv[dim()], 0.0);

  size_t instance_id=0;
  size_t non_zeros;
  while (true)
  {
    const bool go_next = getVectorX(non_zeros, &indices[0], &values[0]);
    const double cur_y = y.read();
    for (size_t ip=0; ip<non_zeros; ++ip)
    {
      const size_t p = indices[ip];
      const double vp = values[ip];
#if 0
      if (p >= dim())
	std::cerr << p << " >= " << dim() << "\n";
#endif
      assert(p < dim());
      xty[p] += vp * cur_y;
      diag_inv[p] += vp*vp;
    }
    ++instance_id;
    if (! go_next)
      break;
  }

  for (size_t i=0; i<dim(); ++i)
  {
    diag_inv[i] = diag_inv[i] ? 1.0/diag_inv[i] : 1.0;	    
  }
  return instance_id;
}

void osl::stat::
SparseRegressionMultiplier::addProduct(size_t non_zeros,
				       const size_t *indices, 
				       const double *values,
				       const double *x, double *out) const
{
  assert(non_zeros <= m_dimA);
  for (size_t ip=0; ip<non_zeros; ++ip)
  {
    const size_t p = indices[ip];
    const double vp = values[ip];
    assert(p < m_dimA);
    out[p] += x[p]*vp*vp;
    for (size_t iq=ip+1; iq<non_zeros; ++iq)
    {
      const size_t q = indices[iq];
      const double vq = values[iq];
      assert(q < m_dimA);
      out[p] += x[q]*vp*vq;
      out[q] += x[p]*vp*vq;
    }
  }
}

size_t osl::stat::
SparseRegressionMultiplier::dim() const
{
  return m_dimA;
}

/* ------------------------------------------------------------------------- */
// CREATORS
osl::stat::
BinarySparseRegressionMultiplier::BinarySparseRegressionMultiplier(size_t dimA)
  : m_dimA(dimA)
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
  std::fill(&out[0], &out[m_dimA], 0.0);

  boost::scoped_array<size_t> indices(new size_t[m_dimA]);
  size_t non_zeros;
  while (true)
  {
    const bool go_next = getVectorX(non_zeros, &indices[0]);
    addProduct(non_zeros, &indices[0], x, out);
    if (! go_next)
      break;
  }
}

void osl::stat::
BinarySparseRegressionMultiplier::addProduct(size_t non_zeros,
					     const size_t *indices, 
					     const double *x, double *out) const
{
  assert(non_zeros <= m_dimA);
  for (size_t ip=0; ip<non_zeros; ++ip)
  {
    const size_t p = indices[ip];
    // assert(p < m_dimA);
    out[p] += x[p];
    for (size_t iq=ip+1; iq<non_zeros; ++iq)
    {
      const size_t q = indices[iq];
      // assert(q < m_dimA);
      out[p] += x[q];
      out[q] += x[p];
    }
  }
}

size_t osl::stat::
BinarySparseRegressionMultiplier::dim() const
{
  return m_dimA;
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
