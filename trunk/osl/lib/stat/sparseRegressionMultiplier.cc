/* SparseRegressionMultiplier.cc
 */
#include "osl/stat/sparseRegressionMultiplier.h"
#include <boost/scoped_array.hpp>
#include <algorithm>
#include <iostream>
#include <cassert>

// CREATORS
osl::stat::
SparseRegressionMultiplier::SparseRegressionMultiplier(size_t dimA, size_t dimX)
    : m_dimA(dimA), m_dimX(dimX)
{
    if (m_dimX <= m_dimA)
	std::cerr << "warning: dimX is smaller than dimA in SparseRegressionMultiplier\n";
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
    
    for (size_t i=0; i<m_dimX; ++i)
    {
	const size_t non_zeros = getVectorX(&indices[0], &values[0]);
	addProduct(non_zeros, &indices[0], &values[0], x, out);
#if 0
	std::cerr << "prod test " << i << ": ";
	for (size_t p=0; p<m_dimA; ++p)
	    std::cerr << out[p] << " ";
	std::cerr << "\n";
#endif
    }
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
