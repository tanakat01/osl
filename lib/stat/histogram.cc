/* histogram.cc
 */
#include "osl/stat/histogram.h"
#include <iostream>
#include <iomanip>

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
  for (size_t i=0; i<length; ++i, value+=width)
  {
    os << std::setw(5) << value << " - " << std::setw(5);
    if (i+1 < length)
      os << value+width;
    else
      os << " ";
    os << std::setw(8) << data[i] << "\n";
  }
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
