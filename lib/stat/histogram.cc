/* histogram.cc
 */
#include "osl/stat/histogram.h"
#include <iostream>

osl::stat::
Histogram::Histogram(size_t w, size_t len)
  : data(new size_t[len]), length(len), width(w) 
{
  std::fill(&data[0], &data[0]+length, 0);
}
osl::stat::
Histogram::~Histogram()
{
}
void osl::stat::
Histogram::merge(const Histogram& o)
{
  if ((width == o.width)
      && (length == o.length))
  {
    for (size_t i=0; i<length; ++i)
    {
      data[i] += o.data[i];
    }
  }
}

void osl::stat::
Histogram::show(std::ostream& os) const
{
  size_t value=0;
  for (size_t i=0; i<length; ++i, value+= width)
  {
    os << value << " " << data[i] << "\t";
  }
  os << "\n";
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
