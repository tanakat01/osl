#ifndef _TEMPLATE_H
#define _TEMPLATE_H
namespace osl
{
struct InstanceMultiplier : public SparseRegressionMultiplier
{
  mutable unsigned int cur;
  const int threshold;
  valarray_t& weights;
  mutable double best_correlation;
  mutable unsigned int cur_iteration;
  mutable unsigned int best_iteration;
  const char *filename;
  explicit InstanceMultiplier(valarray_t& w, int t, const char *f) 
    : SparseRegressionMultiplier(DIMENSION), cur(0), 
      threshold(t), weights(w), best_correlation(0.0),
      cur_iteration(0), best_iteration(0), filename(f)
  {
  }
  ~InstanceMultiplier()
  {
    newIteration();
  }
  void printCurrentDate() const
  {
   struct tm *cur;
   time_t ct;
   time(&ct);
   cur=localtime(&ct);
   std::cerr << cur->tm_hour << ":" << cur->tm_min << ":" << cur->tm_sec
	     << "\n";
  }
  void newIteration() const
  {
    ++cur_iteration;
    printCurrentDate();
    const std::pair<double,double> correlation_intercept
      = validate(weights, reserve_for_validation, false);
    if (best_correlation < correlation_intercept.first)
    {
      best_correlation = correlation_intercept.first;
      best_iteration = cur_iteration;
      std::ofstream os(filename);
      for (int i=0; i<DIMENSION; ++i)
      {
	os << weights[i] << "\n";
      }
      os << correlation_intercept.second << "\n";
    }
    std::cerr << "best " << best_iteration << " " << best_correlation << "\n";
  }
  bool getVectorX(size_t& num_elements, size_t *non_zero_indices, 
		  double *non_zero_values) const
  {
    num_elements = 0;
#ifdef USE_SECOND_ORDER
    const instance2_t& a2 = instances[cur];
    for (size_t i=0; i<a2.size(); ++i)
    {
      if (counts[a2[i].first] > threshold)
      {
	non_zero_indices[num_elements] = a2[i].first;
	non_zero_values[num_elements] = a2[i].second;
	++num_elements;
      }
    }
#else
    for (size_t i=0; i<instances[cur].capacity(); ++i)
    {
      if (instances[cur][i] && (counts[i] > threshold))
      {
	non_zero_indices[num_elements] = i;
	non_zero_values[num_elements] = instances[cur][i];
	++num_elements;
	// TODO: instances ¤ò sparse ¤Ë
      }
    }
#endif
    ++cur;
    if (cur >= instances.size())
    {
      cur = reserve_for_validation;
      return false;
    }
    return true;
  }
};

} // namespace osl

#endif /* _TEMPLATE_H */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
