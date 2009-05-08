/* weights.cc
 */
#include "osl/eval/experimental/weights.h"
#include "osl/misc/random.h"

osl::eval::experimental::
Weights::Weights(size_t idim)
  : values(idim), dim(idim)
{
  std::fill(&values[0], &values[0]+dim, 0);
}
osl::eval::experimental::
Weights::~Weights()
{
}

void osl::eval::experimental::Weights::
setRandom()
{
  for (size_t i=0; i<dim; ++i)
    values[i] = osl::random() % 256 - 128;
}


void osl::eval::experimental::
Weights::resetDimension(size_t new_dim)
{
  dim = new_dim;
  values.resize(new_dim);
  std::fill(&values[0], &values[0]+dim, 0);
}

/* ------------------------------------------------------------------------- */
// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
