// pieceValues.cc
#include "osl/container/pieceValues.h"

osl::container::
PieceValues::PieceValues()
{
}

osl::container::
PieceValues::~PieceValues()
{
}

int osl::container::
PieceValues::sum() const
{
  int result = 0;
  for (unsigned int i=0; i<capacity(); ++i)
  {
    result += operator[](i);
  }
  return result;
}

// ;;; Local Variables:
// ;;; mode:c++
// ;;; c-basic-offset:2
// ;;; End:
